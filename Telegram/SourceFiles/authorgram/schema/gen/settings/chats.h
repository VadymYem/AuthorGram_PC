// Generated from proto/authorgram/settings/v1/chats.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Chats {

[[nodiscard]] bool ValidChatSort(const int &value);
[[nodiscard]] bool ValidHiddenFolderIds(const QString &value);
[[nodiscard]] bool ValidManagedFolderIds(const QString &value);
[[nodiscard]] bool ValidRecentChats(const QString &value);
[[nodiscard]] bool ValidReadingPositions(const QString &value);
[[nodiscard]] bool ValidLocalPins(const QString &value);

inline constexpr auto kCompactList = Option<bool>{
	"authorgram.chatListCompact",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_compact_chat_list",
	static_cast<unsigned>(Flag::RefreshDialogList) };
inline constexpr auto kPreviewLines = Option<int>{
	"authorgram.chatPreviewLines",
	Scope::Device,
	0,
	Category::Chats,
	"lng_authorgram_chat_preview_lines",
	static_cast<unsigned>(Flag::RefreshDialogList),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 3));
	} };
inline constexpr auto kChatSort = Option<int>{
	"authorgram.chatSort",
	Scope::Device,
	0,
	Category::Chats,
	"lng_authorgram_chat_sort",
	0,
	&ValidChatSort };
inline constexpr auto kHideSavedAndArchivedPreviews = Option<bool>{
	"authorgram.hideSavedAndArchivedPreviews",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_saved_and_archived_previews",
	static_cast<unsigned>(Flag::RefreshDialogList) };
inline constexpr auto kHideStories = Option<bool>{
	"authorgram.hideStories",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_stories",
	0 };
inline constexpr auto kSearchOwnChatsOnly = Option<bool>{
	"authorgram.searchOwnChatsOnly",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_search_own_chats_only",
	0 };
inline constexpr auto kStartupFolderMode = Option<int>{
	"authorgram.startupFolderMode",
	Scope::Account,
	0,
	Category::Chats,
	"lng_authorgram_startup_folder",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline constexpr auto kHideAllChatsFolder = Option<bool>{
	"authorgram.hideAllChatsFolder",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_all_chats_folder",
	0 };
inline constexpr auto kShowArchiveInFolders = Option<bool>{
	"authorgram.showArchiveInFolders",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_show_archive_in_folders",
	static_cast<unsigned>(Flag::RefreshDialogList) };
inline constexpr auto kHideFolderUnreadCounters = Option<bool>{
	"authorgram.hideFolderUnreadCounters",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_folder_unread_counters",
	0 };
inline const auto kHiddenFolderIds = Option<QString>{
	"authorgram.hiddenFolderIds",
	Scope::Account,
	QString(),
	Category::Chats,
	"lng_authorgram_hidden_folders",
	0,
	&ValidHiddenFolderIds };
inline constexpr auto kManagedFolderFilter = Option<bool>{
	"authorgram.managedFolderFilter",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_managed_folder_filter",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kHideSponsoredMessages = Option<bool>{
	"authorgram.hideSponsoredMessages",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_sponsored_messages",
	0 };
inline constexpr auto kHideProxySponsor = Option<bool>{
	"authorgram.hideProxySponsor",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_proxy_sponsor",
	0 };
inline constexpr auto kHidePremiumPromotions = Option<bool>{
	"authorgram.hidePremiumPromotions",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_premium_promotions",
	0 };
inline constexpr auto kHideBirthdaySuggestions = Option<bool>{
	"authorgram.hideBirthdaySuggestions",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_hide_birthday_suggestions",
	0 };
inline constexpr auto kDisableScrollToNextChannel = Option<bool>{
	"authorgram.disableScrollToNextChannel",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_disable_scroll_to_next_channel",
	0 };
inline constexpr auto kDisableScrollToNextTopic = Option<bool>{
	"authorgram.disableScrollToNextTopic",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_disable_scroll_to_next_topic",
	0 };
inline constexpr auto kRememberReadingPosition = Option<bool>{
	"authorgram.rememberReadingPosition",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_remember_reading_position",
	0 };
inline constexpr auto kChatQuickActions = Option<bool>{
	"authorgram.chatQuickActions",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_chat_quick_actions",
	0 };
inline constexpr auto kManagementShortcuts = Option<bool>{
	"authorgram.managementShortcuts",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_management_shortcuts",
	0 };
inline constexpr auto kLocalPinning = Option<bool>{
	"authorgram.localPinning",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_local_pinning",
	0 };
inline constexpr auto kChatSettingsMenu = Option<bool>{
	"authorgram.chatSettingsMenu",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_chat_settings_menu",
	0 };
inline constexpr auto kStartupFolderId = Option<int>{
	"authorgram.startupFolderId",
	Scope::Account,
	0,
	Category::Chats,
	"lng_authorgram_startup_folder",
	static_cast<unsigned>(Flag::Hidden),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0));
	} };
