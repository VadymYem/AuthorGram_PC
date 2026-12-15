// Generated from proto/authorgram/settings/v1/compose.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/codec.h"

namespace AuthorGram::Compose {

[[nodiscard]] bool ValidQuickReplies(const QByteArray &value);
[[nodiscard]] bool ValidTextReplacementsBytes(const QByteArray &value);
[[nodiscard]] bool ValidLinkInlineBotsBytes(const QByteArray &value);

inline constexpr auto kHideAttachButton = Option<bool>{
	"authorgram.hideAttachButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_attach_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideEmojiButton = Option<bool>{
	"authorgram.hideEmojiButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_emoji_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideRecordingButton = Option<bool>{
	"authorgram.hideRecordingButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_recording_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideBotCommandButton = Option<bool>{
	"authorgram.hideBotCommandButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_bot_command_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideBotMenu = Option<bool>{
	"authorgram.hideBotMenu",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_bot_menu",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideAutoDeleteButton = Option<bool>{
	"authorgram.hideAutoDeleteButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_auto_delete_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideGiftButton = Option<bool>{
	"authorgram.hideGiftButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_gift_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideAiButton = Option<bool>{
	"authorgram.hideAiButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_ai_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideSendAsButton = Option<bool>{
	"authorgram.hideSendAsButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_send_as_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideStarsReactionButton = Option<bool>{
	"authorgram.hideStarsReactionButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_stars_reaction_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kHideChannelMuteButton = Option<bool>{
	"authorgram.hideChannelMuteButton",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_hide_channel_mute_button",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kDisableEmojiHover = Option<bool>{
	"authorgram.disableEmojiHover",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_disable_emoji_hover",
	0 };
inline constexpr auto kDisableAttachHover = Option<bool>{
	"authorgram.disableAttachHover",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_disable_attach_hover",
	0 };
inline constexpr auto kBotCommandsToDraft = Option<bool>{
	"authorgram.botCommandsToDraft",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_bot_commands_to_draft",
	0 };
inline constexpr auto kMentionMenu = Option<bool>{
	"authorgram.mentionMenu",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_mention_menu",
	0 };
inline constexpr auto kInputPlaceholderMode = Option<int>{
	"authorgram.inputPlaceholderMode",
	Scope::Device,
	0,
	Category::Compose,
	"lng_authorgram_input_placeholder",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline constexpr auto kDisableAutoMarkdown = Option<bool>{
	"authorgram.disableAutoMarkdown",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_disable_auto_markdown",
	0 };
inline constexpr auto kFormatToolbar = Option<bool>{
	"authorgram.formatToolbar",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_format_toolbar",
	0 };
inline const auto kDefaultCodeLanguage = Option<QString>{
	"authorgram.defaultCodeLanguage",
	Scope::Device,
	QString(),
	Category::Compose,
	"lng_authorgram_default_code_language",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 32) && (Codec::Matches(value, QString::fromUtf8("^[A-Za-z0-9+-]*$"))));
	} };
inline constexpr auto kSpaceOnSend = Option<bool>{
	"authorgram.spaceOnSend",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_space_on_send",
	0 };
inline constexpr auto kSpaceOnEdit = Option<bool>{
	"authorgram.spaceOnEdit",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_space_on_edit",
	0 };
inline constexpr auto kDraftTranslation = Option<bool>{
	"authorgram.draftTranslation",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_draft_translation",
	0 };
inline const auto kQuickReplies = Option<QByteArray>{
	"authorgram.quickReplies",
	Scope::Device,
	QByteArray("{\"version\":1,\"replies\":[\"\",\"\"]}"),
	Category::Compose,
	"lng_authorgram_quick_replies",
	0,
	&ValidQuickReplies };
inline const auto kTextReplacements = Option<QByteArray>{
	"authorgram.textReplacements",
	Scope::Device,
	QByteArray(),
	Category::Compose,
	"lng_authorgram_text_replacements",
	0,
	&ValidTextReplacementsBytes };
inline const auto kLinkInlineBots = Option<QByteArray>{
	"authorgram.linkInlineBots",
	Scope::Device,
	QByteArray(),
	Category::Compose,
	"lng_authorgram_link_inline_bots",
	0,
	&ValidLinkInlineBotsBytes };
