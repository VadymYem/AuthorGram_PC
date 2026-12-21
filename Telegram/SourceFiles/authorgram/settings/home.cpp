#include "authorgram/settings/home.h"
#include "authorgram/ag_feed_ui.h"
#include "authorgram/ag_support_ui.h"
#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "authorgram/hooks/settings/about.h"
#include "authorgram/settings/interface.h"
#include "authorgram/settings/licenses.h"
#include "authorgram/settings/messages.h"
#include "authorgram/settings/menu.h"
#include "authorgram/settings/chats.h"
#include "authorgram/settings/compose.h"
#include "authorgram/settings/config.h"
#include "authorgram/settings/media.h"
#include "authorgram/settings/privacy.h"
#include "authorgram/settings/services.h"
#include "authorgram/settings/presets.h"
#include "authorgram/settings/restart.h"
#include "authorgram/settings/rules.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/gen/chats_rows.h"
#include "authorgram/settings/gen/compose_rows.h"
#include "authorgram/settings/gen/filters_rows.h"
#include "authorgram/settings/gen/interface_rows.h"
#include "authorgram/settings/gen/media_rows.h"
#include "authorgram/settings/gen/menu_rows.h"
#include "authorgram/settings/gen/messages_rows.h"
#include "authorgram/settings/gen/privacy_rows.h"
#include "authorgram/settings/gen/services_rows.h"
#include "authorgram/settings/home_cover.h"
#include "authorgram/features/updates/checker.h"

#include "boxes/about_box.h"
#include "core/click_handler_types.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class Home final : public Page<Home> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_settings();
	}

	static const SectionBuildMethod kBuild;

};

void AddFeatured(SectionBuilder &builder) {
	const auto controller = builder.controller();
	AuthorGram::ExtUi::FillExtraHomeRows(builder);
	AddRow(builder, {
		.id = u"authorgram/home/presets"_q,
		.title = tr::lng_authorgram_presets(),
		.onClick = [=] {
			if (controller) {
				Presets::ShowPresets(controller);
			}
		},
		.keywords = { u"preset"_q, u"setup"_q, u"quick"_q, u"Telegram X"_q },
		.visual = {
			.icon = &st::menuIconCustomize,
			.tile = &st::settingsIconBg5,
			.about = tr::lng_authorgram_home_presets_about,
		},
	});
	if (controller) {
		crl::on_main(controller, [=] { Presets::OfferPresetsOnce(controller); });
	}
}

void AddGroup(
		SectionBuilder &builder,
		rpl::producer<QString> title,
		FnMut<void()> fill) {
	builder.addDivider();
	builder.addSkip();
	builder.addSubsectionTitle(std::move(title));
	fill();
	builder.addSkip();
}

void AddUpdateCheck(SectionBuilder &builder) {
	if (!Updates::UpdateChecksAvailable()) {
		return;
	}
	const auto controller = builder.controller();
	AddRow(builder, {
		.id = u"authorgram/home/check-updates"_q,
		.title = tr::lng_authorgram_update_check_now(),
		.label = Updates::StateValue(
		) | rpl::map([](const Updates::UpdateState &state) {
			if (state.status == Updates::Status::Checking) {
				return tr::lng_authorgram_update_checking(tr::now);
			} else if (state.status == Updates::Status::Downloading) {
				return u"%1%"_q.arg(state.progress);
			} else if (state.status == Updates::Status::Installing) {
				return u"Installing..."_q;
			}
			return QString();
		}),
		.onClick = [=] {
			Updates::CheckForUpdatesNow(crl::guard(controller, [=](
					Updates::CheckResult result) {
				if (result == Updates::CheckResult::UpToDate) {
					controller->showToast(tr::lng_authorgram_update_latest(tr::now));
				} else if (result == Updates::CheckResult::Failed) {
					controller->showToast(tr::lng_authorgram_update_failed(tr::now));
				}
			}));
		},
		.keywords = { u"update"_q, u"version"_q, u"GitHub"_q },
		.visual = {
			.icon = &st::menuIconDownload,
			.tile = &st::settingsIconBg2,
			.about = tr::lng_authorgram_home_update_about,
		},
	});
}

void AddAbout(SectionBuilder &builder) {
	builder.addDivider();
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_authorgram_home_about());
	const auto controller = builder.controller();
	AddRow(builder, {
		.id = u"authorgram/home/support"_q,
		.title = tr::lng_authorgram_support_title(),
		.onClick = [=] {
			if (controller) {
				AuthorGram::ShowSupportAuthorGramBox(controller);
			}
		},
		.keywords = { u"support"_q, u"badge"_q, u"donate"_q, u"pro"_q },
		.visual = {
			.icon = &st::menuIconStar,
			.tile = &st::settingsIconBg4,
			.about = tr::lng_authorgram_support_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/home/about"_q,
		.title = tr::lng_authorgram_about_title(),
		.onClick = [=] {
			if (controller) {
				controller->show(Box(AuthorGram::AboutBox));
			}
		},
		.keywords = { u"about"_q, u"disclaimer"_q, u"license"_q },
		.visual = {
			.icon = &st::menuIconInfo,
			.tile = &st::settingsIconBg4,
			.about = tr::lng_authorgram_home_info_about,
		},
	});
	AddUpdateCheck(builder);
	AddRow(builder, {
		.title = tr::lng_authorgram_source_code(),
		.onClick = [] {
			UrlClickHandler::Open(u"https://github.com/VadymYem/AuthorGram_PC"_q);
		},
		.visual = {
			.icon = &st::menuIconLink,
			.tile = &st::settingsIconBg8,
			.about = tr::lng_authorgram_home_source_about,
		},
	});
	AddRow(builder, {
		.title = tr::lng_authorgram_licenses(),
		.onClick = [=] {
			if (controller) {
				ShowLicenses(controller);
			}
		},
		.visual = {
			.icon = &st::menuIconFile,
			.tile = &st::settingsIconBg1,
			.about = tr::lng_authorgram_home_licenses_about,
		},
	});
	builder.addSkip();
}

