#include "authorgram/ag_crypto_ui.h"

#include "authorgram/ag_badges_ui.h"
#include "authorgram/ag_support_ui.h"
#include "base/bytes.h"
#include "base/random.h"
#include "base/unixtime.h"
#include "core/application.h"
#include "core/file_utilities.h"
#include "data/data_changes.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_file_origin.h"
#include "data/data_folder.h"
#include "data/data_media_types.h"
#include "data/data_peer.h"
#include "data/data_photo.h"
#include "data/data_photo_media.h"
#include "data/data_session.h"
#include "dialogs/dialogs_indexed_list.h"
#include "dialogs/dialogs_main_list.h"
#include "dialogs/dialogs_row.h"
#include "history/history.h"
#include "history/history_item.h"
#include "history/view/history_view_element.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "media/clip/media_clip_reader.h"
#include "settings.h"
#include "ui/chat/attach/attach_prepare.h"
#include "ui/image/image_location_factory.h"
#include "ui/image/image_prepare.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/password_input.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <crl/crl_async.h>
#include <crl/crl_on_main.h>
#include <rpl/event_stream.h>

#include <QtCore/QBuffer>
#include <QtCore/QCache>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QHash>
#include <QtCore/QMimeDatabase>
#include <QtCore/QPointer>
#include <QtCore/QSet>
#include <QtCore/QtMath>
#include <QtGui/QPainter>
#include <QtSvg/QSvgRenderer>

#include <atomic>

