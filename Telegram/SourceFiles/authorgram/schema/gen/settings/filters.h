// Generated from proto/authorgram/settings/v1/filters.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/codec.h"

namespace AuthorGram::Filters {

[[nodiscard]] bool Validate(const QByteArray &value);
[[nodiscard]] bool ValidRuleList(const QByteArray &value);
[[nodiscard]] bool ValidHiddenMessages(const QString &value);
[[nodiscard]] bool ValidKeywordAlertsBytes(const QByteArray &value);

inline const auto kRules = Option<QByteArray>{
	"authorgram.filters",
	Scope::Account,
	QByteArray(),
	Category::Rules,
	"lng_authorgram_filter_rules",
	static_cast<unsigned>(Flag::RefreshMessageView),
	&Validate };
inline const auto kRuleSubscription = Option<QString>{
	"authorgram.ruleSubscription",
	Scope::Device,
	QString(),
	Category::Rules,
	"lng_authorgram_filter_subscription",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 2048) && (Codec::Matches(value, QString::fromUtf8("^(https://[^\\s]+)?$"))));
	} };
inline const auto kSubscribedRules = Option<QByteArray>{
	"authorgram.subscribedRules",
	Scope::Device,
	QByteArray(),
	Category::Rules,
	"lng_authorgram_filter_subscription",
	static_cast<unsigned>(Flag::RefreshMessageView) | static_cast<unsigned>(Flag::Hidden),
	&ValidRuleList };
inline const auto kHiddenMessages = Option<QString>{
	"authorgram.hiddenMessages",
	Scope::Account,
	QString(),
	Category::Rules,
	"lng_authorgram_hidden_messages",
	static_cast<unsigned>(Flag::RefreshMessageView),
	&ValidHiddenMessages };
inline const auto kKeywordAlerts = Option<QByteArray>{
	"authorgram.keywordAlerts",
	Scope::Account,
	QByteArray(),
	Category::Rules,
	"lng_authorgram_keyword_alerts",
	0,
	&ValidKeywordAlertsBytes };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kRules));
	Expects(registry.Add(kRuleSubscription));
	Expects(registry.Add(kSubscribedRules));
	Expects(registry.Add(kHiddenMessages));
	Expects(registry.Add(kKeywordAlerts));
}

} // namespace AuthorGram::Filters