inline constexpr auto kLastOpenedFolderId = Option<int>{
	"authorgram.lastOpenedFolderId",
	Scope::Account,
	0,
	Category::Chats,
	"lng_authorgram_startup_folder",
	static_cast<unsigned>(Flag::Hidden),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0));
	} };
inline const auto kManagedFolderIds = Option<QString>{
	"authorgram.managedFolderIds",
	Scope::Account,
	QString(),
	Category::Chats,
	"lng_authorgram_managed_only",
	static_cast<unsigned>(Flag::Hidden),
	&ValidManagedFolderIds };
inline const auto kRecentChats = Option<QString>{
	"authorgram.recentChats",
	Scope::Account,
	QString(),
	Category::Chats,
	"lng_authorgram_recent_chats",
	static_cast<unsigned>(Flag::Hidden),
	&ValidRecentChats };
inline const auto kReadingPositions = Option<QString>{
	"authorgram.readingPositions",
	Scope::Account,
	QString(),
	Category::Chats,
	"lng_authorgram_reading_positions",
	static_cast<unsigned>(Flag::Hidden),
	&ValidReadingPositions };
inline const auto kLocalPins = Option<QString>{
	"authorgram.localPins",
	Scope::Account,
	QString(),
	Category::Chats,
	"lng_authorgram_local_pins",
	static_cast<unsigned>(Flag::Hidden),
	&ValidLocalPins };
inline constexpr auto kChatListTools = Option<bool>{
	"authorgram.chatListTools",
	Scope::Device,
	false,
	Category::Chats,
	"lng_authorgram_chat_list_tools",
	0 };
inline constexpr auto kOnlyManagedChats = Option<bool>{
	"authorgram.onlyManagedChats",
	Scope::Account,
	false,
	Category::Chats,
	"lng_authorgram_admin_chats",
	static_cast<unsigned>(Flag::Hidden) };
inline constexpr auto kChatDateOrder = Option<int>{
	"authorgram.chatDateOrder",
	Scope::Device,
	0,
	Category::Chats,
	"lng_authorgram_sort_date",
	static_cast<unsigned>(Flag::Hidden),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline constexpr auto kFolderIconPack = Option<int>{
	"authorgram.folderIconPack",
	Scope::Device,
	0,
	Category::Chats,
	"lng_authorgram_folder_icon_pack",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kCompactList));
	Expects(registry.Add(kPreviewLines));
	Expects(registry.Add(kChatSort));
	Expects(registry.Add(kHideSavedAndArchivedPreviews));
	Expects(registry.Add(kHideStories));
	Expects(registry.Add(kSearchOwnChatsOnly));
	Expects(registry.Add(kStartupFolderMode));
	Expects(registry.Add(kHideAllChatsFolder));
	Expects(registry.Add(kShowArchiveInFolders));
	Expects(registry.Add(kHideFolderUnreadCounters));
	Expects(registry.Add(kHiddenFolderIds));
	Expects(registry.Add(kManagedFolderFilter));
	Expects(registry.Add(kHideSponsoredMessages));
	Expects(registry.Add(kHideProxySponsor));
	Expects(registry.Add(kHidePremiumPromotions));
	Expects(registry.Add(kHideBirthdaySuggestions));
	Expects(registry.Add(kDisableScrollToNextChannel));
	Expects(registry.Add(kDisableScrollToNextTopic));
	Expects(registry.Add(kRememberReadingPosition));
	Expects(registry.Add(kChatQuickActions));
	Expects(registry.Add(kManagementShortcuts));
	Expects(registry.Add(kLocalPinning));
	Expects(registry.Add(kChatSettingsMenu));
	Expects(registry.Add(kStartupFolderId));
	Expects(registry.Add(kLastOpenedFolderId));
	Expects(registry.Add(kManagedFolderIds));
	Expects(registry.Add(kRecentChats));
	Expects(registry.Add(kReadingPositions));
	Expects(registry.Add(kLocalPins));
	Expects(registry.Add(kChatListTools));
	Expects(registry.Add(kOnlyManagedChats));
	Expects(registry.Add(kChatDateOrder));
	Expects(registry.Add(kFolderIconPack));
}

} // namespace AuthorGram::Chats