namespace AuthorGram::CryptoUi {
namespace {

constexpr auto kMaxAgencSizeBytes = qint64(64) * 1024 * 1024;
constexpr auto kAutoDownloadLimitBytes = qint64(16) * 1024 * 1024;

struct CachedDecrypt {
	FullMsgId id;
	int64_t dialogId = 0;
	uint64_t generation = 0;
	QString rawText;
	bool hadKey = false;
	TextWithEntities result;
};

std::atomic<uint64_t> gCacheGeneration{ 1 };

QCache<quintptr, CachedDecrypt> &DecryptCache() {
	static QCache<quintptr, CachedDecrypt> cache(4096);
	return cache;
}

rpl::event_stream<int64_t> &ChangeStream() {
	static rpl::event_stream<int64_t> stream;
	return stream;
}

[[nodiscard]] bool StartsWithEncryptedMarker(const QString &text) {
	if (text.isEmpty()) {
		return false;
	}
	const auto trimmed = text.trimmed();
	static const auto kMarker = QString::fromUtf8("\xF0\x9F\x9B\xA1" "AG:");
	static const auto kMarkerVs16 = QString::fromUtf8(
		"\xF0\x9F\x9B\xA1\xEF\xB8\x8F" "AG:");
	return trimmed.startsWith(kMarker) || trimmed.startsWith(kMarkerVs16);
}

void RefreshHistoryItems(not_null<History*> history) {
	auto &owner = history->owner();
	auto &changes = history->session().changes();
	auto seen = QSet<HistoryItem*>();
	for (const auto &block : history->blocks) {
		for (const auto &view : block->messages) {
			const auto item = view->data();
			seen.insert(item.get());
			owner.requestItemTextRefresh(item);
			owner.requestItemViewRefresh(item);
			owner.requestItemResize(item);
			changes.messageUpdated(item, Data::MessageUpdate::Flag::Edited);
		}
	}
	for (const auto extra : { history->lastMessage(), history->chatListMessage() }) {
		if (extra && !seen.contains(extra)) {
			const auto item = not_null<HistoryItem*>(extra);
			owner.requestItemTextRefresh(item);
			owner.requestItemViewRefresh(item);
			owner.requestItemResize(item);
			changes.messageUpdated(item, Data::MessageUpdate::Flag::Edited);
		}
	}
	history->updateChatListEntry();
}

[[nodiscard]] QString NormalizePassphraseQt(const QString &raw) {
	return raw.trimmed().normalized(QString::NormalizationForm_KC).trimmed();
}

[[nodiscard]] TextWithEntities DecryptCore(
		int64_t activeUserId,
		int64_t dialogId,
		const QString &sourceText,
		bool *outSuccess) {
	if (outSuccess) {
		*outSuccess = false;
	}
	const auto utf8 = sourceText.toUtf8();
	const auto raw = std::string(utf8.constData(), size_t(utf8.size()));
	const auto dec = Ext::DecryptIncomingText(activeUserId, dialogId, raw);
	if (!dec) {
		return { sourceText };
	}
	if (outSuccess) {
		*outSuccess = true;
	}
	auto meta = Ext::FileMediaMeta();
	auto userCaption = std::string();
	if (Ext::UnwrapFileCaption(*dec, &meta, &userCaption)) {
		const auto cap = QString::fromUtf8(
			userCaption.data(),
			int(userCaption.size()));
		return { cap };
	}
	const auto plain = QString::fromUtf8(dec->data(), int(dec->size()));
	return { plain };
}

} // namespace

int64_t DialogIdForPeer(not_null<const PeerData*> peer) {
	const auto id = peer->id;
	if (peerIsUser(id)) {
		return int64_t(peerToUser(id).bare);
	}
	if (peerIsChat(id)) {
		return -int64_t(peerToChat(id).bare);
	}
	if (peerIsChannel(id)) {
		return -int64_t(peerToChannel(id).bare);
	}
	return 0;
}

rpl::producer<int64_t> EncryptionChanges() {
	return ChangeStream().events();
}

bool IsEncryptedForPeer(not_null<const PeerData*> peer) {
	const auto uid = qint64(peer->session().userId().bare);
	return Ext::IsChatEncrypted(uid, DialogIdForPeer(peer));
}

bool IsFileEncryptedForPeer(not_null<const PeerData*> peer) {
	const auto uid = qint64(peer->session().userId().bare);
	return Ext::IsChatFileEncryptionEnabled(uid, DialogIdForPeer(peer));
}

bool IsEncryptedPayloadText(const QString &text) {
	return StartsWithEncryptedMarker(text);
}

bool IsItemEncrypted(not_null<const HistoryItem*> item) {
	if (StartsWithEncryptedMarker(item->originalText().text)) {
		return true;
	}
	if (const auto media = item->media()) {
		if (const auto doc = media->document()) {
			return Ext::IsAgencFileName(doc->filename().toStdString());
		}
	}
	return false;
}

void InvalidateCacheAndRefresh(
		Main::Session *session,
		History *targetHistory) {
	++gCacheGeneration;
	DecryptCache().clear();
	details::ClearMediaDecryptionCache();
	if (targetHistory) {
		RefreshHistoryItems(targetHistory);
	}
	if (!session) {
		return;
	}
	auto refreshed = QSet<History*>();
	if (targetHistory) {
		refreshed.insert(targetHistory);
	}
	for (const auto &row : *session->data().chatsList()->indexed()) {
		if (const auto h = row->history(); h && !refreshed.contains(h)) {
			refreshed.insert(h);
			RefreshHistoryItems(h);
		}
	}
	if (const auto folder = session->data().folderLoaded(Data::Folder::kId)) {
		for (const auto &row : *folder->chatsList()->indexed()) {
			if (const auto h = row->history(); h && !refreshed.contains(h)) {
				refreshed.insert(h);
				RefreshHistoryItems(h);
			}
		}
	}
	ChangeStream().fire_copy(0);
}

void ShowChatEncryptionBox(
		Window::SessionController *controller,
		not_null<PeerData*> peer) {
	if (!controller) {
		return;
	}
	const auto session = &controller->session();
	const auto uid = qint64(session->userId().bare);
	const auto dialogId = DialogIdForPeer(peer);
	if (Ext::IsSpyDisabledForPeer(Badges::BotApiPeerId(peer))) {
		controller->showToast(tr::lng_authorgram_crypto_unavailable_peer(tr::now));
		return;
	}
	if (!Ext::CanUseCapability(uid, Ext::Capability::Encryption)) {
		ShowSupportAuthorGramBox(controller);
		return;
	}
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_crypto_title());
		const auto statusLabel = box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			rpl::single(Ext::HasSavedChatKeyForUser(uid, dialogId)
				? tr::lng_authorgram_crypto_key_present(tr::now)
				: tr::lng_authorgram_crypto_key_missing(tr::now)),
			st::boxLabel));
		Ui::AddSkip(box->verticalLayout(), 6);

		const auto passRow = box->addRow(object_ptr<Ui::RpWidget>(box));
		const auto passField = Ui::CreateChild<Ui::PasswordInput>(
			passRow,
			st::defaultInputField,
			tr::lng_authorgram_crypto_passphrase_ph());
		passRow->resize(passRow->width(), passField->height());
		passRow->widthValue() | rpl::on_next([=](int w) {
			passField->resize(w, passField->height());
		}, passRow->lifetime());
		box->setFocusCallback([=] { passField->setFocusFast(); });

		Ui::AddSkip(box->verticalLayout(), 8);
		const auto encTextCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_crypto_enable_text(tr::now),
			Ext::IsChatEncrypted(uid, dialogId),
			st::defaultBoxCheckbox));
		const auto encFilesCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_crypto_enable_files(tr::now),
			Ext::IsChatFileEncryptionEnabled(uid, dialogId),
			st::defaultBoxCheckbox));
		Ui::AddSkip(box->verticalLayout(), 6);
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_crypto_about(),
			st::boxDividerLabel));

		const auto history = session->data().history(peer);
		const auto applyToggles = [=] {
			Ext::SetChatEncryptionEnabled(
				uid,
				dialogId,
				encTextCheck->checked(),
				encFilesCheck->checked());
			InvalidateCacheAndRefresh(session, history);
			ChangeStream().fire_copy(dialogId);
		};

		encTextCheck->checkedChanges(
		) | rpl::skip(1) | rpl::on_next([=](bool checked) {
			if (checked && !Ext::HasSavedChatKeyForUser(uid, dialogId)) {
				encTextCheck->setChecked(false);
				controller->showToast(tr::lng_authorgram_crypto_need_key(tr::now));
				return;
			}
			applyToggles();
		}, encTextCheck->lifetime());

		encFilesCheck->checkedChanges(
		) | rpl::skip(1) | rpl::on_next([=](bool checked) {
			if (checked && !encTextCheck->checked()) {
				encFilesCheck->setChecked(false);
				controller->showToast(tr::lng_authorgram_crypto_enable_text_first(tr::now));
				return;
			}
			applyToggles();
		}, encFilesCheck->lifetime());

		box->addButton(tr::lng_settings_save(), [=] {
			const auto rawPass = NormalizePassphraseQt(passField->getLastText());
			if (!rawPass.isEmpty()) {
				const auto passUtf8 = rawPass.toUtf8();
				const auto passStr = std::string(
					passUtf8.constData(),
					size_t(passUtf8.size()));
				if (!Ext::SetChatEncryptionKey(
						uid,
						uid,
						dialogId,
						passStr,
						encFilesCheck->checked())) {
					controller->showToast(tr::lng_authorgram_crypto_invalid_key(tr::now));
					return;
				}
				statusLabel->setText(tr::lng_authorgram_crypto_key_present(tr::now));
			} else if (!Ext::HasSavedChatKeyForUser(uid, dialogId) && encTextCheck->checked()) {
				controller->showToast(tr::lng_authorgram_crypto_need_key(tr::now));
				return;
			}
			Ext::SetChatEncryptionEnabled(
				uid,
				dialogId,
				encTextCheck->checked() || !rawPass.isEmpty(),
				encFilesCheck->checked());
			InvalidateCacheAndRefresh(session, history);
			ChangeStream().fire_copy(dialogId);
			controller->showToast(tr::lng_authorgram_crypto_saved(tr::now));
			box->closeBox();
		});

		if (Ext::HasSavedChatKeyForUser(uid, dialogId)) {
			box->addLeftButton(tr::lng_authorgram_crypto_remove_key(), [=] {
				Ext::RemoveChatEncryptionKey(uid, dialogId);
				InvalidateCacheAndRefresh(session, history);
				ChangeStream().fire_copy(dialogId);
				controller->showToast(tr::lng_authorgram_crypto_removed(tr::now));
				box->closeBox();
			}, st::attentionBoxButton);
		}
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

