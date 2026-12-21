#include "authorgram/settings/rules.h"

#include "authorgram/ext_host.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/gen/filters_rows.h"
#include "authorgram/settings/keyword_alerts.h"
#include "authorgram/filters/settings.h"
#include "authorgram/links/settings.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/layers/generic_box.h"
#include "window/window_session_controller.h"

#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class RulesSection final : public Page<RulesSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_rules();
	}

	static const SectionBuildMethod kBuild;

};

const auto kMeta = BuildHelper({
	.id = RulesSection::Id(),
	.parentId = HomeId(),
	.title = Filters::kSubpageTitle,
	.icon = Filters::kSubpageIcon,
}, [](SectionBuilder &builder) {
	if (!AuthorGram::Ext::CanUseCapability(
			qint64(builder.session()->userId().bare),
			AuthorGram::Ext::Capability::AdvancedFilters)) {
		return;
	}
	const auto controller = builder.controller();
	builder.addSkip();
	AddRow(builder, {
		.id = u"authorgram/rules/messages"_q,
		.title = tr::lng_authorgram_filters(),
		.onClick = [=] {
			controller->show(Box(Filters::SettingsBox, &controller->session()));
		},
		.keywords = { u"filter"_q, u"regex"_q },
		.visual = {
			.icon = &st::menuIconTagFilter,
			.about = tr::lng_authorgram_filters_row_about,
		},
	});
	EndSection(builder, tr::lng_authorgram_rules_filters_about);
	builder.addSkip();
	AddRow(builder, {
		.id = u"authorgram/rules/links"_q,
		.title = tr::lng_authorgram_link_rules(),
		.onClick = [=] {
			controller->show(Box(Links::SettingsBox));
		},
		.keywords = { u"link"_q, u"URL"_q },
		.visual = {
			.icon = &st::menuIconLinks,
			.about = tr::lng_authorgram_link_rules_row_about,
		},
	});
	EndSection(builder, tr::lng_authorgram_rules_links_about);
	builder.addSkip();
	Filters::AddKeywordAlerts(builder);
	EndSection(builder, tr::lng_authorgram_rules_alerts_about);
});

const SectionBuildMethod RulesSection::kBuild = kMeta.build;

} // namespace

Settings::Type RulesId() {
	return RulesSection::Id();
}

} // namespace AuthorGram
