// Generated from proto/authorgram/settings/v1/interface.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/interface.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/interface.h"

namespace AuthorGram::Hooks::Interface {

int BubbleRoundness() {
	return ForDevice().Get(AuthorGram::Interface::kBubbleRoundness);
}

rpl::producer<int> BubbleRoundnessValue() {
	return ForDevice().Value(AuthorGram::Interface::kBubbleRoundness);
}

int AvatarRoundness() {
	return ForDevice().Get(AuthorGram::Interface::kAvatarRoundness);
}

rpl::producer<int> AvatarRoundnessValue() {
	return ForDevice().Value(AuthorGram::Interface::kAvatarRoundness);
}

bool UniformAvatarShapes() {
	return ForDevice().Get(AuthorGram::Interface::kUniformAvatarShapes);
}

rpl::producer<bool> UniformAvatarShapesValue() {
	return ForDevice().Value(AuthorGram::Interface::kUniformAvatarShapes);
}

int TextMessageWidth() {
	return ForDevice().Get(AuthorGram::Interface::kTextMessageWidth);
}

rpl::producer<int> TextMessageWidthValue() {
	return ForDevice().Value(AuthorGram::Interface::kTextMessageWidth);
}

bool WideChannelPosts() {
	return ForDevice().Get(AuthorGram::Interface::kWideChannelPosts);
}

rpl::producer<bool> WideChannelPostsValue() {
	return ForDevice().Value(AuthorGram::Interface::kWideChannelPosts);
}

bool HideBubbleTail() {
	return ForDevice().Get(AuthorGram::Interface::kHideBubbleTail);
}

rpl::producer<bool> HideBubbleTailValue() {
	return ForDevice().Value(AuthorGram::Interface::kHideBubbleTail);
}

bool ThemeReplyColors() {
	return ForDevice().Get(AuthorGram::Interface::kThemeReplyColors);
}

rpl::producer<bool> ThemeReplyColorsValue() {
	return ForDevice().Value(AuthorGram::Interface::kThemeReplyColors);
}

bool HideReplyThumbnail() {
	return ForDevice().Get(AuthorGram::Interface::kHideReplyThumbnail);
}

rpl::producer<bool> HideReplyThumbnailValue() {
	return ForDevice().Value(AuthorGram::Interface::kHideReplyThumbnail);
}

bool IgnoreChatTheme() {
	return ForDevice().Get(AuthorGram::Interface::kIgnoreChatTheme);
}

rpl::producer<bool> IgnoreChatThemeValue() {
	return ForDevice().Value(AuthorGram::Interface::kIgnoreChatTheme);
}

QString MonospaceFont() {
	return ForDevice().Get(AuthorGram::Interface::kMonospaceFont);
}

rpl::producer<QString> MonospaceFontValue() {
	return ForDevice().Value(AuthorGram::Interface::kMonospaceFont);
}

bool MonospaceLigatures() {
	return ForDevice().Get(AuthorGram::Interface::kMonospaceLigatures);
}

rpl::producer<bool> MonospaceLigaturesValue() {
	return ForDevice().Value(AuthorGram::Interface::kMonospaceLigatures);
}

QByteArray MainMenuConfig() {
	return ForDevice().Get(AuthorGram::Interface::kMainMenuConfig);
}

rpl::producer<QByteArray> MainMenuConfigValue() {
	return ForDevice().Value(AuthorGram::Interface::kMainMenuConfig);
}

bool MenuShortcuts() {
	return ForDevice().Get(AuthorGram::Interface::kMenuShortcuts);
}

rpl::producer<bool> MenuShortcutsValue() {
	return ForDevice().Value(AuthorGram::Interface::kMenuShortcuts);
}

int NotificationDelay() {
	return ForDevice().Get(AuthorGram::Interface::kNotificationDelay);
}

rpl::producer<int> NotificationDelayValue() {
	return ForDevice().Value(AuthorGram::Interface::kNotificationDelay);
}

int OtherDeviceNotificationDelay() {
	return ForDevice().Get(AuthorGram::Interface::kOtherDeviceNotificationDelay);
}

rpl::producer<int> OtherDeviceNotificationDelayValue() {
	return ForDevice().Value(AuthorGram::Interface::kOtherDeviceNotificationDelay);
}

bool CenterTopNotifications() {
	return ForDevice().Get(AuthorGram::Interface::kCenterTopNotifications);
}

rpl::producer<bool> CenterTopNotificationsValue() {
	return ForDevice().Value(AuthorGram::Interface::kCenterTopNotifications);
}

QByteArray QuietHours() {
	return ForDevice().Get(AuthorGram::Interface::kQuietHours);
}

rpl::producer<QByteArray> QuietHoursValue() {
	return ForDevice().Value(AuthorGram::Interface::kQuietHours);
}

bool HideAppIconBadge() {
	return ForDevice().Get(AuthorGram::Interface::kHideAppIconBadge);
}

rpl::producer<bool> HideAppIconBadgeValue() {
	return ForDevice().Value(AuthorGram::Interface::kHideAppIconBadge);
}

QByteArray GlobalShortcut() {
	return ForDevice().Get(AuthorGram::Interface::kGlobalShortcut);
}

rpl::producer<QByteArray> GlobalShortcutValue() {
	return ForDevice().Value(AuthorGram::Interface::kGlobalShortcut);
}

bool HalfwidthUiPunctuation() {
	return ForDevice().Get(AuthorGram::Interface::kHalfwidthUiPunctuation);
}

rpl::producer<bool> HalfwidthUiPunctuationValue() {
	return ForDevice().Value(AuthorGram::Interface::kHalfwidthUiPunctuation);
}

bool MoreAccounts() {
	return ForDevice().Get(AuthorGram::Interface::kMoreAccounts);
}

rpl::producer<bool> MoreAccountsValue() {
	return ForDevice().Value(AuthorGram::Interface::kMoreAccounts);
}

bool CheckUpdates() {
	return ForDevice().Get(AuthorGram::Interface::kCheckUpdates);
}

rpl::producer<bool> CheckUpdatesValue() {
	return ForDevice().Value(AuthorGram::Interface::kCheckUpdates);
}

bool OnlineStatusInChats() {
	return ForDevice().Get(AuthorGram::Interface::kOnlineStatusInChats);
}

rpl::producer<bool> OnlineStatusInChatsValue() {
	return ForDevice().Value(AuthorGram::Interface::kOnlineStatusInChats);
}

bool OnlineStatusInHeader() {
	return ForDevice().Get(AuthorGram::Interface::kOnlineStatusInHeader);
}

rpl::producer<bool> OnlineStatusInHeaderValue() {
	return ForDevice().Value(AuthorGram::Interface::kOnlineStatusInHeader);
}

bool OnlineStatusOnSenders() {
	return ForDevice().Get(AuthorGram::Interface::kOnlineStatusOnSenders);
}

rpl::producer<bool> OnlineStatusOnSendersValue() {
	return ForDevice().Value(AuthorGram::Interface::kOnlineStatusOnSenders);
}

bool OnlineStatusSelf() {
	return ForDevice().Get(AuthorGram::Interface::kOnlineStatusSelf);
}

rpl::producer<bool> OnlineStatusSelfValue() {
	return ForDevice().Value(AuthorGram::Interface::kOnlineStatusSelf);
}

bool OnlineStatusDetailed() {
	return ForDevice().Get(AuthorGram::Interface::kOnlineStatusDetailed);
}

rpl::producer<bool> OnlineStatusDetailedValue() {
	return ForDevice().Value(AuthorGram::Interface::kOnlineStatusDetailed);
}

bool PresetsOffered() {
	return ForDevice().Get(AuthorGram::Interface::kPresetsOffered);
}

rpl::producer<bool> PresetsOfferedValue() {
	return ForDevice().Value(AuthorGram::Interface::kPresetsOffered);
}

} // namespace AuthorGram::Hooks::Interface
