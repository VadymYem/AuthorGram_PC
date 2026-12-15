// Generated from proto/authorgram/settings/v1/chats.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/chats.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/chats.h"

namespace AuthorGram::Hooks::Chats {

bool CompactList() {
	return ForDevice().Get(AuthorGram::Chats::kCompactList);
}

rpl::producer<bool> CompactListValue() {
	return ForDevice().Value(AuthorGram::Chats::kCompactList);
}

int PreviewLines() {
	return ForDevice().Get(AuthorGram::Chats::kPreviewLines);
}

rpl::producer<int> PreviewLinesValue() {
	return ForDevice().Value(AuthorGram::Chats::kPreviewLines);
}

int ChatSort() {
	return ForDevice().Get(AuthorGram::Chats::kChatSort);
}

rpl::producer<int> ChatSortValue() {
	return ForDevice().Value(AuthorGram::Chats::kChatSort);
}

bool HideSavedAndArchivedPreviews() {
	return ForDevice().Get(AuthorGram::Chats::kHideSavedAndArchivedPreviews);
}

rpl::producer<bool> HideSavedAndArchivedPreviewsValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideSavedAndArchivedPreviews);
}

bool HideStories() {
	return ForDevice().Get(AuthorGram::Chats::kHideStories);
}

rpl::producer<bool> HideStoriesValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideStories);
}

bool SearchOwnChatsOnly() {
	return ForDevice().Get(AuthorGram::Chats::kSearchOwnChatsOnly);
}

rpl::producer<bool> SearchOwnChatsOnlyValue() {
	return ForDevice().Value(AuthorGram::Chats::kSearchOwnChatsOnly);
}

int StartupFolderMode(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kStartupFolderMode);
}

rpl::producer<int> StartupFolderModeValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kStartupFolderMode);
}

bool HideAllChatsFolder() {
	return ForDevice().Get(AuthorGram::Chats::kHideAllChatsFolder);
}

rpl::producer<bool> HideAllChatsFolderValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideAllChatsFolder);
}

bool ShowArchiveInFolders() {
	return ForDevice().Get(AuthorGram::Chats::kShowArchiveInFolders);
}

rpl::producer<bool> ShowArchiveInFoldersValue() {
	return ForDevice().Value(AuthorGram::Chats::kShowArchiveInFolders);
}

bool HideFolderUnreadCounters() {
	return ForDevice().Get(AuthorGram::Chats::kHideFolderUnreadCounters);
}

rpl::producer<bool> HideFolderUnreadCountersValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideFolderUnreadCounters);
}

QString HiddenFolderIds(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kHiddenFolderIds);
}

rpl::producer<QString> HiddenFolderIdsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kHiddenFolderIds);
}

bool ManagedFolderFilter() {
	return ForDevice().Get(AuthorGram::Chats::kManagedFolderFilter);
}

rpl::producer<bool> ManagedFolderFilterValue() {
	return ForDevice().Value(AuthorGram::Chats::kManagedFolderFilter);
}

bool HideSponsoredMessages() {
	return ForDevice().Get(AuthorGram::Chats::kHideSponsoredMessages);
}

rpl::producer<bool> HideSponsoredMessagesValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideSponsoredMessages);
}

bool HideProxySponsor() {
	return ForDevice().Get(AuthorGram::Chats::kHideProxySponsor);
}

rpl::producer<bool> HideProxySponsorValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideProxySponsor);
}

bool HidePremiumPromotions() {
	return ForDevice().Get(AuthorGram::Chats::kHidePremiumPromotions);
}

rpl::producer<bool> HidePremiumPromotionsValue() {
	return ForDevice().Value(AuthorGram::Chats::kHidePremiumPromotions);
}

bool HideBirthdaySuggestions() {
	return ForDevice().Get(AuthorGram::Chats::kHideBirthdaySuggestions);
}

