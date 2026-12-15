// Generated from proto/authorgram/settings/v1/ghost.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/ghost.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/ghost.h"

namespace AuthorGram::Hooks::Ghost {

bool GhostMode(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostMode);
}

rpl::producer<bool> GhostModeValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostMode);
}

bool GhostAllAccounts() {
	return ForDevice().Get(AuthorGram::AuthorGramGhost::kGhostAllAccounts);
}

rpl::producer<bool> GhostAllAccountsValue() {
	return ForDevice().Value(AuthorGram::AuthorGramGhost::kGhostAllAccounts);
}

bool GhostHideReadReceipts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostHideReadReceipts);
}

rpl::producer<bool> GhostHideReadReceiptsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostHideReadReceipts);
}

bool GhostHideStoryViews(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostHideStoryViews);
}

rpl::producer<bool> GhostHideStoryViewsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostHideStoryViews);
}

bool GhostHideOnline(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostHideOnline);
}

rpl::producer<bool> GhostHideOnlineValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostHideOnline);
}

bool GhostHideTyping(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostHideTyping);
}

rpl::producer<bool> GhostHideTypingValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostHideTyping);
}

bool GhostHideViewIncrements(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostHideViewIncrements);
}

rpl::producer<bool> GhostHideViewIncrementsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostHideViewIncrements);
}

bool GhostMarkReadAfterSending(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostMarkReadAfterSending);
}

rpl::producer<bool> GhostMarkReadAfterSendingValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostMarkReadAfterSending);
}

bool GhostExplicitReadReceipts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostExplicitReadReceipts);
}

rpl::producer<bool> GhostExplicitReadReceiptsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostExplicitReadReceipts);
}

QString ReadReceiptExceptions(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kReadReceiptExceptions);
}

rpl::producer<QString> ReadReceiptExceptionsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kReadReceiptExceptions);
}

bool GhostSendSilently(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostSendSilently);
}

rpl::producer<bool> GhostSendSilentlyValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostSendSilently);
}

bool GhostUseScheduledMessages(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::AuthorGramGhost::kGhostUseScheduledMessages);
}

rpl::producer<bool> GhostUseScheduledMessagesValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::AuthorGramGhost::kGhostUseScheduledMessages);
}

} // namespace AuthorGram::Hooks::Ghost
