#include "authorgram/settings/messages.h"

#include "authorgram/core/options.h"
#include "authorgram/messages/options.h"
#include "authorgram/hooks/messages/reading.h"
#include "authorgram/settings/gen/messages_rows.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "lang/lang_keys.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class MessagesSection final : public Page<MessagesSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_messages();
	}

	static const SectionBuildMethod kBuild;

};

QString ReadingChineseLabel(int value) {
	switch (value) {
	case 1: return tr::lng_authorgram_reading_simplified(tr::now);
	case 2: return tr::lng_authorgram_reading_traditional(tr::now);
	default: return tr::lng_authorgram_reading_off(tr::now);
	}
}

void ReadingChineseBox(not_null<Ui::GenericBox*> box) {
	box->setTitle(tr::lng_authorgram_reading_chinese());
	const auto group = std::make_shared<Ui::RadiobuttonGroup>(
		ForDevice().Get(Messages::kReadingChinese));
	for (auto value = 0; value != 3; ++value) {
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, group, value, ReadingChineseLabel(value),
			st::settingsSendType), st::settingsSendTypePadding);
	}
	group->setChangedCallback([=](int value) {
		Expects(ForDevice().Set(Messages::kReadingChinese, value));
		box->closeBox();
	});
}

const auto kMeta = BuildHelper({
	.id = MessagesSection::Id(),
	.parentId = HomeId(),
	.title = Messages::kSubpageTitle,
	.icon = Messages::kSubpageIcon,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();
	Messages::AddLayout(builder, {
		.readingChinese = [&] {
			const auto available = Messages::ChineseConversionAvailable();
			const auto chinese = AddRow(builder, {
				.id = u"authorgram/messages/reading-chinese"_q,
				.title = tr::lng_authorgram_reading_chinese(),
				.label = available
					? rpl::producer<QString>(
						ForDevice().Value(Messages::kReadingChinese)
						| rpl::map(ReadingChineseLabel))
					: rpl::producer<QString>(rpl::single(
						tr::lng_authorgram_reading_unavailable(tr::now))),
				.onClick = [=] { controller->show(Box(ReadingChineseBox)); },
				.keywords = { u"Chinese"_q, u"simplified"_q, u"traditional"_q },
				.visual = {
					.icon = &st::menuIconTranslate,
					.about = tr::lng_authorgram_reading_chinese_about,
				},
			});
			if (chinese && !available) {
				chinese->setDisabled(true);
			}
		},
	});
});

const SectionBuildMethod MessagesSection::kBuild = kMeta.build;

} // namespace

Settings::Type MessagesId() {
	return MessagesSection::Id();
}

} // namespace AuthorGram