rpl::producer<bool> HideBirthdaySuggestionsValue() {
	return ForDevice().Value(AuthorGram::Chats::kHideBirthdaySuggestions);
}

bool DisableScrollToNextChannel() {
	return ForDevice().Get(AuthorGram::Chats::kDisableScrollToNextChannel);
}

rpl::producer<bool> DisableScrollToNextChannelValue() {
	return ForDevice().Value(AuthorGram::Chats::kDisableScrollToNextChannel);
}

bool DisableScrollToNextTopic() {
	return ForDevice().Get(AuthorGram::Chats::kDisableScrollToNextTopic);
}

rpl::producer<bool> DisableScrollToNextTopicValue() {
	return ForDevice().Value(AuthorGram::Chats::kDisableScrollToNextTopic);
}

bool RememberReadingPosition() {
	return ForDevice().Get(AuthorGram::Chats::kRememberReadingPosition);
}

rpl::producer<bool> RememberReadingPositionValue() {
	return ForDevice().Value(AuthorGram::Chats::kRememberReadingPosition);
}

bool ChatQuickActions() {
	return ForDevice().Get(AuthorGram::Chats::kChatQuickActions);
}

rpl::producer<bool> ChatQuickActionsValue() {
	return ForDevice().Value(AuthorGram::Chats::kChatQuickActions);
}

bool ManagementShortcuts() {
	return ForDevice().Get(AuthorGram::Chats::kManagementShortcuts);
}

rpl::producer<bool> ManagementShortcutsValue() {
	return ForDevice().Value(AuthorGram::Chats::kManagementShortcuts);
}

bool LocalPinning() {
	return ForDevice().Get(AuthorGram::Chats::kLocalPinning);
}

rpl::producer<bool> LocalPinningValue() {
	return ForDevice().Value(AuthorGram::Chats::kLocalPinning);
}

bool ChatSettingsMenu() {
	return ForDevice().Get(AuthorGram::Chats::kChatSettingsMenu);
}

rpl::producer<bool> ChatSettingsMenuValue() {
	return ForDevice().Value(AuthorGram::Chats::kChatSettingsMenu);
}

int StartupFolderId(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kStartupFolderId);
}

rpl::producer<int> StartupFolderIdValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kStartupFolderId);
}

int LastOpenedFolderId(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kLastOpenedFolderId);
}

rpl::producer<int> LastOpenedFolderIdValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kLastOpenedFolderId);
}

QString ManagedFolderIds(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kManagedFolderIds);
}

rpl::producer<QString> ManagedFolderIdsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kManagedFolderIds);
}

QString RecentChats(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kRecentChats);
}

rpl::producer<QString> RecentChatsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kRecentChats);
}

QString ReadingPositions(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kReadingPositions);
}

rpl::producer<QString> ReadingPositionsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kReadingPositions);
}

QString LocalPins(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kLocalPins);
}

rpl::producer<QString> LocalPinsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kLocalPins);
}

bool ChatListTools() {
	return ForDevice().Get(AuthorGram::Chats::kChatListTools);
}

rpl::producer<bool> ChatListToolsValue() {
	return ForDevice().Value(AuthorGram::Chats::kChatListTools);
}

bool OnlyManagedChats(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Chats::kOnlyManagedChats);
}

rpl::producer<bool> OnlyManagedChatsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Chats::kOnlyManagedChats);
}

int ChatDateOrder() {
	return ForDevice().Get(AuthorGram::Chats::kChatDateOrder);
}

rpl::producer<int> ChatDateOrderValue() {
	return ForDevice().Value(AuthorGram::Chats::kChatDateOrder);
}

int FolderIconPack() {
	return ForDevice().Get(AuthorGram::Chats::kFolderIconPack);
}

rpl::producer<int> FolderIconPackValue() {
	return ForDevice().Value(AuthorGram::Chats::kFolderIconPack);
}

} // namespace AuthorGram::Hooks::Chats
