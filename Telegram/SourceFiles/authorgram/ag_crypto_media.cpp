#include "authorgram/ag_crypto_ui.h"

#include "base/bytes.h"
#include "base/random.h"
#include "base/unixtime.h"
#include "core/file_utilities.h"
#include "data/data_changes.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_file_origin.h"
#include "data/data_media_types.h"
#include "data/data_peer.h"
#include "data/data_photo.h"
#include "data/data_photo_media.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "media/clip/media_clip_reader.h"
#include "settings.h"
#include "ui/chat/attach/attach_prepare.h"
#include "ui/image/image_location_factory.h"
#include "ui/image/image_prepare.h"
#include "window/window_session_controller.h"

#include <crl/crl_async.h>
#include <crl/crl_on_main.h>

#include <QtCore/QBuffer>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMimeDatabase>
#include <QtCore/QSet>
#include <QtCore/QtMath>

namespace AuthorGram::CryptoUi {
namespace {

constexpr auto kMaxAgencSizeBytes = qint64(64) * 1024 * 1024;
constexpr auto kAutoDownloadLimitBytes = qint64(16) * 1024 * 1024;


struct DecryptedMediaCacheEntry {
	int64_t uid = 0;
	int64_t dialogId = 0;
	uint64_t generation = 0;
	PhotoData *photo = nullptr;
	DocumentData *document = nullptr;
	QString filePath;
	bool inFlight = false;
	bool failed = false;
};


QHash<uint64, DecryptedMediaCacheEntry> &MediaCache() {
	static QHash<uint64, DecryptedMediaCacheEntry> cache;
	return cache;
}

QSet<uint64> &PendingDownloadWatchers() {
	static QSet<uint64> set;
	return set;
}


[[nodiscard]] QString RandomHex24() {
	auto bytes = std::array<uint8_t, 12>();
	base::RandomFill(bytes::make_span(bytes));
	return QString::fromLatin1(
		QByteArray(reinterpret_cast<const char*>(bytes.data()), 12).toHex());
}

[[nodiscard]] QString SanitizeFileName(const QString &name) {
	auto clean = QFileInfo(name).fileName().trimmed();
	if (clean.isEmpty() || clean == u"."_q || clean == u".."_q) {
		return u"file.bin"_q;
	}
	for (auto &ch : clean) {
		if (ch == '/' || ch == '\\' || ch.unicode() < 32) {
			ch = '_';
		}
	}
	return clean;
}


[[nodiscard]] QByteArray HexFromWaveform(const VoiceWaveform &waveform) {
	if (waveform.isEmpty()) {
		return {};
	}
	const auto count = std::min(int(waveform.size()), 256);
	QByteArray raw(count, Qt::Uninitialized);
	for (int i = 0; i < count; ++i) {
		raw[i] = char(waveform[i]);
	}
	return raw.toHex();
}

[[nodiscard]] VoiceWaveform WaveformFromHex(const std::string &hex) {
	if (hex.empty()) {
		return {};
	}
	const auto raw = QByteArray::fromHex(
		QByteArray::fromRawData(hex.data(), int(hex.size())));
	if (raw.isEmpty()) {
		return {};
	}
	VoiceWaveform out;
	out.reserve(raw.size());
	for (int i = 0; i < raw.size(); ++i) {
		out.push_back(static_cast<signed char>(raw[i]));
	}
	return out;
}


[[nodiscard]] DocumentData *BuildProxyDocument(
		not_null<Main::Session*> session,
		uint64 originalDocId,
		TimeId date,
		const QString &decPath,
		const Ext::FileMediaMeta &meta,
		qint64 plainSize,
		const QByteArray &plainBytes) {
	const auto proxyId = originalDocId ^ 0x4147463100000000ULL;
	const auto fileName = SanitizeFileName(
		QString::fromUtf8(meta.fileName.data(), int(meta.fileName.size())));
	auto mime = QString::fromUtf8(meta.mimeType.data(), int(meta.mimeType.size()));
	if (mime.isEmpty() || mime == u"application/octet-stream"_q) {
		mime = QMimeDatabase().mimeTypeForFile(decPath).name();
		if (mime.isEmpty()) {
			mime = u"application/octet-stream"_q;
		}
	}

	auto attributes = QVector<MTPDocumentAttribute>{
		MTP_documentAttributeFilename(MTP_string(fileName)),
	};
	ImageWithLocation thumbWithLocation;
	QImage previewThumb;

	if (meta.mediaKind == "voice") {
		const auto durSec = std::max(1, int(qRound(meta.durationSec)));
		auto wf = WaveformFromHex(meta.waveformHex);
		if (wf.isEmpty()) {
			wf.fill(4, 32);
		}
		const auto encodedWf = documentWaveformEncode5bit(wf);
		using Flag = MTPDdocumentAttributeAudio::Flag;
		const auto flags = Flag::f_voice | Flag::f_waveform;
		attributes.push_back(MTP_documentAttributeAudio(
			MTP_flags(flags),
			MTP_int(durSec),
			MTPstring(),
			MTPstring(),
			MTP_bytes(encodedWf)));
	} else if (meta.mediaKind == "audio") {
		const auto durSec = std::max(0, int(qRound(meta.durationSec)));
		attributes.push_back(MTP_documentAttributeAudio(
			MTP_flags(0),
			MTP_int(durSec),
			MTP_string(QFileInfo(fileName).completeBaseName()),
			MTPstring(),
			MTPbytes()));
	} else if (meta.mediaKind == "video" || meta.mediaKind == "round") {
		auto w = meta.width;
		auto h = meta.height;
		auto dur = meta.durationSec;
		const auto prepared = Media::Clip::PrepareForSending(decPath, {});
		if (const auto *v = std::get_if<Ui::PreparedFileInformation::Video>(
				&prepared.media)) {
			if (!v->thumbnail.isNull()) {
				previewThumb = v->thumbnail;
				if (w <= 0) {
					w = previewThumb.width();
				}
				if (h <= 0) {
					h = previewThumb.height();
				}
			}
			if (dur <= 0.0 && v->duration > 0) {
				dur = double(v->duration) / 1000.0;
			}
		}
		if (w <= 0 || h <= 0) {
			w = (meta.mediaKind == "round") ? 384 : 640;
			h = (meta.mediaKind == "round") ? 384 : 360;
		}
		if (mime == u"application/octet-stream"_q) {
			mime = u"video/mp4"_q;
		}
		using Flag = MTPDdocumentAttributeVideo::Flag;
		auto flags = MTPDdocumentAttributeVideo::Flags(Flag::f_supports_streaming);
		if (meta.mediaKind == "round") {
			flags |= Flag::f_round_message;
		}
		attributes.push_back(MTP_documentAttributeVideo(
			MTP_flags(flags),
			MTP_double(std::max(0.1, dur)),
			MTP_int(w),
			MTP_int(h),
			MTPint(),
			MTPdouble(),
			MTPstring()));
		if (!previewThumb.isNull()) {
			QByteArray thumbBytes;
			QBuffer buf(&thumbBytes);
			buf.open(QIODevice::WriteOnly);
			previewThumb.save(&buf, "JPG", 85);
			thumbWithLocation = Images::FromImageInMemory(
				previewThumb,
				"JPG",
				thumbBytes);
		}
	}

	const auto proxyDoc = session->data().document(
		proxyId,
		0,
		QByteArray(),
		date,
		attributes,
		mime,
		InlineImageLocation(),
		thumbWithLocation,
		ImageWithLocation(),
		false,
		0,
		plainSize);
	proxyDoc->setLocation(Core::FileLocation(decPath));
	if (!plainBytes.isEmpty() && plainBytes.size() <= 512 * 1024) {
		proxyDoc->setDataAndCache(plainBytes);
	}
	if (!previewThumb.isNull()) {
		if (const auto mediaView = proxyDoc->createMediaView()) {
			mediaView->setGoodThumbnail(previewThumb);
			mediaView->setThumbnail(previewThumb);
		}
	}
	return proxyDoc;
}

[[nodiscard]] PhotoData *BuildProxyPhoto(
		not_null<Main::Session*> session,
		uint64 originalDocId,
		TimeId date,
		const QString &decPath) {
	const auto read = Images::Read({ .path = decPath });
	if (read.image.isNull() || read.image.width() <= 0 || read.image.height() <= 0) {
		return nullptr;
	}
	const auto &img = read.image;
	const auto w = img.width();
	const auto h = img.height();
	const auto medium = (w > 320 || h > 320)
		? img.scaled(320, 320, Qt::KeepAspectRatio, Qt::SmoothTransformation)
		: img;
	const auto limit = 1280;
	const auto full = (w > limit || h > limit)
		? img.scaled(limit, limit, Qt::KeepAspectRatio, Qt::SmoothTransformation)
		: img;
	QByteArray jpegBytes;
	{
		QBuffer buf(&jpegBytes);
		buf.open(QIODevice::WriteOnly);
		full.save(&buf, "JPEG", 88);
	}
	PreparedPhotoThumbs thumbs;
	QVector<MTPPhotoSize> sizes;
	thumbs.emplace('m', PreparedPhotoThumb{ .image = medium });
	sizes.push_back(MTP_photoSize(
		MTP_string("m"),
		MTP_int(medium.width()),
		MTP_int(medium.height()),
		MTP_int(0)));
	thumbs.emplace('y', PreparedPhotoThumb{ .image = full, .bytes = jpegBytes });
	sizes.push_back(MTP_photoSize(
		MTP_string("y"),
		MTP_int(full.width()),
		MTP_int(full.height()),
		MTP_int(0)));

	const auto photoId = originalDocId ^ 0x4147503100000000ULL;
	const auto mtpPhoto = MTP_photo(
		MTP_flags(0),
		MTP_long(photoId),
		MTP_long(0),
		MTP_bytes(),
		MTP_int(date),
		MTP_vector<MTPPhotoSize>(sizes),
		MTPVector<MTPVideoSize>(),
		MTP_int(0));
	return session->data().processPhoto(mtpPhoto, thumbs);
}

void AttachDownloadWatcher(
		not_null<HistoryItem*> item,
		not_null<DocumentData*> document) {
	const auto docId = document->id;
	if (PendingDownloadWatchers().contains(docId)) {
		return;
	}
	PendingDownloadWatchers().insert(docId);
	const auto session = &item->history()->session();
	const auto fullId = item->fullId();
	auto lifetime = std::make_shared<rpl::lifetime>();
	session->downloaderTaskFinished(
	) | rpl::on_next([=]() mutable {
		if (document->filepath(true).isEmpty() && document->loading()) {
			return;
		}
		PendingDownloadWatchers().remove(docId);
		if (const auto liveItem = session->data().message(fullId)) {
			session->data().requestItemViewRefresh(liveItem);
			session->data().requestItemResize(liveItem);
			session->changes().messageUpdated(
				liveItem,
				Data::MessageUpdate::Flag::Edited);
		}
		if (lifetime) {
			base::take(lifetime)->destroy();
		}
	}, *lifetime);
}

} // namespace


DecryptedMediaView ResolveDecryptedMedia(
		not_null<HistoryItem*> item,
		not_null<DocumentData*> document,
		bool allowAutoDownload) {
	const auto fname = document->filename();
	if (!Ext::IsAgencFileName(fname.toStdString())) {
		return {};
	}
	const auto session = &item->history()->session();
	const auto uid = qint64(session->userId().bare);
	const auto dialogId = DialogIdForPeer(item->history()->peer);
	const auto gen = details::CurrentCacheGeneration();
	const auto docId = document->id;

	if (const auto it = MediaCache().constFind(docId); it != MediaCache().cend()) {
		if (it->uid == uid && it->dialogId == dialogId && it->generation == gen) {
			if (it->photo || it->document || it->inFlight || it->failed) {
				return {
					.photo = it->photo,
					.document = it->document,
					.filePath = it->filePath,
					.decrypting = it->inFlight,
					.failed = it->failed,
				};
			}
		}
	}

	if (!Ext::CanUseCapability(uid, Ext::Capability::Encryption)) {
		return {};
	}

	const auto path = document->filepath(true);
	if (path.isEmpty()) {
		if (allowAutoDownload
			&& !document->loading()
			&& document->size > 0
			&& document->size <= kAutoDownloadLimitBytes
			&& Ext::HasSavedChatKeyForUser(uid, dialogId)) {
			AttachDownloadWatcher(item, document);
			document->save(
				item->fullId(),
				QString(),
				LoadFromCloudOrLocal,
				true);
		} else if (document->loading()) {
			AttachDownloadWatcher(item, document);
		}
		return { .decrypting = document->loading() };
	}

	MediaCache().insert(docId, DecryptedMediaCacheEntry{
		.uid = uid,
		.dialogId = dialogId,
		.generation = gen,
		.inFlight = true,
	});

	const auto fullId = item->fullId();
	const auto date = item->date();
	const auto captionMeta = ExtractMediaMeta(item);
	const auto weakSession = base::make_weak(session);
	crl::async([=] {
		QFile f(path);
		if (!f.open(QIODevice::ReadOnly)
			|| f.size() > kMaxAgencSizeBytes + 1024 * 1024) {
			crl::on_main(weakSession, [=] {
				MediaCache()[docId] = {
					.uid = uid,
					.dialogId = dialogId,
					.generation = gen,
					.failed = true,
				};
			});
			return;
		}
		const auto raw = f.readAll();
		const auto bytes = std::vector<uint8_t>(
			reinterpret_cast<const uint8_t*>(raw.constData()),
			reinterpret_cast<const uint8_t*>(raw.constData()) + raw.size());
		auto meta = Ext::FileMediaMeta();
		const auto plain = Ext::DecryptFileForDialog(uid, dialogId, bytes, &meta);
		if (!plain) {
			crl::on_main(weakSession, [=] {
				MediaCache()[docId] = {
					.uid = uid,
					.dialogId = dialogId,
					.generation = gen,
					.failed = true,
				};
			});
			return;
		}
		if (captionMeta) {
			if (meta.width <= 0 && captionMeta->meta.width > 0) {
				meta.width = captionMeta->meta.width;
			}
			if (meta.height <= 0 && captionMeta->meta.height > 0) {
				meta.height = captionMeta->meta.height;
			}
			if (meta.durationSec <= 0.0 && captionMeta->meta.durationSec > 0.0) {
				meta.durationSec = captionMeta->meta.durationSec;
			}
			if (meta.waveformHex.empty() && !captionMeta->meta.waveformHex.empty()) {
				meta.waveformHex = captionMeta->meta.waveformHex;
			}
		}
		const auto decName = SanitizeFileName(
			QString::fromUtf8(meta.fileName.data(), int(meta.fileName.size())));
		const auto decDir = cWorkingDir()
			+ u"tdata/ag_dec_in/owner_%1/%2/%3/"_q.arg(
				QString::number(uid),
				QString::number(dialogId),
				QString::number(docId));
		QDir().mkpath(decDir);
		const auto decPath = decDir + decName;
		const auto plainQ = QByteArray(
			reinterpret_cast<const char*>(plain->data()),
			int(plain->size()));
		{
			QFile out(decPath);
			if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
				crl::on_main(weakSession, [=] {
					MediaCache()[docId] = {
						.uid = uid,
						.dialogId = dialogId,
						.generation = gen,
						.failed = true,
					};
				});
				return;
			}
			out.write(plainQ);
			out.close();
		}
		crl::on_main(weakSession, [=] {
			if (details::CurrentCacheGeneration() != gen) {
				return;
			}
			PhotoData *proxyPhoto = nullptr;
			DocumentData *proxyDoc = nullptr;
			if (meta.mediaKind == "photo") {
				proxyPhoto = BuildProxyPhoto(
					session,
					docId,
					date,
					decPath);
			}
			if (!proxyPhoto) {
				proxyDoc = BuildProxyDocument(
					session,
					docId,
					date,
					decPath,
					meta,
					qint64(plainQ.size()),
					plainQ);
			}
			MediaCache()[docId] = DecryptedMediaCacheEntry{
				.uid = uid,
				.dialogId = dialogId,
				.generation = gen,
				.photo = proxyPhoto,
				.document = proxyDoc,
				.filePath = decPath,
				.inFlight = false,
				.failed = (!proxyPhoto && !proxyDoc),
			};
			if (const auto liveItem = session->data().message(fullId)) {
				session->data().requestItemTextRefresh(liveItem);
				session->data().requestItemViewRefresh(liveItem);
				session->data().requestItemResize(liveItem);
				session->changes().messageUpdated(
					liveItem,
					Data::MessageUpdate::Flag::Edited);
				liveItem->history()->updateChatListEntry();
			}
		});
	});
	return { .decrypting = true };
}


