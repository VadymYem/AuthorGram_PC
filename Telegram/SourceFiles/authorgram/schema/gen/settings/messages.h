// Generated from proto/authorgram/settings/v1/messages.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Messages {

inline constexpr auto kSecondsInMessages = Option<bool>{
	"authorgram.secondsInMessages",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_seconds_in_messages",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kShowForwardedMessageDate = Option<bool>{
	"authorgram.showForwardedMessageDate",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_show_forwarded_message_date",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kShowServiceTime = Option<bool>{
	"authorgram.showServiceTime",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_show_service_time",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kShowMessageId = Option<bool>{
	"authorgram.showMessageId",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_show_message_id",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kPersianCalendar = Option<bool>{
	"authorgram.persianCalendar",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_persian_calendar",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kExactMessageCounters = Option<bool>{
	"authorgram.exactMessageCounters",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_exact_message_counters",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideMessageViews = Option<bool>{
	"authorgram.hideMessageViews",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_message_views",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideChannelSignature = Option<bool>{
	"authorgram.hideChannelSignature",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_channel_signature",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideEditedBadge = Option<bool>{
	"authorgram.hideEditedBadge",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_edited_badge",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline const auto kEditedMark = Option<QString>{
	"authorgram.editedMark",
	Scope::Device,
	QString(),
	Category::Messages,
	"lng_authorgram_edited_mark",
	static_cast<unsigned>(Flag::RefreshMessageView),
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 64));
	} };
inline const auto kDeletedMark = Option<QString>{
	"authorgram.deletedMark",
	Scope::Device,
	QString(),
	Category::Messages,
	"lng_authorgram_deleted_mark_title",
	static_cast<unsigned>(Flag::RefreshMessageView),
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 64));
	} };
