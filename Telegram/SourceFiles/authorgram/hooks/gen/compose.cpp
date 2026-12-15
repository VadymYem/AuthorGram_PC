// Generated from proto/authorgram/settings/v1/compose.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/compose.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/compose.h"

namespace AuthorGram::Hooks::Compose {

bool HideAttachButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideAttachButton);
}

rpl::producer<bool> HideAttachButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideAttachButton);
}

bool HideEmojiButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideEmojiButton);
}

rpl::producer<bool> HideEmojiButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideEmojiButton);
}

bool HideRecordingButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideRecordingButton);
}

rpl::producer<bool> HideRecordingButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideRecordingButton);
}

bool HideBotCommandButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideBotCommandButton);
}

rpl::producer<bool> HideBotCommandButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideBotCommandButton);
}

bool HideBotMenu() {
	return ForDevice().Get(AuthorGram::Compose::kHideBotMenu);
}

rpl::producer<bool> HideBotMenuValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideBotMenu);
}

bool HideAutoDeleteButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideAutoDeleteButton);
}

rpl::producer<bool> HideAutoDeleteButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideAutoDeleteButton);
}

bool HideGiftButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideGiftButton);
}

rpl::producer<bool> HideGiftButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideGiftButton);
}

bool HideAiButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideAiButton);
}

rpl::producer<bool> HideAiButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideAiButton);
}

bool HideSendAsButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideSendAsButton);
}

rpl::producer<bool> HideSendAsButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideSendAsButton);
}

bool HideStarsReactionButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideStarsReactionButton);
}

rpl::producer<bool> HideStarsReactionButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideStarsReactionButton);
}

bool HideChannelMuteButton() {
	return ForDevice().Get(AuthorGram::Compose::kHideChannelMuteButton);
}

rpl::producer<bool> HideChannelMuteButtonValue() {
	return ForDevice().Value(AuthorGram::Compose::kHideChannelMuteButton);
}

bool DisableEmojiHover() {
	return ForDevice().Get(AuthorGram::Compose::kDisableEmojiHover);
}

rpl::producer<bool> DisableEmojiHoverValue() {
	return ForDevice().Value(AuthorGram::Compose::kDisableEmojiHover);
}

bool DisableAttachHover() {
	return ForDevice().Get(AuthorGram::Compose::kDisableAttachHover);
}

rpl::producer<bool> DisableAttachHoverValue() {
	return ForDevice().Value(AuthorGram::Compose::kDisableAttachHover);
}

bool BotCommandsToDraft() {
	return ForDevice().Get(AuthorGram::Compose::kBotCommandsToDraft);
}

rpl::producer<bool> BotCommandsToDraftValue() {
	return ForDevice().Value(AuthorGram::Compose::kBotCommandsToDraft);
}

bool MentionMenu() {
	return ForDevice().Get(AuthorGram::Compose::kMentionMenu);
}

rpl::producer<bool> MentionMenuValue() {
	return ForDevice().Value(AuthorGram::Compose::kMentionMenu);
}

int InputPlaceholderMode() {
	return ForDevice().Get(AuthorGram::Compose::kInputPlaceholderMode);
}

rpl::producer<int> InputPlaceholderModeValue() {
	return ForDevice().Value(AuthorGram::Compose::kInputPlaceholderMode);
}

bool DisableAutoMarkdown() {
	return ForDevice().Get(AuthorGram::Compose::kDisableAutoMarkdown);
}

rpl::producer<bool> DisableAutoMarkdownValue() {
	return ForDevice().Value(AuthorGram::Compose::kDisableAutoMarkdown);
}

bool FormatToolbar() {
	return ForDevice().Get(AuthorGram::Compose::kFormatToolbar);
}

rpl::producer<bool> FormatToolbarValue() {
	return ForDevice().Value(AuthorGram::Compose::kFormatToolbar);
}

QString DefaultCodeLanguage() {
	return ForDevice().Get(AuthorGram::Compose::kDefaultCodeLanguage);
}

rpl::producer<QString> DefaultCodeLanguageValue() {
	return ForDevice().Value(AuthorGram::Compose::kDefaultCodeLanguage);
}

bool SpaceOnSend() {
	return ForDevice().Get(AuthorGram::Compose::kSpaceOnSend);
}

rpl::producer<bool> SpaceOnSendValue() {
	return ForDevice().Value(AuthorGram::Compose::kSpaceOnSend);
}

bool SpaceOnEdit() {
	return ForDevice().Get(AuthorGram::Compose::kSpaceOnEdit);
}