TextWithEntities DecryptDisplayText(
		not_null<const HistoryItem*> item,
		const TextWithEntities &source) {
	if (!StartsWithEncryptedMarker(source.text)) {
		return source;
	}
	const auto dialogId = DialogIdForPeer(item->history()->peer);
	const auto activeUserId = qint64(item->history()->session().userId().bare);
	const auto gen = gCacheGeneration.load();
	const auto hasKey = Ext::HasSavedChatKeyForUser(activeUserId, dialogId);
	const auto canUse = Ext::CanUseCapability(
		activeUserId,
		Ext::Capability::Encryption);
	const auto key = reinterpret_cast<quintptr>(item.get());
	if (const auto cached = DecryptCache().object(key)) {
		if (cached->id == item->fullId()
			&& cached->dialogId == dialogId
			&& cached->generation == gen
			&& cached->hadKey == hasKey
			&& cached->rawText == source.text) {
			return cached->result;
		}
	}
	auto ok = false;
	const auto result = DecryptCore(activeUserId, dialogId, source.text, &ok);
	if (ok || (hasKey && canUse)) {
		DecryptCache().insert(key, new CachedDecrypt{
			.id = item->fullId(),
			.dialogId = dialogId,
			.generation = gen,
			.rawText = source.text,
			.hadKey = hasKey,
			.result = result,
		});
	}
	return result;
}

