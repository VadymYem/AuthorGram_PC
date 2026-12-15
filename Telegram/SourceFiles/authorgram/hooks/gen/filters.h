// Generated from proto/authorgram/settings/v1/filters.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <gsl/pointers>
#include <rpl/producer.h>

namespace Main {
class Session;
} // namespace Main

namespace AuthorGram::Hooks::Filters {

[[nodiscard]] QByteArray Rules(gsl::not_null<Main::Session*> session);
[[nodiscard]] rpl::producer<QByteArray> RulesValue(gsl::not_null<Main::Session*> session);
[[nodiscard]] QString RuleSubscription();
[[nodiscard]] rpl::producer<QString> RuleSubscriptionValue();
[[nodiscard]] QByteArray SubscribedRules();
[[nodiscard]] rpl::producer<QByteArray> SubscribedRulesValue();
[[nodiscard]] QString HiddenMessages(gsl::not_null<Main::Session*> session);
[[nodiscard]] rpl::producer<QString> HiddenMessagesValue(gsl::not_null<Main::Session*> session);
[[nodiscard]] QByteArray KeywordAlerts(gsl::not_null<Main::Session*> session);
[[nodiscard]] rpl::producer<QByteArray> KeywordAlertsValue(gsl::not_null<Main::Session*> session);

} // namespace AuthorGram::Hooks::Filters