const auto kMeta = BuildHelper({
	.id = Home::Id(),
	.parentId = MainId(),
	.title = &tr::lng_authorgram_settings,
	.icon = &st::menuIconAuthorGram,
}, [](SectionBuilder &builder) {
	AddHomeCover(builder);
	builder.addDivider();
	builder.addSkip();
	AddFeatured(builder);
	builder.addSkip();
	AddGroup(builder, tr::lng_authorgram_home_appearance(), [&] {
		ServiceSettings::AddSubpageButton(builder, ServicesId());
		Interface::AddSubpageButton(builder, InterfaceId());
		Chats::AddSubpageButton(builder, ChatsId());
		Messages::AddSubpageButton(builder, MessagesId());
		Compose::AddSubpageButton(builder, ComposeId());
		if (AuthorGram::Ext::CanUseCapability(
				qint64(builder.session()->userId().bare),
				AuthorGram::Ext::Capability::AdvancedFilters)) {
			Filters::AddSubpageButton(builder, RulesId());
		}
		Media::AddSubpageButton(builder, MediaId());
		const auto controller = builder.controller();
		AddRow(builder, {
			.id = u"authorgram/home/feed"_q,
			.title = tr::lng_authorgram_feed_title(),
			.onClick = [=] {
				if (controller) {
					AuthorGram::Feed::ShowFeedBox(controller);
				}
			},
			.keywords = { u"feed"_q, u"channels"_q, u"posts"_q },
			.visual = {
				.icon = &st::menuIconChannel,
				.tile = &st::settingsIconBg3,
				.about = tr::lng_authorgram_feed_about,
			},
		});
		Menu::AddSubpageButton(builder, MenuId());
		Privacy::AddSubpageButton(builder, PrivacyId());
	});
	AddGroup(builder, tr::lng_authorgram_section_config_files(), [&] {
		const auto controller = builder.controller();
		AddRow(builder, {
			.id = u"authorgram/home/import"_q,
			.title = tr::lng_authorgram_config_import(),
			.onClick = [=] {
				if (controller) {
					ShowImportFilePicker(controller);
				}
			},
			.keywords = { u"import"_q, u"agpack"_q, u"android"_q, u"backup"_q },
			.visual = {
				.icon = &st::menuIconImportTheme,
				.tile = &st::settingsIconBg6,
				.about = tr::lng_authorgram_config_import_row_about,
			},
		});
		AddRow(builder, {
			.id = u"authorgram/home/export"_q,
			.title = tr::lng_authorgram_config_export(),
			.onClick = [=] {
				if (controller) {
					ShowExportFilePicker(controller);
				}
			},
			.keywords = { u"export"_q, u"backup"_q },
			.visual = {
				.icon = &st::menuIconExportTheme,
				.tile = &st::settingsIconBg6,
				.about = tr::lng_authorgram_config_export_about,
			},
		});
		AddConfigButton(builder);
		AddRow(builder, {
			.id = u"authorgram/home/reset"_q,
			.title = tr::lng_authorgram_config_reset(),
			.onClick = [=] {
				if (controller) {
					ShowResetDialog(controller);
				}
			},
			.keywords = { u"reset"_q },
			.visual = {
				.icon = &st::menuIconRetractVote,
				.tile = &st::settingsIconBg1,
				.about = tr::lng_authorgram_config_reset_row_about,
			},
		});
		AddRow(builder, {
			.id = u"authorgram/home/restart"_q,
			.title = tr::lng_settings_restart_now(),
			.onClick = [=] {
				if (controller) {
					ShowRestartPrompt(controller);
				}
			},
			.keywords = { u"restart"_q },
			.visual = {
				.icon = &st::menuIconRestore,
				.tile = &st::settingsIconBg1,
			},
		});
	});
	AddAbout(builder);
	builder.addDividerText(tr::lng_authorgram_settings_note());
});

const SectionBuildMethod Home::kBuild = kMeta.build;

} // namespace

Settings::Type HomeId() {
	return Home::Id();
}

void AddSettingsEntry(SectionBuilder &builder) {
	builder.addSectionButton({
		.title = tr::lng_authorgram_settings(),
		.targetSection = Home::Id(),
		.icon = { &st::menuIconAuthorGram },
		.keywords = { u"AuthorGram"_q, u"desktop"_q },
	});
}

} // namespace AuthorGram