bool PrepareOutgoingEncryptedFile(
		not_null<History*> history,
		const QString &sourcePath,
		const QByteArray &sourceContent,
		const QString &mediaKind,
		const QString &userCaption,
		int width,
		int height,
		double durationSec,
		QString &outAgencPath,
		QString &outEncryptedCaption,
		const VoiceWaveform &waveform) {
	const auto peer = history->peer;
	const auto activeUserId = qint64(history->session().userId().bare);
	const auto dialogId = DialogIdForPeer(peer);
	if (!Ext::IsChatFileEncryptionEnabled(activeUserId, dialogId)) {
		return false;
	}
	auto rawBytes = sourceContent;
	if (rawBytes.isEmpty() && !sourcePath.isEmpty()) {
		QFile f(sourcePath);
		if (!f.open(QIODevice::ReadOnly) || f.size() > kMaxAgencSizeBytes) {
			return false;
		}
		rawBytes = f.readAll();
	}
	if (rawBytes.size() > kMaxAgencSizeBytes) {
		return false;
	}
	const auto fileName = SanitizeFileName(
		!sourcePath.isEmpty() ? QFileInfo(sourcePath).fileName() : u"file.bin"_q);
	const auto mime = QMimeDatabase().mimeTypeForFile(fileName).name();
	auto meta = Ext::FileMediaMeta();
	meta.fileName = fileName.toStdString();
	meta.mimeType = mime.isEmpty() ? "application/octet-stream" : mime.toStdString();
	meta.originalSize = int64_t(rawBytes.size());
	meta.mediaKind = mediaKind.isEmpty() ? "file" : mediaKind.toStdString();
	meta.width = width;
	meta.height = height;
	meta.durationSec = durationSec;
	if (!waveform.isEmpty()) {
		const auto wfHex = HexFromWaveform(waveform);
		meta.waveformHex = std::string(wfHex.constData(), size_t(wfHex.size()));
	}

	const auto vec = std::vector<uint8_t>(
		reinterpret_cast<const uint8_t*>(rawBytes.constData()),
		reinterpret_cast<const uint8_t*>(rawBytes.constData()) + rawBytes.size());
	const auto sealed = Ext::EncryptFileForDialog(activeUserId, dialogId, vec, meta);
	if (!sealed) {
		return false;
	}
	const auto wrappedCap = Ext::WrapFileCaption(meta, userCaption.toStdString());
	const auto encCap = Ext::EncryptOutgoingText(activeUserId, dialogId, wrappedCap);
	if (!encCap) {
		return false;
	}
	const auto outDir = cWorkingDir() + u"tdata/authorgram/enc_out/"_q;
	QDir().mkpath(outDir);
	const auto outPath = outDir + u"ag_%1.agenc"_q.arg(RandomHex24());
	QFile out(outPath);
	if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		return false;
	}
	const auto written = out.write(
		reinterpret_cast<const char*>(sealed->data()),
		qint64(sealed->size()));
	if (written != qint64(sealed->size())) {
		out.remove();
		return false;
	}
	out.close();
	outAgencPath = outPath;
	outEncryptedCaption = QString::fromUtf8(encCap->data(), int(encCap->size()));
	return true;
}

