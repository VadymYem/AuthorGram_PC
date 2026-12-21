// Generated from proto/authorgram/settings/v1/messages.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/messages.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/messages.h"

namespace AuthorGram::Hooks::Messages {

bool SecondsInMessages() {
	return ForDevice().Get(AuthorGram::Messages::kSecondsInMessages);
}

rpl::producer<bool> SecondsInMessagesValue() {
	return ForDevice().Value(AuthorGram::Messages::kSecondsInMessages);
}

bool ShowForwardedMessageDate() {
	return ForDevice().Get(AuthorGram::Messages::kShowForwardedMessageDate);
}

rpl::producer<bool> ShowForwardedMessageDateValue() {
	return ForDevice().Value(AuthorGram::Messages::kShowForwardedMessageDate);
}

bool ShowServiceTime() {
	return ForDevice().Get(AuthorGram::Messages::kShowServiceTime);
}

rpl::producer<bool> ShowServiceTimeValue() {
	return ForDevice().Value(AuthorGram::Messages::kShowServiceTime);
}

bool ShowMessageId() {
	return ForDevice().Get(AuthorGram::Messages::kShowMessageId);
}

rpl::producer<bool> ShowMessageIdValue() {
	return ForDevice().Value(AuthorGram::Messages::kShowMessageId);
}

bool PersianCalendar() {
	return ForDevice().Get(AuthorGram::Messages::kPersianCalendar);
}

rpl::producer<bool> PersianCalendarValue() {
	return ForDevice().Value(AuthorGram::Messages::kPersianCalendar);
}

bool ExactMessageCounters() {
	return ForDevice().Get(AuthorGram::Messages::kExactMessageCounters);
}

rpl::producer<bool> ExactMessageCountersValue() {
	return ForDevice().Value(AuthorGram::Messages::kExactMessageCounters);
}

bool HideMessageViews() {
	return ForDevice().Get(AuthorGram::Messages::kHideMessageViews);
}

rpl::producer<bool> HideMessageViewsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideMessageViews);
}

bool HideChannelSignature() {
	return ForDevice().Get(AuthorGram::Messages::kHideChannelSignature);
}

rpl::producer<bool> HideChannelSignatureValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideChannelSignature);
}

bool HideEditedBadge() {
	return ForDevice().Get(AuthorGram::Messages::kHideEditedBadge);
}

rpl::producer<bool> HideEditedBadgeValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideEditedBadge);
}

QString EditedMark() {
	return ForDevice().Get(AuthorGram::Messages::kEditedMark);
}

rpl::producer<QString> EditedMarkValue() {
	return ForDevice().Value(AuthorGram::Messages::kEditedMark);
}

QString DeletedMark() {
	return ForDevice().Get(AuthorGram::Messages::kDeletedMark);
}

rpl::producer<QString> DeletedMarkValue() {
	return ForDevice().Value(AuthorGram::Messages::kDeletedMark);
}

bool FadeDeletedMessages() {
	return ForDevice().Get(AuthorGram::Messages::kFadeDeletedMessages);
}

rpl::producer<bool> FadeDeletedMessagesValue() {
	return ForDevice().Value(AuthorGram::Messages::kFadeDeletedMessages);
}

bool HighlightHistoryMarks() {
	return ForDevice().Get(AuthorGram::Messages::kHighlightHistoryMarks);
}

rpl::producer<bool> HighlightHistoryMarksValue() {
	return ForDevice().Value(AuthorGram::Messages::kHighlightHistoryMarks);
}

bool ShowChannelBadge() {
	return ForDevice().Get(AuthorGram::Messages::kShowChannelBadge);
}

rpl::producer<bool> ShowChannelBadgeValue() {
	return ForDevice().Value(AuthorGram::Messages::kShowChannelBadge);
}

bool HideReactions() {
	return ForDevice().Get(AuthorGram::Messages::kHideReactions);
}

rpl::producer<bool> HideReactionsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideReactions);
}

bool HidePrivateReactions() {
	return ForDevice().Get(AuthorGram::Messages::kHidePrivateReactions);
}

rpl::producer<bool> HidePrivateReactionsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHidePrivateReactions);
}

bool HideGroupReactions() {
	return ForDevice().Get(AuthorGram::Messages::kHideGroupReactions);
}

rpl::producer<bool> HideGroupReactionsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideGroupReactions);
}

bool HideChannelReactions() {
	return ForDevice().Get(AuthorGram::Messages::kHideChannelReactions);
}

rpl::producer<bool> HideChannelReactionsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideChannelReactions);
}

bool HideReactionMenu() {
	return ForDevice().Get(AuthorGram::Messages::kHideReactionMenu);
}

rpl::producer<bool> HideReactionMenuValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideReactionMenu);
}

bool HideReactionMenuWhenSelecting() {
	return ForDevice().Get(AuthorGram::Messages::kHideReactionMenuWhenSelecting);
}

