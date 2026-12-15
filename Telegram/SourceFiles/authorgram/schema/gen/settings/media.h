// Generated from proto/authorgram/settings/v1/media.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/codec.h"

namespace AuthorGram::Media {

inline constexpr auto kStickerScale = Option<int>{
	"authorgram.stickerScale",
	Scope::Device,
	100,
	Category::Media,
	"lng_authorgram_sticker_scale",
	static_cast<unsigned>(Flag::RefreshMessageView),
	[](const int &value) {
		return (value == 100)
			|| (((value == 50 || value == 75 || value == 100 || value == 125 || value == 150 || value == 175 || value == 200)));
	} };
inline constexpr auto kHideStickerTime = Option<bool>{
	"authorgram.hideStickerTime",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_sticker_time",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kRoundedStickers = Option<bool>{
	"authorgram.roundedStickers",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_rounded_stickers",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kRecentStickerLimit = Option<int>{
	"authorgram.recentStickerLimit",
	Scope::Device,
	0,
	Category::Media,
	"lng_authorgram_recent_sticker_limit",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 200));
	} };
inline constexpr auto kHideGroupStickers = Option<bool>{
	"authorgram.hideGroupStickers",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_group_stickers",
	0 };
inline constexpr auto kHideRecommendedStickers = Option<bool>{
	"authorgram.hideRecommendedStickers",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_recommended_stickers",
	0 };
inline constexpr auto kHideRecommendedEmoji = Option<bool>{
	"authorgram.hideRecommendedEmoji",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_recommended_emoji",
	0 };
inline constexpr auto kHideGreetingSticker = Option<bool>{
	"authorgram.hideGreetingSticker",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_greeting_sticker",
	0 };
inline constexpr auto kStickerPackAuthor = Option<bool>{
	"authorgram.stickerPackAuthor",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_sticker_pack_author",
	0 };
inline const auto kStickerAuthorBot = Option<QString>{
	"authorgram.stickerAuthorBot",
	Scope::Device,
	QString(),
	Category::Media,
	"lng_authorgram_sticker_author_bot",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 33) && (Codec::Matches(value, QString::fromUtf8("^(@?[A-Za-z][A-Za-z0-9_]{3,31})?$"))));
	} };
inline constexpr auto kHideGifCategories = Option<bool>{
	"authorgram.hideGifCategories",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_hide_gif_categories",
	0 };
inline constexpr auto kDisableVideoAutoplay = Option<bool>{
	"authorgram.disableVideoAutoplay",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_disable_video_autoplay",
	static_cast<unsigned>(Flag::RefreshMessageView) };
inline constexpr auto kGifPlaybackControls = Option<bool>{
	"authorgram.gifPlaybackControls",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_gif_playback_controls",
	0 };
inline constexpr auto kMp4FilePreview = Option<bool>{
	"authorgram.mp4FilePreview",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_mp4_file_preview",
	0 };
inline constexpr auto kForceClickPreview = Option<bool>{
	"authorgram.forceClickPreview",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_force_click_preview",
	0 };
inline constexpr auto kDownloadsPerChat = Option<bool>{
	"authorgram.downloadsPerChat",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_downloads_per_chat",
	0 };
inline constexpr auto kDenoiseVoiceMessages = Option<bool>{
	"authorgram.denoiseVoiceMessages",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_denoise_voice_messages",
	0 };
inline constexpr auto kStoryPosting = Option<bool>{
	"authorgram.storyPosting",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_story_posting",
	0 };
inline constexpr auto kExpandedAudioPlayer = Option<bool>{
	"authorgram.expandedAudioPlayer",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_expanded_audio_player",
	0 };
inline constexpr auto kRememberPlaybackPosition = Option<bool>{
	"authorgram.rememberPlaybackPosition",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_remember_playback_position",
	0 };
inline constexpr auto kSpacePlayback = Option<bool>{
	"authorgram.spacePlayback",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_space_playback",
	0 };
inline constexpr auto kDownloadsCategory = Option<int>{
	"authorgram.downloadsCategory",
	Scope::Account,
	0,
	Category::Media,
	"lng_authorgram_downloads_category",
	static_cast<unsigned>(Flag::Hidden),
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 4));
	} };
inline constexpr auto kDownloadsAllAccounts = Option<bool>{
	"authorgram.downloadsAllAccounts",
	Scope::Account,
	false,
	Category::Media,
	"lng_authorgram_downloads_all_accounts",
	static_cast<unsigned>(Flag::Hidden) };
inline constexpr auto kSequentialDownloads = Option<bool>{
	"authorgram.sequentialDownloads",
	Scope::Device,
	false,
	Category::Media,
	"lng_authorgram_sequential_downloads",
	0 };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kStickerScale));
	Expects(registry.Add(kHideStickerTime));
	Expects(registry.Add(kRoundedStickers));
	Expects(registry.Add(kRecentStickerLimit));
	Expects(registry.Add(kHideGroupStickers));
	Expects(registry.Add(kHideRecommendedStickers));
	Expects(registry.Add(kHideRecommendedEmoji));
	Expects(registry.Add(kHideGreetingSticker));
	Expects(registry.Add(kStickerPackAuthor));
	Expects(registry.Add(kStickerAuthorBot));
	Expects(registry.Add(kHideGifCategories));
	Expects(registry.Add(kDisableVideoAutoplay));
	Expects(registry.Add(kGifPlaybackControls));
	Expects(registry.Add(kMp4FilePreview));
	Expects(registry.Add(kForceClickPreview));
	Expects(registry.Add(kDownloadsPerChat));
	Expects(registry.Add(kDenoiseVoiceMessages));
	Expects(registry.Add(kStoryPosting));
	Expects(registry.Add(kExpandedAudioPlayer));
	Expects(registry.Add(kRememberPlaybackPosition));
	Expects(registry.Add(kSpacePlayback));
	Expects(registry.Add(kDownloadsCategory));
	Expects(registry.Add(kDownloadsAllAccounts));
	Expects(registry.Add(kSequentialDownloads));
}

} // namespace AuthorGram::Media