TextWithEntities DecryptPreviewText(
		not_null<const HistoryItem*> item,
		const TextWithEntities &source) {
	return DecryptDisplayText(item, source);
}

std::optional<EncryptedMediaSummary> ExtractMediaMeta(
		not_null<const HistoryItem*> item) {
	const auto rawQ = item->originalText().text;
	if (!StartsWithEncryptedMarker(rawQ)) {
		return std::nullopt;
	}
	const auto dialogId = DialogIdForPeer(item->history()->peer);
	const auto activeUserId = qint64(item->history()->session().userId().bare);
	const auto utf8 = rawQ.trimmed().toUtf8();
	const auto dec = Ext::DecryptIncomingText(
		activeUserId,
		dialogId,
		std::string(utf8.constData(), size_t(utf8.size())));
	if (!dec) {
		return std::nullopt;
	}
	auto out = EncryptedMediaSummary();
	auto userCap = std::string();
	if (!Ext::UnwrapFileCaption(*dec, &out.meta, &userCap)) {
		return std::nullopt;
	}
	out.userCaption = QString::fromUtf8(userCap.data(), int(userCap.size()));
	return out;
}

std::vector<QString> EncryptOutgoingChunks(
		not_null<History*> history,
		const QString &plainUtf8,
		bool &outAborted) {
	outAborted = false;
	const auto peer = history->peer;
	const auto activeUserId = qint64(history->session().userId().bare);
	const auto dialogId = DialogIdForPeer(peer);
	if (!Ext::IsChatEncrypted(activeUserId, dialogId)) {
		return {};
	}
	const auto raw = plainUtf8.toUtf8();
	const auto chunks = Ext::SplitPlaintextForWire(
		std::string(raw.constData(), size_t(raw.size())),
		4096);
	if (chunks.empty()) {
		outAborted = true;
		return {};
	}
	auto result = std::vector<QString>();
	result.reserve(chunks.size());
	for (const auto &chunk : chunks) {
		const auto encrypted = Ext::EncryptOutgoingText(activeUserId, dialogId, chunk);
		if (!encrypted) {
			outAborted = true;
			return {};
		}
		result.push_back(QString::fromUtf8(encrypted->data(), int(encrypted->size())));
	}
	return result;
}

