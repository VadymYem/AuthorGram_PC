#include "authorgram/hooks/ghost.h"
#include "authorgram/hooks/history.h"
#include "authorgram/hooks/send.h"
#include "authorgram/hooks/gen/compose.h"

#include "api/api_common.h"
#include "data/data_msg_id.h"
#include "history/history.h"
#include "history/history_item.h"
#include "scheme.h"

namespace AuthorGram::Hooks {

bool AllowOnline(gsl::not_null<Main::Session*>) {
	return true;
}

bool AllowReadReceipt(gsl::not_null<Main::Session*>) {
	return true;
}

bool AllowReadReceiptIn(gsl::not_null<::History*>) {
	return true;
}

bool AllowTyping(gsl::not_null<Main::Session*>) {
	return true;
}

bool AllowStoryView(gsl::not_null<Main::Session*>) {
	return true;
}

bool AllowViewIncrement(gsl::not_null<Main::Session*>) {
	return true;
}

QString GhostStatus(
		gsl::not_null<Main::Session*>,
		const QString &status) {
	return status;
}

ForcedReadReceipt::ForcedReadReceipt() = default;
ForcedReadReceipt::~ForcedReadReceipt() = default;

ExplicitReadReceipts::ExplicitReadReceipts(gsl::not_null<Main::Session*>) {
}

ExplicitReadReceipts::~ExplicitReadReceipts() = default;

void OnSendingMessage(gsl::not_null<::History*>) {
}

bool ReadInboxLocally(
		gsl::not_null<::History*>,
		MsgId,
		std::optional<int>) {
	return false;
}

void BindGhostToggle(
		gsl::not_null<Ui::SettingsButton*>,
		gsl::not_null<Main::Session*>) {
}

std::vector<gsl::not_null<HistoryItem*>> OnServerDeleted(
		std::vector<gsl::not_null<HistoryItem*>> items) {
	return items;
}

void OnBeforeEdition(
		gsl::not_null<HistoryItem*>,
		const TextWithEntities &) {
}

template <typename Message>
void OnMessageReceived(
		gsl::not_null<::History*>,
		qint64,
		const Message &) {
}

template <typename Message>
void OnMessageEdited(
		gsl::not_null<HistoryItem*>,
		const Message &) {
}

template void OnMessageReceived<MTPMessage>(
	gsl::not_null<::History*> history,
	qint64 id,
	const MTPMessage &message);
template void OnMessageEdited<MTPMessage>(
	gsl::not_null<HistoryItem*> item,
	const MTPMessage &message);

std::vector<gsl::not_null<HistoryItem*>> OnExpiredMessages(
		std::vector<gsl::not_null<HistoryItem*>> items) {
	return items;
}

bool KeepExpiredMedia(gsl::not_null<const HistoryItem*>) {
	return false;
}

void OnHistorySliceAdded(gsl::not_null<::History*>) {
}

QString DeletedReplyText(
		gsl::not_null<::History*>,
		qint64,
		const QString &fallback) {
	return fallback;
}

void QuoteDeletedReply(Api::SendAction &, TextWithEntities &) {
}

FullReplyTo DetachDeletedReply(const Api::SendAction &action) {
	return action.replyTo;
}

FullReplyTo UploadReplyTo(const Api::SendAction &action) {
	return action.replyTo;
}

void OnUploadPrepared(
		gsl::not_null<::History*>,
		FileLoadTo &,
		FullMsgId) {
}

void OnMediaSending(
		gsl::not_null<HistoryItem*>,
		const Api::SendOptions &) {
}

std::optional<TextWithEntities> DeletedReplyPreviewName(
		gsl::not_null<HistoryItem*>) {
	return std::nullopt;
}

FadedPaint::FadedPaint(QPainter &p, gsl::not_null<const HistoryItem*>)
: _p(p) {
}

FadedPaint::~FadedPaint() = default;

void ApplySendOptions(
		gsl::not_null<::History*>,
		Api::SendOptions &options) {
	if (Compose::SendSilently()) {
		options.silent = true;
	}
}

} // namespace AuthorGram::Hooks
