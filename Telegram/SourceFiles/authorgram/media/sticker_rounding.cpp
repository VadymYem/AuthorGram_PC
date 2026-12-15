#include "authorgram/hooks/media/stickers.h"

#include "authorgram/hooks/gen/media.h"

namespace AuthorGram::Hooks::Media {

Images::Options StickerRoundOptions(bool emoji) {
	return (!emoji && RoundedStickers())
		? Images::RoundOptions(ImageRoundRadius::Large)
		: Images::Options();
}

QImage RoundStickerFrame(const QImage &frame, bool emoji) {
	return (emoji || frame.isNull() || !RoundedStickers())
		? frame
		: Images::Round(QImage(frame), ImageRoundRadius::Large);
}

} // namespace AuthorGram::Hooks::Media