QImage CrossedEyeIndicatorImage(int logicalSize) {
	const auto size = std::max(10, logicalSize);
	const auto dpr = std::max(1.0, qreal(style::DevicePixelRatio()));
	const auto key = (uint64_t(size) << 16) | uint64_t(qCeil(dpr * 100.0));
	static QHash<uint64_t, QImage> cache;
	if (const auto it = cache.constFind(key); it != cache.cend()) {
		return *it;
	}
	static const QByteArray kCrossedEyeSvg = QByteArrayLiteral(
		"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"14\" height=\"14\" viewBox=\"0 0 14 14\">"
		"<path fill=\"#ffffff\" d=\"M11.81 12.25c-0.06 0-0.11-0.01-0.17-0.03l-0.14-0.1L1.88 2.5C1.8 2.4 1.76 2.3 1.76 2.19c0-0.11 0.05-0.22 0.13-0.3 0.08-0.08 0.19-0.13 0.3-0.13 0.11 0 0.22 0.04 0.3 0.12l9.63 9.62c0.06 0.06 0.1 0.14 0.12 0.23 0.02 0.08 0 0.17-0.02 0.25-0.04 0.08-0.1 0.15-0.16 0.2-0.08 0.04-0.16 0.07-0.25 0.07ZM6.78 8.64L5.37 7.22 5.34 7.21H5.3L5.28 7.23v0.04c0.05 0.36 0.22 0.7 0.48 0.97 0.27 0.26 0.6 0.43 0.97 0.49h0.04L6.79 8.7V8.67 8.64Zm0.44-3.28l1.42 1.42 0.03 0.02H8.7l0.02-0.03 0.01-0.04c-0.06-0.36-0.23-0.7-0.5-0.97-0.26-0.26-0.6-0.43-0.96-0.49H7.23L7.21 5.3v0.03 0.03Z\"/>"
		"<path fill=\"#ffffff\" d=\"M13.43 7.47c0.09-0.14 0.13-0.3 0.13-0.47 0-0.17-0.05-0.33-0.14-0.48-0.72-1.11-1.66-2.07-2.71-2.74-1.17-0.76-2.45-1.15-3.72-1.15-0.67 0-1.33 0.1-1.96 0.32-0.02 0-0.04 0.01-0.05 0.03L4.96 3.03v0.05l0.02 0.05 1.3 1.29 0.04 0.03h0.06c0.44-0.1 0.9-0.1 1.33 0.02 0.43 0.12 0.83 0.35 1.15 0.67C9.18 5.46 9.4 5.86 9.53 6.3c0.12 0.44 0.13 0.9 0.02 1.33v0.06c0 0.02 0.02 0.03 0.03 0.05l1.86 1.85c0.02 0.02 0.04 0.04 0.07 0.04 0.03 0 0.06-0.01 0.08-0.03 0.71-0.6 1.33-1.32 1.84-2.12ZM7 9.63c-0.4 0-0.79-0.1-1.15-0.27C5.5 9.2 5.18 8.94 4.94 8.62c-0.25-0.31-0.42-0.67-0.5-1.06-0.09-0.39-0.08-0.8 0-1.18V6.33c0-0.02 0-0.04-0.02-0.05L2.59 4.45C2.57 4.43 2.55 4.42 2.52 4.42c-0.03 0-0.05 0-0.08 0.02C1.78 5.01 1.16 5.7 0.6 6.51 0.5 6.65 0.44 6.82 0.44 7c0 0.17 0.04 0.34 0.14 0.48 0.72 1.13 1.65 2.09 2.68 2.76C4.43 10.99 5.7 11.37 7 11.37c0.68 0 1.35-0.1 1.99-0.31 0.02 0 0.03-0.02 0.04-0.03 0.02-0.01 0.03-0.03 0.03-0.05v-0.05c0-0.02-0.02-0.04-0.03-0.05l-1.3-1.3-0.04-0.03H7.62C7.42 9.6 7.2 9.63 7 9.62Z\"/>"
		"</svg>");
	const auto px = qCeil(size * dpr);
	QImage img(px, px, QImage::Format_ARGB32_Premultiplied);
	img.fill(Qt::transparent);
	QSvgRenderer svg(kCrossedEyeSvg);
	QPainter qp(&img);
	qp.setRenderHint(QPainter::Antialiasing, true);
	svg.render(&qp, QRectF(0, 0, px, px));
	qp.end();
	img.setDevicePixelRatio(dpr);
	cache.insert(key, img);
	return img;
}

void PaintTopBarEncryptionLock(
		Painter &p,
		int x,
		int y,
		int logicalSize) {
	const auto size = std::max(10, logicalSize);
	const auto dpr = std::max(1.0, qreal(style::DevicePixelRatio()));
	const auto key = (uint64_t(size) << 16) | uint64_t(qCeil(dpr * 100.0));
	static QHash<uint64_t, QImage> cache;
	auto it = cache.constFind(key);
	if (it == cache.cend()) {
		static const QByteArray kLockSvg = QByteArrayLiteral(
			"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"16\" height=\"16\" viewBox=\"0 0 16 16\">"
			"<path fill=\"#4CAF50\" d=\"M12 7h-1V5a3 3 0 0 0-6 0v2H4a1.5 1.5 0 0 0-1.5 1.5v5A1.5 1.5 0 0 0 4 15h8a1.5 1.5 0 0 0 1.5-1.5v-5A1.5 1.5 0 0 0 12 7ZM6.5 5a1.5 1.5 0 0 1 3 0v2h-3V5Zm2.25 6.38V12.5a.75.75 0 0 1-1.5 0v-1.12a1.25 1.25 0 1 1 1.5 0Z\"/>"
			"</svg>");
		const auto px = qCeil(size * dpr);
		QImage img(px, px, QImage::Format_ARGB32_Premultiplied);
		img.fill(Qt::transparent);
		QSvgRenderer svg(kLockSvg);
		QPainter qp(&img);
		qp.setRenderHint(QPainter::Antialiasing, true);
		svg.render(&qp, QRectF(0, 0, px, px));
		qp.end();
		img.setDevicePixelRatio(dpr);
		it = cache.insert(key, img);
	}
	p.drawImage(QPoint(x, y), *it);
}

namespace details {

uint64_t CurrentCacheGeneration() {
	return gCacheGeneration.load();
}

} // namespace details

} // namespace AuthorGram::CryptoUi
