// Generated from proto/authorgram/settings/v1/filters.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/filters.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/filters.h"

namespace AuthorGram::Hooks::Filters {

QByteArray Rules(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Filters::kRules);
}

rpl::producer<QByteArray> RulesValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Filters::kRules);
}

QString RuleSubscription() {
	return ForDevice().Get(AuthorGram::Filters::kRuleSubscription);
}

rpl::producer<QString> RuleSubscriptionValue() {
	return ForDevice().Value(AuthorGram::Filters::kRuleSubscription);
}

QByteArray SubscribedRules() {
	return ForDevice().Get(AuthorGram::Filters::kSubscribedRules);
}

rpl::producer<QByteArray> SubscribedRulesValue() {
	return ForDevice().Value(AuthorGram::Filters::kSubscribedRules);
}

QString HiddenMessages(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Filters::kHiddenMessages);
}

rpl::producer<QString> HiddenMessagesValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Filters::kHiddenMessages);
}

QByteArray KeywordAlerts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Filters::kKeywordAlerts);
}

rpl::producer<QByteArray> KeywordAlertsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Filters::kKeywordAlerts);
}

} // namespace AuthorGram::Hooks::Filters
