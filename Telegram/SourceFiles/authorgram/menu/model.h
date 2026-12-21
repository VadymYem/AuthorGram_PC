#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/menu.h"
#include "authorgram/hooks/menu/action_id.h"

#include <array>

namespace AuthorGram::Menu {

enum class Visibility { Show, Hide, WithOption };

struct Entry {
	ActionId id;
	const char *titleKey;
};

inline constexpr auto kEntries = std::array<Entry, 40>({{
	{ ActionId::Reply, "lng_authorgram_menu_reply" },
	{ ActionId::Edit, "lng_authorgram_menu_edit" },
	{ ActionId::Copy, "lng_authorgram_menu_copy" },
	{ ActionId::CopyLink, "lng_authorgram_menu_copy_link" },
	{ ActionId::Forward, "lng_authorgram_menu_forward" },
	{ ActionId::Translate, "lng_authorgram_menu_translate" },
	{ ActionId::Pin, "lng_authorgram_menu_pin" },
	{ ActionId::Select, "lng_authorgram_menu_select" },
	{ ActionId::Statistics, "lng_authorgram_menu_statistics" },
	{ ActionId::Report, "lng_authorgram_menu_report" },
	{ ActionId::BlockSender, "lng_authorgram_menu_block_sender" },
	{ ActionId::Image, "lng_authorgram_menu_image" },
	{ ActionId::Delete, "lng_authorgram_menu_delete" },
	{ ActionId::StickerPack, "lng_authorgram_menu_sticker_pack" },
	{ ActionId::ForwardToSaved, "lng_authorgram_forward_saved" },
	{ ActionId::DownloadQueue, "lng_authorgram_queue_add" },
	{ ActionId::ClearCache, "lng_authorgram_menu_clear_cache" },
	{ ActionId::Repeat, "lng_authorgram_menu_repeat" },
	{ ActionId::RepeatAsCopy, "lng_authorgram_menu_repeat_as_copy" },
	{ ActionId::ForwardWithoutQuote, "lng_authorgram_menu_forward_without_quote" },
	{ ActionId::Batch, "lng_authorgram_menu_batch" },
	{ ActionId::SelectSender, "lng_authorgram_menu_select_sender" },
	{ ActionId::MediaInfo, "lng_authorgram_menu_media_info" },
	{ ActionId::Screenshot, "lng_authorgram_menu_screenshot" },
	{ ActionId::Reading, "lng_authorgram_menu_reading" },
	{ ActionId::FilterAuthor, "lng_authorgram_filter_author_hide" },
	{ ActionId::EditHistory, "lng_authorgram_menu_edit_history" },
	{ ActionId::DeletedMessages, "lng_authorgram_menu_deleted_messages" },
	{ ActionId::RestoredMedia, "lng_authorgram_menu_restored_media" },
	{ ActionId::ReadUntilHere, "lng_authorgram_menu_read_until_here" },
	{ ActionId::HistoryExclusion, "lng_authorgram_menu_history_exclude" },
	{ ActionId::ButtonData, "lng_authorgram_menu_button_data" },
	{ ActionId::MessageDetails, "lng_authorgram_menu_details" },
	{ ActionId::CopyMarkdown, "lng_authorgram_menu_copy_markdown" },
	{ ActionId::SelectRange, "lng_authorgram_menu_select_range" },
	{ ActionId::BatchUnpin, "lng_authorgram_menu_unpin_selected" },
	{ ActionId::QuickRatingFirst, "lng_authorgram_menu_quick_rating_first" },
	{ ActionId::QuickRatingSecond, "lng_authorgram_menu_quick_rating_second" },
	{ ActionId::Reminder, "lng_authorgram_menu_reminder" },
	{ ActionId::HideMessage, "lng_authorgram_menu_hide_message" },
}});

[[nodiscard]] Visibility DefaultVisibility(ActionId id);
[[nodiscard]] bool ValidateConfig(const QByteArray &raw);
[[nodiscard]] Visibility ReadVisibility(const QByteArray &raw, ActionId id);
[[nodiscard]] QByteArray WriteVisibility(
	const QByteArray &raw,
	ActionId id,
	Visibility visibility);
[[nodiscard]] bool Visible(Visibility visibility, bool optionHeld);

} // namespace AuthorGram::Menu
