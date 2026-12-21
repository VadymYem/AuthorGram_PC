#pragma once

#include "authorgram/ext_host.h"
#include "base/basic_types.h"
#include "data/data_types.h"
#include "ui/text/text_entity.h"

#include <rpl/producer.h>

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <QtGui/QImage>

#include <optional>
#include <vector>

class DocumentData;
class History;
class HistoryItem;
class Painter;
class PeerData;
class PhotoData;

namespace Main {
class Session;
} // namespace Main

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::CryptoUi {

struct EncryptedMediaSummary {
	Ext::FileMediaMeta meta;
	QString userCaption;
};

struct DecryptedMediaView {
	PhotoData *photo = nullptr;
	DocumentData *document = nullptr;
	QString filePath;
	bool decrypting = false;
	bool failed = false;
};

[[nodiscard]] int64_t DialogIdForPeer(not_null<const PeerData*> peer);
[[nodiscard]] rpl::producer<int64_t> EncryptionChanges();
[[nodiscard]] bool IsEncryptedForPeer(not_null<const PeerData*> peer);
[[nodiscard]] bool IsFileEncryptedForPeer(not_null<const PeerData*> peer);
[[nodiscard]] bool IsEncryptedPayloadText(const QString &text);
[[nodiscard]] bool IsItemEncrypted(not_null<const HistoryItem*> item);

void InvalidateCacheAndRefresh(
	Main::Session *session = nullptr,
	History *targetHistory = nullptr);

void ShowChatEncryptionBox(
	Window::SessionController *controller,
	not_null<PeerData*> peer);

[[nodiscard]] TextWithEntities DecryptDisplayText(
	not_null<const HistoryItem*> item,
	const TextWithEntities &source);

[[nodiscard]] TextWithEntities DecryptPreviewText(
	not_null<const HistoryItem*> item,
	const TextWithEntities &source);

[[nodiscard]] std::optional<EncryptedMediaSummary> ExtractMediaMeta(
	not_null<const HistoryItem*> item);

[[nodiscard]] DecryptedMediaView ResolveDecryptedMedia(
	not_null<HistoryItem*> item,
	not_null<DocumentData*> document,
	bool allowAutoDownload = true);

[[nodiscard]] std::vector<QString> EncryptOutgoingChunks(
	not_null<History*> history,
	const QString &plainUtf8,
	bool &outAborted);

[[nodiscard]] bool PrepareOutgoingEncryptedFile(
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
	const VoiceWaveform &waveform = {});

[[nodiscard]] bool TryDecryptAndOpenDocument(
	Window::SessionController *controller,
	not_null<DocumentData*> document,
	HistoryItem *item,
	Fn<void()> opened);

[[nodiscard]] QImage CrossedEyeIndicatorImage(int logicalSize);
void PaintTopBarEncryptionLock(
	Painter &p,
	int x,
	int y,
	int logicalSize);

struct SmartForwardPayload {
	Ext::ForwardDecision decision = Ext::ForwardDecision::NativeForward;
	bool ready = false;
	bool pendingDownload = false;
	QString plainText;
	QString decryptedFilePath;
	QString mediaKind;
	QString caption;
};

[[nodiscard]] SmartForwardPayload PrepareSmartForward(
	not_null<HistoryItem*> item,
	not_null<History*> destHistory);

namespace details {

[[nodiscard]] uint64_t CurrentCacheGeneration();
void ClearMediaDecryptionCache();

} // namespace details

} // namespace AuthorGram::CryptoUi
