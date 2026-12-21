// Generated from proto/authorgram/settings/v1/history.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/history.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/history.h"

namespace AuthorGram::Hooks::HistorySettings {

bool HistorySaveDeleted(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistorySaveDeleted);
}

rpl::producer<bool> HistorySaveDeletedValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistorySaveDeleted);
}

bool HistorySaveEdits(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistorySaveEdits);
}

rpl::producer<bool> HistorySaveEditsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistorySaveEdits);
}

bool HistoryIncludeBots(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryIncludeBots);
}

rpl::producer<bool> HistoryIncludeBotsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryIncludeBots);
}

bool HistoryKeepDeletedInPlace(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepDeletedInPlace);
}

rpl::producer<bool> HistoryKeepDeletedInPlaceValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepDeletedInPlace);
}

bool HistoryQuoteDeletedReplies(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryQuoteDeletedReplies);
}

rpl::producer<bool> HistoryQuoteDeletedRepliesValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryQuoteDeletedReplies);
}

bool HistoryKeepExpiredMedia(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepExpiredMedia);
}

rpl::producer<bool> HistoryKeepExpiredMediaValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepExpiredMedia);
}

bool HistoryKeepRemovedChats(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepRemovedChats);
}

rpl::producer<bool> HistoryKeepRemovedChatsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryKeepRemovedChats);
}

int HistoryRetentionDays(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryRetentionDays);
}

rpl::producer<int> HistoryRetentionDaysValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryRetentionDays);
}

int HistoryMaxRecords(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryMaxRecords);
}

rpl::producer<int> HistoryMaxRecordsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryMaxRecords);
}

QByteArray HistoryExcludedPeers(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramKHistorySettings::kHistoryExcludedPeers);
}

rpl::producer<QByteArray> HistoryExcludedPeersValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramKHistorySettings::kHistoryExcludedPeers);
}

} // namespace AuthorGram::Hooks::HistorySettings
