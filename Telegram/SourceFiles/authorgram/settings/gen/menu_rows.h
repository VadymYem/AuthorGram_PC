// Generated from proto/authorgram/settings/v1/menu.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "base/basic_types.h"
#include "lang/lang_keys.h"
#include "authorgram/schema/gen/settings/menu.h"
#include "authorgram/settings/rows.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"

#include <array>

namespace AuthorGram::Menu {

inline const auto kToggleRows = std::array<ToggleRow, 1>{ {
	{
		.option = &kConfirmRepeat,
		.title = tr::lng_authorgram_menu_confirm_repeat,
		.id = u"authorgram/menu/confirm-repeat"_q,
		.keywords = { u"repeat"_q, u"confirm"_q },
		.icon = &st::menuIconRepeat,
		.tile = &st::settingsIconBg6,
		.about = tr::lng_authorgram_confirm_repeat_about,
	},
} };

struct CustomRows {
	CustomRow messageMenu;
};

inline void AddLayout(
		::Settings::Builder::SectionBuilder &builder,
		const CustomRows &custom) {
	AddSection(builder, {
		u"authorgram/menu/items"_q,
		tr::lng_authorgram_menu_items,
		{ u"menu"_q, u"action"_q },
	});
	custom.messageMenu();
	EndSection(builder, tr::lng_authorgram_menu_note);
	AddSection(builder, {
		u"authorgram/menu/repeat-rating"_q,
		tr::lng_authorgram_section_repeat_rating,
		{ u"repeat"_q, u"rating"_q, u"reply"_q },
	});
	AddToggle(builder, kToggleRows[0]);
	AddText(builder, {
		.option = &kQuickRatingFirst,
		.title = tr::lng_authorgram_quick_rating_first,
		.id = u"authorgram/menu/quick-rating-first"_q,
		.keywords = { u"rating"_q, u"reply"_q, u"great"_q },
		.placeholder = tr::lng_authorgram_quick_rating_unset,
		.icon = &st::menuIconLike,
		.tile = &st::settingsIconBg6,
		.about = tr::lng_authorgram_quick_rating_first_about,
	});
	AddText(builder, {
		.option = &kQuickRatingSecond,
		.title = tr::lng_authorgram_quick_rating_second,
		.id = u"authorgram/menu/quick-rating-second"_q,
		.keywords = { u"rating"_q, u"reply"_q, u"poor"_q },
		.placeholder = tr::lng_authorgram_quick_rating_unset,
		.icon = &st::menuIconReply,
		.tile = &st::settingsIconBg6,
		.about = tr::lng_authorgram_quick_rating_second_about,
	});
	EndSection(builder, tr::lng_authorgram_quick_rating_note);
}

inline constexpr auto kSubpageTitle = &tr::lng_authorgram_menu;
inline constexpr auto kSubpageAbout = &tr::lng_authorgram_page_menu_about;
inline const auto kSubpageIcon = &st::menuIconReorder;
inline const auto kSubpageTile = &st::settingsIconBg3;

inline void AddSubpageButton(
		::Settings::Builder::SectionBuilder &builder,
		::Settings::Type section) {
	AddPageButton(builder, {
		.title = (*kSubpageTitle)(),
		.section = section,
		.icon = kSubpageIcon,
		.tile = kSubpageTile,
		.keywords = { u"menu"_q, u"actions"_q },
		.about = *kSubpageAbout,
	});
}

} // namespace AuthorGram::Menu