inline constexpr auto kFadeDeletedMessages = Option<bool>{
	"authorgram.fadeDeletedMessages",
	Scope::Device,
	true,
	Category::Messages,
	"lng_authorgram_fade_deleted_messages",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHighlightHistoryMarks = Option<bool>{
	"authorgram.highlightHistoryMarks",
	Scope::Device,
	true,
	Category::Messages,
	"lng_authorgram_highlight_history_marks",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kShowChannelBadge = Option<bool>{
	"authorgram.showChannelBadge",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_show_channel_badge",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideReactions = Option<bool>{
	"authorgram.hideReactions",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_reactions",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHidePrivateReactions = Option<bool>{
	"authorgram.hidePrivateReactions",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_private_reactions",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideGroupReactions = Option<bool>{
	"authorgram.hideGroupReactions",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_group_reactions",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideChannelReactions = Option<bool>{
	"authorgram.hideChannelReactions",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_channel_reactions",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideReactionMenu = Option<bool>{
	"authorgram.hideReactionMenu",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_reaction_menu",
	0 };
inline constexpr auto kHideReactionMenuWhenSelecting = Option<bool>{
	"authorgram.hideReactionMenuWhenSelecting",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_reaction_menu_when_selecting",
	0 };
inline constexpr auto kDisablePremiumStickerEffects = Option<bool>{
	"authorgram.disablePremiumStickerEffects",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_disable_premium_sticker_effects",
	0 };
inline constexpr auto kDisableEmojiInteractions = Option<bool>{
	"authorgram.disableEmojiInteractions",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_disable_emoji_interactions",
	0 };
inline constexpr auto kDisableMessageEffects = Option<bool>{
	"authorgram.disableMessageEffects",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_disable_message_effects",
	0 };
inline constexpr auto kRevealSpoilers = Option<bool>{
	"authorgram.revealSpoilers",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_reveal_spoilers",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideQuickShare = Option<bool>{
	"authorgram.hideQuickShare",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_quick_share",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideRecommendedChannels = Option<bool>{
	"authorgram.hideRecommendedChannels",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_recommended_channels",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHidePremiumBadges = Option<bool>{
	"authorgram.hidePremiumBadges",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_premium_badges",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kHideSavedTags = Option<bool>{
	"authorgram.hideSavedTags",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_saved_tags",
	0 };
inline constexpr auto kHidePrivateChatActivities = Option<bool>{
	"authorgram.hidePrivateChatActivities",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_hide_private_chat_activities",
	0 };
inline constexpr auto kReadingSpacing = Option<bool>{
	"authorgram.readingSpacing",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_reading_spacing",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kReadingChinese = Option<int>{
	"authorgram.readingChinese",
	Scope::Device,
	0,
	Category::Messages,
	"lng_authorgram_reading_chinese",
	static_cast<unsigned>(Flag::RefreshMessageView),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline constexpr auto kRaiseSelectionLimit = Option<bool>{
	"authorgram.raiseSelectionLimit",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_raise_selection_limit",
	static_cast<unsigned>(Flag::RequiresRestart) };
inline constexpr auto kDoubleClickEditsOwn = Option<bool>{
	"authorgram.doubleClickEditsOwn",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_double_click_edits_own",
	0 };
inline constexpr auto kRevokePrivateChatDeletion = Option<bool>{
	"authorgram.revokePrivateChatDeletion",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_revoke_private_chat_deletion",
	0 };
inline constexpr auto kModerateReportSpam = Option<bool>{
	"authorgram.moderateReportSpam",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_moderate_report_spam",
	0 };
inline constexpr auto kModerateDeleteAll = Option<bool>{
	"authorgram.moderateDeleteAll",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_moderate_delete_all",
	0 };
inline constexpr auto kModerateBan = Option<bool>{
	"authorgram.moderateBan",
	Scope::Device,
	false,
	Category::Messages,
	"lng_authorgram_moderate_ban",
	0 };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kSecondsInMessages));
	Expects(registry.Add(kShowForwardedMessageDate));
	Expects(registry.Add(kShowServiceTime));
	Expects(registry.Add(kShowMessageId));
	Expects(registry.Add(kPersianCalendar));
	Expects(registry.Add(kExactMessageCounters));
	Expects(registry.Add(kHideMessageViews));
	Expects(registry.Add(kHideChannelSignature));
	Expects(registry.Add(kHideEditedBadge));
	Expects(registry.Add(kEditedMark));
	Expects(registry.Add(kDeletedMark));
	Expects(registry.Add(kFadeDeletedMessages));
	Expects(registry.Add(kHighlightHistoryMarks));
	Expects(registry.Add(kShowChannelBadge));
	Expects(registry.Add(kHideReactions));
	Expects(registry.Add(kHidePrivateReactions));
	Expects(registry.Add(kHideGroupReactions));
	Expects(registry.Add(kHideChannelReactions));
	Expects(registry.Add(kHideReactionMenu));
	Expects(registry.Add(kHideReactionMenuWhenSelecting));
	Expects(registry.Add(kDisablePremiumStickerEffects));
	Expects(registry.Add(kDisableEmojiInteractions));
	Expects(registry.Add(kDisableMessageEffects));
	Expects(registry.Add(kRevealSpoilers));
	Expects(registry.Add(kHideQuickShare));
	Expects(registry.Add(kHideRecommendedChannels));
	Expects(registry.Add(kHidePremiumBadges));
	Expects(registry.Add(kHideSavedTags));
	Expects(registry.Add(kHidePrivateChatActivities));
	Expects(registry.Add(kReadingSpacing));
	Expects(registry.Add(kReadingChinese));
	Expects(registry.Add(kRaiseSelectionLimit));
	Expects(registry.Add(kDoubleClickEditsOwn));
	Expects(registry.Add(kRevokePrivateChatDeletion));
	Expects(registry.Add(kModerateReportSpam));
	Expects(registry.Add(kModerateDeleteAll));
	Expects(registry.Add(kModerateBan));
}

} // namespace AuthorGram::Messages
