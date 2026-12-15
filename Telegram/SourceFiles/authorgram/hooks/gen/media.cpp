// Generated from proto/authorgram/settings/v1/media.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/media.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/media.h"

namespace AuthorGram::Hooks::Media {

int StickerScale() {
	return ForDevice().Get(AuthorGram::Media::kStickerScale);
}

rpl::producer<int> StickerScaleValue() {
	return ForDevice().Value(AuthorGram::Media::kStickerScale);
}

bool HideStickerTime() {
	return ForDevice().Get(AuthorGram::Media::kHideStickerTime);
}

rpl::producer<bool> HideStickerTimeValue() {
	return ForDevice().Value(AuthorGram::Media::kHideStickerTime);
}

bool RoundedStickers() {
	return ForDevice().Get(AuthorGram::Media::kRoundedStickers);
}

rpl::producer<bool> RoundedStickersValue() {
	return ForDevice().Value(AuthorGram::Media::kRoundedStickers);
}

int RecentStickerLimit() {
	return ForDevice().Get(AuthorGram::Media::kRecentStickerLimit);
}

rpl::producer<int> RecentStickerLimitValue() {
	return ForDevice().Value(AuthorGram::Media::kRecentStickerLimit);
}

bool HideGroupStickers() {
	return ForDevice().Get(AuthorGram::Media::kHideGroupStickers);
}

rpl::producer<bool> HideGroupStickersValue() {
	return ForDevice().Value(AuthorGram::Media::kHideGroupStickers);
}

bool HideRecommendedStickers() {
	return ForDevice().Get(AuthorGram::Media::kHideRecommendedStickers);
}

rpl::producer<bool> HideRecommendedStickersValue() {
	return ForDevice().Value(AuthorGram::Media::kHideRecommendedStickers);
}

bool HideRecommendedEmoji() {
	return ForDevice().Get(AuthorGram::Media::kHideRecommendedEmoji);
}

rpl::producer<bool> HideRecommendedEmojiValue() {
	return ForDevice().Value(AuthorGram::Media::kHideRecommendedEmoji);
}

bool HideGreetingSticker() {
	return ForDevice().Get(AuthorGram::Media::kHideGreetingSticker);
}

rpl::producer<bool> HideGreetingStickerValue() {
	return ForDevice().Value(AuthorGram::Media::kHideGreetingSticker);
}

bool StickerPackAuthor() {
	return ForDevice().Get(AuthorGram::Media::kStickerPackAuthor);
}

rpl::producer<bool> StickerPackAuthorValue() {
	return ForDevice().Value(AuthorGram::Media::kStickerPackAuthor);
}

QString StickerAuthorBot() {
	return ForDevice().Get(AuthorGram::Media::kStickerAuthorBot);
}

rpl::producer<QString> StickerAuthorBotValue() {
	return ForDevice().Value(AuthorGram::Media::kStickerAuthorBot);
}

bool HideGifCategories() {
	return ForDevice().Get(AuthorGram::Media::kHideGifCategories);
}

rpl::producer<bool> HideGifCategoriesValue() {
	return ForDevice().Value(AuthorGram::Media::kHideGifCategories);
}

bool DisableVideoAutoplay() {
	return ForDevice().Get(AuthorGram::Media::kDisableVideoAutoplay);
}

rpl::producer<bool> DisableVideoAutoplayValue() {
	return ForDevice().Value(AuthorGram::Media::kDisableVideoAutoplay);
}

bool GifPlaybackControls() {
	return ForDevice().Get(AuthorGram::Media::kGifPlaybackControls);
}

rpl::producer<bool> GifPlaybackControlsValue() {
	return ForDevice().Value(AuthorGram::Media::kGifPlaybackControls);
}

bool Mp4FilePreview() {
	return ForDevice().Get(AuthorGram::Media::kMp4FilePreview);
}

rpl::producer<bool> Mp4FilePreviewValue() {
	return ForDevice().Value(AuthorGram::Media::kMp4FilePreview);
}

bool ForceClickPreview() {
	return ForDevice().Get(AuthorGram::Media::kForceClickPreview);
}

rpl::producer<bool> ForceClickPreviewValue() {
	return ForDevice().Value(AuthorGram::Media::kForceClickPreview);
}

bool DownloadsPerChat() {
	return ForDevice().Get(AuthorGram::Media::kDownloadsPerChat);
}

rpl::producer<bool> DownloadsPerChatValue() {
	return ForDevice().Value(AuthorGram::Media::kDownloadsPerChat);
}

bool DenoiseVoiceMessages() {
	return ForDevice().Get(AuthorGram::Media::kDenoiseVoiceMessages);
}

rpl::producer<bool> DenoiseVoiceMessagesValue() {
	return ForDevice().Value(AuthorGram::Media::kDenoiseVoiceMessages);
}

bool StoryPosting() {
	return ForDevice().Get(AuthorGram::Media::kStoryPosting);
}

rpl::producer<bool> StoryPostingValue() {
	return ForDevice().Value(AuthorGram::Media::kStoryPosting);
}

bool ExpandedAudioPlayer() {
	return ForDevice().Get(AuthorGram::Media::kExpandedAudioPlayer);
}

rpl::producer<bool> ExpandedAudioPlayerValue() {
	return ForDevice().Value(AuthorGram::Media::kExpandedAudioPlayer);
}

bool RememberPlaybackPosition() {
	return ForDevice().Get(AuthorGram::Media::kRememberPlaybackPosition);
}

rpl::producer<bool> RememberPlaybackPositionValue() {
	return ForDevice().Value(AuthorGram::Media::kRememberPlaybackPosition);
}

bool SpacePlayback() {
	return ForDevice().Get(AuthorGram::Media::kSpacePlayback);
}

rpl::producer<bool> SpacePlaybackValue() {
	return ForDevice().Value(AuthorGram::Media::kSpacePlayback);
}

int DownloadsCategory(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Media::kDownloadsCategory);
}

rpl::producer<int> DownloadsCategoryValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Media::kDownloadsCategory);
}

bool DownloadsAllAccounts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Media::kDownloadsAllAccounts);
}

rpl::producer<bool> DownloadsAllAccountsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Media::kDownloadsAllAccounts);
}

bool SequentialDownloads() {
	return ForDevice().Get(AuthorGram::Media::kSequentialDownloads);
}

rpl::producer<bool> SequentialDownloadsValue() {
	return ForDevice().Value(AuthorGram::Media::kSequentialDownloads);
}

} // namespace AuthorGram::Hooks::Media
