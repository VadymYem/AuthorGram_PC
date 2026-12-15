// Generated from proto/authorgram/settings/v1/history.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::AuthorGramKHistorySettings {

[[nodiscard]] bool ValidHistoryExclusions(const QByteArray &value);

inline constexpr auto kHistorySaveDeleted = Option<bool>{
	"authorgram.historySaveDeleted",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_save_deleted",
	0 };
inline constexpr auto kHistorySaveEdits = Option<bool>{
	"authorgram.historySaveEdits",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_save_edits",
	0 };
inline constexpr auto kHistoryIncludeBots = Option<bool>{
	"authorgram.historyIncludeBots",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_include_bots",
	0 };
inline constexpr auto kHistoryKeepDeletedInPlace = Option<bool>{
	"authorgram.historyKeepDeletedInPlace",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_keep_deleted_in_place",
	0 };
inline constexpr auto kHistoryQuoteDeletedReplies = Option<bool>{
	"authorgram.historyQuoteDeletedReplies",
	Scope::Account,
	true,
	Category::Privacy,
	"lng_authorgram_history_quote_deleted_replies",
	0 };
inline constexpr auto kHistoryKeepExpiredMedia = Option<bool>{
	"authorgram.historyKeepExpiredMedia",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_keep_expired_media",
	0 };
inline constexpr auto kHistoryKeepRemovedChats = Option<bool>{
	"authorgram.historyKeepRemovedChats",
	Scope::Account,
	false,
	Category::Privacy,
	"lng_authorgram_history_keep_removed_chats",
	0 };
inline constexpr auto kHistoryRetentionDays = Option<int>{
	"authorgram.historyRetentionDays",
	Scope::Account,
	0,
	Category::Privacy,
	"lng_authorgram_history_retention_days",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 3650));
	} };
inline constexpr auto kHistoryMaxRecords = Option<int>{
	"authorgram.historyMaxRecords",
	Scope::Account,
	0,
	Category::Privacy,
	"lng_authorgram_history_max_records",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 10000000));
	} };
inline const auto kHistoryExcludedPeers = Option<QByteArray>{
	"authorgram.historyExcludedPeers",
	Scope::Account,
	QByteArray(),
	Category::Privacy,
	"lng_authorgram_history_excluded_peers",
	static_cast<unsigned>(Flag::Hidden),
	&ValidHistoryExclusions };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kHistorySaveDeleted));
	Expects(registry.Add(kHistorySaveEdits));
	Expects(registry.Add(kHistoryIncludeBots));
	Expects(registry.Add(kHistoryKeepDeletedInPlace));
	Expects(registry.Add(kHistoryQuoteDeletedReplies));
	Expects(registry.Add(kHistoryKeepExpiredMedia));
	Expects(registry.Add(kHistoryKeepRemovedChats));
	Expects(registry.Add(kHistoryRetentionDays));
	Expects(registry.Add(kHistoryMaxRecords));
	Expects(registry.Add(kHistoryExcludedPeers));
}

} // namespace AuthorGram::AuthorGramKHistorySettings