inline constexpr auto kDisableLinkPreview = Option<bool>{
	"authorgram.disableLinkPreview",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_disable_link_preview",
	0 };
inline constexpr auto kCaptionAboveMedia = Option<bool>{
	"authorgram.captionAboveMedia",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_caption_above_media",
	0 };
inline constexpr auto kSendSilently = Option<bool>{
	"authorgram.sendSilently",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_send_silently",
	0 };
inline constexpr auto kOwnerSendAs = Option<bool>{
	"authorgram.ownerSendAs",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_owner_send_as",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kConfirmSticker = Option<bool>{
	"authorgram.confirmSticker",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_confirm_sticker",
	0 };
inline constexpr auto kConfirmGif = Option<bool>{
	"authorgram.confirmGif",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_confirm_gif",
	0 };
inline constexpr auto kPreviewVoice = Option<bool>{
	"authorgram.previewVoice",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_preview_voice",
	0 };
inline constexpr auto kPreviewRoundVideo = Option<bool>{
	"authorgram.previewRoundVideo",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_preview_round_video",
	0 };
inline constexpr auto kConfirmPrivateCall = Option<bool>{
	"authorgram.confirmPrivateCall",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_confirm_private_call",
	0 };
inline constexpr auto kForwardBeforeComment = Option<bool>{
	"authorgram.forwardBeforeComment",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_forward_before_comment",
	0 };
inline constexpr auto kRememberForwardOptions = Option<bool>{
	"authorgram.rememberForwardOptions",
	Scope::Device,
	false,
	Category::Compose,
	"lng_authorgram_remember_forward_options",
	0 };
inline constexpr auto kLastForwardOptions = Option<int>{
	"authorgram.lastForwardOptions",
	Scope::Device,
	0,
	Category::Compose,
	"lng_authorgram_remember_forward_options",
	static_cast<unsigned>(Flag::Hidden),
	[](const int &value) {
		return (value == 0)
			|| (((value == 0 || value == 1 || value == 2)));
	} };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kHideAttachButton));
	Expects(registry.Add(kHideEmojiButton));
	Expects(registry.Add(kHideRecordingButton));
	Expects(registry.Add(kHideBotCommandButton));
	Expects(registry.Add(kHideBotMenu));
	Expects(registry.Add(kHideAutoDeleteButton));
	Expects(registry.Add(kHideGiftButton));
	Expects(registry.Add(kHideAiButton));
	Expects(registry.Add(kHideSendAsButton));
	Expects(registry.Add(kHideStarsReactionButton));
	Expects(registry.Add(kHideChannelMuteButton));
	Expects(registry.Add(kDisableEmojiHover));
	Expects(registry.Add(kDisableAttachHover));
	Expects(registry.Add(kBotCommandsToDraft));
	Expects(registry.Add(kMentionMenu));
	Expects(registry.Add(kInputPlaceholderMode));
	Expects(registry.Add(kDisableAutoMarkdown));
	Expects(registry.Add(kFormatToolbar));
	Expects(registry.Add(kDefaultCodeLanguage));
	Expects(registry.Add(kSpaceOnSend));
	Expects(registry.Add(kSpaceOnEdit));
	Expects(registry.Add(kDraftTranslation));
	Expects(registry.Add(kQuickReplies));
	Expects(registry.Add(kTextReplacements));
	Expects(registry.Add(kLinkInlineBots));
	Expects(registry.Add(kDisableLinkPreview));
	Expects(registry.Add(kCaptionAboveMedia));
	Expects(registry.Add(kSendSilently));
	Expects(registry.Add(kOwnerSendAs));
	Expects(registry.Add(kConfirmSticker));
	Expects(registry.Add(kConfirmGif));
	Expects(registry.Add(kPreviewVoice));
	Expects(registry.Add(kPreviewRoundVideo));
	Expects(registry.Add(kConfirmPrivateCall));
	Expects(registry.Add(kForwardBeforeComment));
	Expects(registry.Add(kRememberForwardOptions));
	Expects(registry.Add(kLastForwardOptions));
}

} // namespace AuthorGram::Compose