bool TryDecryptAndOpenDocument(
		Window::SessionController *controller,
		not_null<DocumentData*> document,
		HistoryItem *item,
		Fn<void()> opened) {
	const auto fname = document->filename();
	if (!Ext::IsAgencFileName(fname.toStdString())) {
		return false;
	}
	const auto path = document->filepath(true);
	if (path.isEmpty()) {
		if (controller) {
			controller->showToast(tr::lng_authorgram_crypto_downloading_file(tr::now));
		}
		if (item) {
			AttachDownloadWatcher(item, document);
		}
		if (!document->loading()) {
			document->save(item ? item->fullId() : Data::FileOrigin(), QString());
		}
		return true;
	}
	if (item) {
		const auto resolved = ResolveDecryptedMedia(item, document, false);
		if (resolved.photo && controller) {
			controller->openPhoto(resolved.photo, { item->fullId() });
			if (opened) {
				opened();
			}
			return true;
		}
		if (resolved.document && controller) {
			if (resolved.document->isVideoFile()
				|| resolved.document->isVideoMessage()
				|| resolved.document->isAudioFile()
				|| resolved.document->isVoiceMessage()) {
				controller->openDocument(
					resolved.document,
					true,
					{ item->fullId() },
					nullptr,
					std::nullopt,
					std::move(opened));
				return true;
			}
		}
		if (!resolved.filePath.isEmpty()) {
			File::Launch(resolved.filePath);
			if (opened) {
				opened();
			}
			return true;
		}
	}
	QFile file(path);
	if (!file.open(QIODevice::ReadOnly)
		|| file.size() > kMaxAgencSizeBytes + 1024 * 1024) {
		if (controller) {
			controller->showToast(tr::lng_authorgram_crypto_decrypt_failed(tr::now));
		}
		return true;
	}
	const auto raw = file.readAll();
	const auto activeUserId = item
		? qint64(item->history()->session().userId().bare)
		: (controller ? qint64(controller->session().userId().bare) : 0);
	const auto dialogId = item
		? DialogIdForPeer(item->history()->peer)
		: 0;
	const auto bytes = std::vector<uint8_t>(
		reinterpret_cast<const uint8_t*>(raw.constData()),
		reinterpret_cast<const uint8_t*>(raw.constData()) + raw.size());
	auto meta = Ext::FileMediaMeta();
	const auto plain = Ext::DecryptFileForDialog(activeUserId, dialogId, bytes, &meta);
	if (!plain) {
		if (controller) {
			controller->showToast(tr::lng_authorgram_crypto_decrypt_failed(tr::now));
		}
		return true;
	}
	const auto decName = SanitizeFileName(
		QString::fromUtf8(meta.fileName.data(), int(meta.fileName.size())));
	const auto decDir = cWorkingDir()
		+ u"tdata/ag_dec_in/owner_%1/%2/%3/"_q.arg(
			QString::number(activeUserId),
			QString::number(dialogId),
			QString::number(document->id));
	QDir().mkpath(decDir);
	const auto decPath = decDir + decName;
	QFile out(decPath);
	if (out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		out.write(
			reinterpret_cast<const char*>(plain->data()),
			qint64(plain->size()));
		out.close();
		File::Launch(decPath);
		if (opened) {
			opened();
		}
	}
	return true;
}


