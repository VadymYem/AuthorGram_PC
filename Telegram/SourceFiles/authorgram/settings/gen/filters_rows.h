// Generated from proto/authorgram/settings/v1/filters.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "base/basic_types.h"
#include "lang/lang_keys.h"
#include "authorgram/schema/gen/settings/filters.h"
#include "authorgram/settings/rows.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"

#include <array>

namespace AuthorGram::Filters {


struct CustomRows {
	CustomRow filters;
	CustomRow ruleSubscription;
	CustomRow hiddenMessages;
	CustomRow keywordAlerts;
};

inline void AddLayout(
		::Settings::Builder::SectionBuilder &builder,
		const CustomRows &custom) {
	custom.filters();
	custom.ruleSubscription();
	custom.hiddenMessages();
	custom.keywordAlerts();
}

inline constexpr auto kSubpageTitle = &tr::lng_authorgram_rules;
inline constexpr auto kSubpageAbout = &tr::lng_authorgram_page_filters_about;
inline const auto kSubpageIcon = &st::menuIconTagFilter;
inline const auto kSubpageTile = &st::settingsIconBg2;

inline void AddSubpageButton(
		::Settings::Builder::SectionBuilder &builder,
		::Settings::Type section) {
	AddPageButton(builder, {
		.title = (*kSubpageTitle)(),
		.section = section,
		.icon = kSubpageIcon,
		.tile = kSubpageTile,
		.keywords = { u"filter"_q, u"link"_q },
		.about = *kSubpageAbout,
	});
}

} // namespace AuthorGram::Filters
