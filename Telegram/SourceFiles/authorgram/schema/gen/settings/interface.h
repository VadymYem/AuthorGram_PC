// Generated from proto/authorgram/settings/v1/interface.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Interface {

[[nodiscard]] bool ValidMainMenuBytes(const QByteArray &value);
[[nodiscard]] bool ValidQuietHoursBytes(const QByteArray &value);

inline constexpr auto kBubbleRoundness = Option<int>{
	"authorgram.bubbleRoundness",
	Scope::Device,
	0,
	Category::Interface,
	"lng_authorgram_bubble_roundness",
	static_cast<unsigned>(Flag::RequiresRestart),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 10) && (value <= 100));
	} };
inline constexpr auto kAvatarRoundness = Option<int>{
	"authorgram.avatarRoundness",
	Scope::Device,
	0,
	Category::Interface,
	"lng_authorgram_avatar_roundness",
	static_cast<unsigned>(Flag::RequiresRestart),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 10) && (value <= 100));
	} };
inline constexpr auto kUniformAvatarShapes = Option<bool>{
	"authorgram.uniformAvatarShapes",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_uniform_avatar_shapes",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kTextMessageWidth = Option<int>{
	"authorgram.textMessageWidth",
	Scope::Device,
	0,
	Category::Interface,
	"lng_authorgram_text_message_width",
	static_cast<unsigned>(Flag::RefreshMessageView),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 50) && (value <= 400));
	} };
inline constexpr auto kWideChannelPosts = Option<bool>{
	"authorgram.wideChannelPosts",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_wide_channel_posts",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideBubbleTail = Option<bool>{
	"authorgram.hideBubbleTail",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_hide_bubble_tail",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kThemeReplyColors = Option<bool>{
	"authorgram.themeReplyColors",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_theme_reply_colors",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideReplyThumbnail = Option<bool>{
	"authorgram.hideReplyThumbnail",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_hide_reply_thumbnail",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kIgnoreChatTheme = Option<bool>{
	"authorgram.ignoreChatTheme",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_ignore_chat_theme",
	0 };
inline const auto kMonospaceFont = Option<QString>{
	"authorgram.monospaceFont",
	Scope::Device,
	QString(),
	Category::Interface,
	"lng_authorgram_monospace_font",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kMonospaceLigatures = Option<bool>{
	"authorgram.monospaceLigatures",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_monospace_ligatures",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline const auto kMainMenuConfig = Option<QByteArray>{
	"authorgram.mainMenu",
	Scope::Device,
	QByteArray(),
	Category::Interface,
	"lng_authorgram_main_menu",
	0,
	&ValidMainMenuBytes };
inline constexpr auto kMenuShortcuts = Option<bool>{
	"authorgram.menuShortcuts",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_menu_shortcuts",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kNotificationDelay = Option<int>{
	"authorgram.notificationDelay",
	Scope::Device,
	0,
	Category::Interface,
	"lng_authorgram_notification_delay",
	0,
	[](const int &value) {
		return (value == 0)
			|| (((value == 0 || value == 500 || value == 1000 || value == 2000 || value == 5000 || value == 10000 || value == 30000 || value == 60000)));
	} };
inline constexpr auto kOtherDeviceNotificationDelay = Option<int>{
	"authorgram.otherDeviceNotificationDelay",
	Scope::Device,
	0,
	Category::Interface,
	"lng_authorgram_other_device_notification_delay",
	0,
	[](const int &value) {
		return (value == 0)
			|| (((value == 0 || value == 500 || value == 1000 || value == 2000 || value == 5000 || value == 10000 || value == 30000 || value == 60000)));
	} };
inline constexpr auto kCenterTopNotifications = Option<bool>{
	"authorgram.centerTopNotifications",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_center_top_notifications",
	0 };
inline const auto kQuietHours = Option<QByteArray>{
	"authorgram.quietHours",
	Scope::Device,
	QByteArray(),
	Category::Interface,
	"lng_authorgram_quiet_hours",
	0,
	&ValidQuietHoursBytes };
inline constexpr auto kHideAppIconBadge = Option<bool>{
	"authorgram.hideAppIconBadge",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_hide_app_icon_badge",
	0 };
inline const auto kGlobalShortcut = Option<QByteArray>{
	"authorgram.globalShortcut",
	Scope::Device,
	QByteArray(),
	Category::Interface,
	"lng_authorgram_global_shortcut",
	0 };
inline constexpr auto kHalfwidthUiPunctuation = Option<bool>{
	"authorgram.halfwidthUiPunctuation",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_halfwidth_ui_punctuation",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kMoreAccounts = Option<bool>{
	"authorgram.moreAccounts",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_more_accounts",
	0 };
inline constexpr auto kCheckUpdates = Option<bool>{
	"authorgram.checkUpdates",
	Scope::Device,
	true,
	Category::Interface,
	"lng_authorgram_check_updates",
	0 };
inline constexpr auto kOnlineStatusInChats = Option<bool>{
	"authorgram.onlineStatusInChats",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_online_status_in_chats",
	static_cast<unsigned>(Flag::RefreshDialogList) };
inline constexpr auto kOnlineStatusInHeader = Option<bool>{
	"authorgram.onlineStatusInHeader",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_online_status_in_header",
	0 };
inline constexpr auto kOnlineStatusOnSenders = Option<bool>{
	"authorgram.onlineStatusOnSenders",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_online_status_on_senders",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kOnlineStatusSelf = Option<bool>{
	"authorgram.onlineStatusSelf",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_online_status_self",
	0 };
inline constexpr auto kOnlineStatusDetailed = Option<bool>{
	"authorgram.onlineStatusDetailed",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_online_status_detailed",
	static_cast<unsigned>(Flag::RefreshDialogList) | static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kPresetsOffered = Option<bool>{
	"authorgram.presetsOffered",
	Scope::Device,
	false,
	Category::Interface,
	"lng_authorgram_presets_offered",
	static_cast<unsigned>(Flag::Hidden) };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kBubbleRoundness));
	Expects(registry.Add(kAvatarRoundness));
	Expects(registry.Add(kUniformAvatarShapes));
	Expects(registry.Add(kTextMessageWidth));
	Expects(registry.Add(kWideChannelPosts));
	Expects(registry.Add(kHideBubbleTail));
	Expects(registry.Add(kThemeReplyColors));
	Expects(registry.Add(kHideReplyThumbnail));
	Expects(registry.Add(kIgnoreChatTheme));
	Expects(registry.Add(kMonospaceFont));
	Expects(registry.Add(kMonospaceLigatures));
	Expects(registry.Add(kMainMenuConfig));
	Expects(registry.Add(kMenuShortcuts));
	Expects(registry.Add(kNotificationDelay));
	Expects(registry.Add(kOtherDeviceNotificationDelay));
	Expects(registry.Add(kCenterTopNotifications));
	Expects(registry.Add(kQuietHours));
	Expects(registry.Add(kHideAppIconBadge));
	Expects(registry.Add(kGlobalShortcut));
	Expects(registry.Add(kHalfwidthUiPunctuation));
	Expects(registry.Add(kMoreAccounts));
	Expects(registry.Add(kCheckUpdates));
	Expects(registry.Add(kOnlineStatusInChats));
	Expects(registry.Add(kOnlineStatusInHeader));
	Expects(registry.Add(kOnlineStatusOnSenders));
	Expects(registry.Add(kOnlineStatusSelf));
	Expects(registry.Add(kOnlineStatusDetailed));
	Expects(registry.Add(kPresetsOffered));
}

} // namespace AuthorGram::Interface