SmartForwardPayload PrepareSmartForward(
		not_null<HistoryItem*> item,
		not_null<History*> destHistory) {
	SmartForwardPayload res;
	const auto uid = qint64(destHistory->session().userId().bare);
	const auto sourceDialogId = DialogIdForPeer(item->history()->peer);
	const auto destDialogId = DialogIdForPeer(destHistory->peer);
	const auto media = item->media();
	const auto doc = media ? media->document() : nullptr;
	const auto origUtf8 = item->originalText().text.toUtf8();
	const auto origStr = std::string(origUtf8.constData(), size_t(origUtf8.size()));

	Ext::ForwardMediaSpec spec;
	spec.isAgenc = doc && Ext::IsAgencFileName(doc->filename().toStdString());
	spec.hasMedia = (media != nullptr);
	spec.sourceIsEncryptedText = Ext::IsEncryptedMessageMarker(origStr);
	spec.sourceDialogId = sourceDialogId;
	spec.destDialogId = destDialogId;

	res.decision = Ext::DecideSmartForward(uid, spec);
	if (res.decision == Ext::ForwardDecision::NativeForward) {
		res.ready = true;
		return res;
	}
	if (!spec.hasMedia) {
		if (spec.sourceIsEncryptedText) {
			const auto dec = Ext::DecryptIncomingText(uid, sourceDialogId, origStr);
			if (!dec) {
				return res;
			}
			Ext::FileMediaMeta meta;
			std::string userCap;
			if (Ext::UnwrapFileCaption(*dec, &meta, &userCap)) {
				res.plainText = QString::fromUtf8(userCap.data(), int(userCap.size()));
			} else {
				res.plainText = QString::fromUtf8(dec->data(), int(dec->size()));
			}
		} else {
			res.plainText = item->originalText().text;
		}
		res.decision = Ext::ForwardDecision::ResendTextForDest;
		res.ready = !res.plainText.isEmpty();
		return res;
	}
	if (doc && spec.isAgenc) {
		const auto path = doc->filepath(true);
		if (path.isEmpty()) {
			if (!doc->loading()) {
				doc->save(item->fullId(), QString());
			}
			res.pendingDownload = true;
			return res;
		}
		QFile f(path);
		if (!f.open(QIODevice::ReadOnly)
			|| f.size() > kMaxAgencSizeBytes + 1024 * 1024) {
			return res;
		}
		const auto raw = f.readAll();
		const auto bytes = std::vector<uint8_t>(
			reinterpret_cast<const uint8_t*>(raw.constData()),
			reinterpret_cast<const uint8_t*>(raw.constData()) + raw.size());
		Ext::FileMediaMeta meta;
		const auto plain = Ext::DecryptFileForDialog(uid, sourceDialogId, bytes, &meta);
		if (!plain) {
			return res;
		}
		if (spec.sourceIsEncryptedText) {
			if (const auto decCap = Ext::DecryptIncomingText(uid, sourceDialogId, origStr)) {
				Ext::FileMediaMeta capMeta;
				std::string userCap;
				if (Ext::UnwrapFileCaption(*decCap, &capMeta, &userCap)) {
					res.caption = QString::fromUtf8(userCap.data(), int(userCap.size()));
				} else {
					res.caption = QString::fromUtf8(decCap->data(), int(decCap->size()));
				}
			}
		}
		const auto tmpDir = cWorkingDir()
			+ u"tdata/authorgram/fwd_tmp/%1/"_q.arg(RandomHex24());
		QDir().mkpath(tmpDir);
		const auto tmpPath = tmpDir + SanitizeFileName(
			QString::fromUtf8(meta.fileName.data(), int(meta.fileName.size())));
		QFile out(tmpPath);
		if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
			return res;
		}
		out.write(reinterpret_cast<const char*>(plain->data()), qint64(plain->size()));
		out.close();
		res.decryptedFilePath = tmpPath;
		res.mediaKind = QString::fromStdString(meta.mediaKind);
		res.ready = true;
	} else if (res.decision == Ext::ForwardDecision::EncryptForDest) {
		const auto plainCap = item->originalText().text;
		if (doc) {
			const auto path = doc->filepath(true);
			if (path.isEmpty()) {
				if (!doc->loading()) {
					doc->save(item->fullId(), QString());
				}
				res.pendingDownload = true;
				return res;
			}
			res.decryptedFilePath = path;
			res.mediaKind = doc->isVoiceMessage()
				? u"voice"_q
				: doc->isVideoMessage()
				? u"round"_q
				: doc->isVideoFile()
				? u"video"_q
				: u"file"_q;
			res.caption = plainCap;
			res.ready = true;
		} else if (const auto photo = media ? media->photo() : nullptr) {
			const auto view = photo->createMediaView();
			if (!view->loaded()) {
				view->wanted(Data::PhotoSize::Large, item->fullId());
				res.pendingDownload = true;
				return res;
			}
			const auto tmpDir = cWorkingDir()
				+ u"tdata/authorgram/fwd_tmp/%1/"_q.arg(RandomHex24());
			QDir().mkpath(tmpDir);
			const auto tmpPath = tmpDir + u"photo.jpg"_q;
			if (!view->saveToFile(tmpPath)) {
				return res;
			}
			res.decryptedFilePath = tmpPath;
			res.mediaKind = u"photo"_q;
			res.caption = plainCap;
			res.ready = true;
		}
	}
	return res;
}

namespace details {

void ClearMediaDecryptionCache() {
	MediaCache().clear();
}

} // namespace details

} // namespace AuthorGram::CryptoUi