rpl::producer<bool> HideReactionMenuWhenSelectingValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideReactionMenuWhenSelecting);
}

bool DisablePremiumStickerEffects() {
	return ForDevice().Get(AuthorGram::Messages::kDisablePremiumStickerEffects);
}

rpl::producer<bool> DisablePremiumStickerEffectsValue() {
	return ForDevice().Value(AuthorGram::Messages::kDisablePremiumStickerEffects);
}

bool DisableEmojiInteractions() {
	return ForDevice().Get(AuthorGram::Messages::kDisableEmojiInteractions);
}

rpl::producer<bool> DisableEmojiInteractionsValue() {
	return ForDevice().Value(AuthorGram::Messages::kDisableEmojiInteractions);
}

bool DisableMessageEffects() {
	return ForDevice().Get(AuthorGram::Messages::kDisableMessageEffects);
}

rpl::producer<bool> DisableMessageEffectsValue() {
	return ForDevice().Value(AuthorGram::Messages::kDisableMessageEffects);
}

bool RevealSpoilers() {
	return ForDevice().Get(AuthorGram::Messages::kRevealSpoilers);
}

rpl::producer<bool> RevealSpoilersValue() {
	return ForDevice().Value(AuthorGram::Messages::kRevealSpoilers);
}

bool HideQuickShare() {
	return ForDevice().Get(AuthorGram::Messages::kHideQuickShare);
}

rpl::producer<bool> HideQuickShareValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideQuickShare);
}

bool HideRecommendedChannels() {
	return ForDevice().Get(AuthorGram::Messages::kHideRecommendedChannels);
}

rpl::producer<bool> HideRecommendedChannelsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideRecommendedChannels);
}

bool HidePremiumBadges() {
	return ForDevice().Get(AuthorGram::Messages::kHidePremiumBadges);
}

rpl::producer<bool> HidePremiumBadgesValue() {
	return ForDevice().Value(AuthorGram::Messages::kHidePremiumBadges);
}

bool HideSavedTags() {
	return ForDevice().Get(AuthorGram::Messages::kHideSavedTags);
}

rpl::producer<bool> HideSavedTagsValue() {
	return ForDevice().Value(AuthorGram::Messages::kHideSavedTags);
}

bool HidePrivateChatActivities() {
	return ForDevice().Get(AuthorGram::Messages::kHidePrivateChatActivities);
}

rpl::producer<bool> HidePrivateChatActivitiesValue() {
	return ForDevice().Value(AuthorGram::Messages::kHidePrivateChatActivities);
}

bool ReadingSpacing() {
	return ForDevice().Get(AuthorGram::Messages::kReadingSpacing);
}

rpl::producer<bool> ReadingSpacingValue() {
	return ForDevice().Value(AuthorGram::Messages::kReadingSpacing);
}

int ReadingChinese() {
	return ForDevice().Get(AuthorGram::Messages::kReadingChinese);
}

rpl::producer<int> ReadingChineseValue() {
	return ForDevice().Value(AuthorGram::Messages::kReadingChinese);
}

bool RaiseSelectionLimit() {
	return ForDevice().Get(AuthorGram::Messages::kRaiseSelectionLimit);
}

rpl::producer<bool> RaiseSelectionLimitValue() {
	return ForDevice().Value(AuthorGram::Messages::kRaiseSelectionLimit);
}

bool DoubleClickEditsOwn() {
	return ForDevice().Get(AuthorGram::Messages::kDoubleClickEditsOwn);
}

rpl::producer<bool> DoubleClickEditsOwnValue() {
	return ForDevice().Value(AuthorGram::Messages::kDoubleClickEditsOwn);
}

bool RevokePrivateChatDeletion() {
	return ForDevice().Get(AuthorGram::Messages::kRevokePrivateChatDeletion);
}

rpl::producer<bool> RevokePrivateChatDeletionValue() {
	return ForDevice().Value(AuthorGram::Messages::kRevokePrivateChatDeletion);
}

bool ModerateReportSpam() {
	return ForDevice().Get(AuthorGram::Messages::kModerateReportSpam);
}

rpl::producer<bool> ModerateReportSpamValue() {
	return ForDevice().Value(AuthorGram::Messages::kModerateReportSpam);
}

bool ModerateDeleteAll() {
	return ForDevice().Get(AuthorGram::Messages::kModerateDeleteAll);
}

rpl::producer<bool> ModerateDeleteAllValue() {
	return ForDevice().Value(AuthorGram::Messages::kModerateDeleteAll);
}

bool ModerateBan() {
	return ForDevice().Get(AuthorGram::Messages::kModerateBan);
}

rpl::producer<bool> ModerateBanValue() {
	return ForDevice().Value(AuthorGram::Messages::kModerateBan);
}

} // namespace AuthorGram::Hooks::Messages