rpl::producer<bool> SpaceOnEditValue() {
	return ForDevice().Value(AuthorGram::Compose::kSpaceOnEdit);
}

bool DraftTranslation() {
	return ForDevice().Get(AuthorGram::Compose::kDraftTranslation);
}

rpl::producer<bool> DraftTranslationValue() {
	return ForDevice().Value(AuthorGram::Compose::kDraftTranslation);
}

QByteArray QuickReplies() {
	return ForDevice().Get(AuthorGram::Compose::kQuickReplies);
}

rpl::producer<QByteArray> QuickRepliesValue() {
	return ForDevice().Value(AuthorGram::Compose::kQuickReplies);
}

QByteArray TextReplacements() {
	return ForDevice().Get(AuthorGram::Compose::kTextReplacements);
}

rpl::producer<QByteArray> TextReplacementsValue() {
	return ForDevice().Value(AuthorGram::Compose::kTextReplacements);
}

QByteArray LinkInlineBots() {
	return ForDevice().Get(AuthorGram::Compose::kLinkInlineBots);
}

rpl::producer<QByteArray> LinkInlineBotsValue() {
	return ForDevice().Value(AuthorGram::Compose::kLinkInlineBots);
}

bool DisableLinkPreview() {
	return ForDevice().Get(AuthorGram::Compose::kDisableLinkPreview);
}

rpl::producer<bool> DisableLinkPreviewValue() {
	return ForDevice().Value(AuthorGram::Compose::kDisableLinkPreview);
}

bool CaptionAboveMedia() {
	return ForDevice().Get(AuthorGram::Compose::kCaptionAboveMedia);
}

rpl::producer<bool> CaptionAboveMediaValue() {
	return ForDevice().Value(AuthorGram::Compose::kCaptionAboveMedia);
}

bool SendSilently() {
	return ForDevice().Get(AuthorGram::Compose::kSendSilently);
}

rpl::producer<bool> SendSilentlyValue() {
	return ForDevice().Value(AuthorGram::Compose::kSendSilently);
}

bool OwnerSendAs() {
	return ForDevice().Get(AuthorGram::Compose::kOwnerSendAs);
}

rpl::producer<bool> OwnerSendAsValue() {
	return ForDevice().Value(AuthorGram::Compose::kOwnerSendAs);
}

bool ConfirmSticker() {
	return ForDevice().Get(AuthorGram::Compose::kConfirmSticker);
}

rpl::producer<bool> ConfirmStickerValue() {
	return ForDevice().Value(AuthorGram::Compose::kConfirmSticker);
}

bool ConfirmGif() {
	return ForDevice().Get(AuthorGram::Compose::kConfirmGif);
}

rpl::producer<bool> ConfirmGifValue() {
	return ForDevice().Value(AuthorGram::Compose::kConfirmGif);
}

bool PreviewVoice() {
	return ForDevice().Get(AuthorGram::Compose::kPreviewVoice);
}

rpl::producer<bool> PreviewVoiceValue() {
	return ForDevice().Value(AuthorGram::Compose::kPreviewVoice);
}

bool PreviewRoundVideo() {
	return ForDevice().Get(AuthorGram::Compose::kPreviewRoundVideo);
}

rpl::producer<bool> PreviewRoundVideoValue() {
	return ForDevice().Value(AuthorGram::Compose::kPreviewRoundVideo);
}

bool ConfirmPrivateCall() {
	return ForDevice().Get(AuthorGram::Compose::kConfirmPrivateCall);
}

rpl::producer<bool> ConfirmPrivateCallValue() {
	return ForDevice().Value(AuthorGram::Compose::kConfirmPrivateCall);
}

bool ForwardBeforeComment() {
	return ForDevice().Get(AuthorGram::Compose::kForwardBeforeComment);
}

rpl::producer<bool> ForwardBeforeCommentValue() {
	return ForDevice().Value(AuthorGram::Compose::kForwardBeforeComment);
}

bool RememberForwardOptions() {
	return ForDevice().Get(AuthorGram::Compose::kRememberForwardOptions);
}

rpl::producer<bool> RememberForwardOptionsValue() {
	return ForDevice().Value(AuthorGram::Compose::kRememberForwardOptions);
}

int LastForwardOptions() {
	return ForDevice().Get(AuthorGram::Compose::kLastForwardOptions);
}

rpl::producer<int> LastForwardOptionsValue() {
	return ForDevice().Value(AuthorGram::Compose::kLastForwardOptions);
}

} // namespace AuthorGram::Hooks::Compose
