#include "authorgram/settings/privacy.h"
#include "authorgram/ext_host.h"

#include "authorgram/ag_analytics.h"
#include "authorgram/ag_virustotal_ui.h"
#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "authorgram/admin/unblock_all.h"
#include "authorgram/privacy/options.h"
#include "authorgram/privacy/qr_scan.h"
#include "authorgram/settings/gen/privacy_rows.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "main/main_session_settings.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/layers/generic_box.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"
#include "styles/style_settings.h"

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class PrivacySection final : public Page<PrivacySection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_privacy();
	}

	static const SectionBuildMethod kBuild;

};

const auto kMeta = BuildHelper({
	.id = PrivacySection::Id(),
	.parentId = HomeId(),
	.title = Privacy::kSubpageTitle,
	.icon = Privacy::kSubpageIcon,
}, [](SectionBuilder &builder) {
	builder.addSkip();
	AuthorGram::ExtUi::FillExtraPrivacyRows(builder);
	Privacy::AddLayout(builder);
	AddSection(builder, {
		u"authorgram/privacy/account-tools"_q,
		tr::lng_authorgram_section_account_tools,
		{ u"phone"_q, u"QR"_q, u"blocked"_q },
	});
	const auto session = builder.session();
	const auto button = AddRow(builder, {
		.id = u"authorgram/privacy/hide-my-phone"_q,
		.title = tr::lng_authorgram_hide_my_phone(),
		.toggled = session->settings().phoneNumberHiddenValue(),
		.keywords = { u"phone"_q, u"number"_q },
		.visual = {
			.icon = &st::menuIconCaptionHide,
			.about = tr::lng_authorgram_hide_my_phone_about,
		},
	});
	if (button) {
		button->toggledChanges(
		) | rpl::on_next([=](bool value) {
			session->settings().setPhoneNumberHidden(value);
			session->saveSettingsDelayed();
		}, button->lifetime());
	}
	const auto analyticsButton = AddRow(builder, {
		.id = u"authorgram/privacy/anonymous-analytics"_q,
		.title = tr::lng_authorgram_ag_analytics(),
		.toggled = AuthorGram::Analytics::EnabledValue(),
		.keywords = { u"analytics"_q, u"telemetry"_q, u"statistics"_q },
		.visual = {
			.icon = &st::menuIconStats,
			.about = tr::lng_authorgram_ag_analytics_about,
		},
	});
	if (analyticsButton) {
		analyticsButton->toggledChanges(
		) | rpl::on_next([=](bool value) {
			AuthorGram::Analytics::SetEnabled(value);
		}, analyticsButton->lifetime());
	}
	const auto controller = builder.controller();
	const auto uid = int64_t(session->userId().bare);
	if (AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::VirusTotal)) {
		AddRow(builder, {
			.id = u"authorgram/privacy/virustotal"_q,
			.title = tr::lng_authorgram_vt_title(),
			.onClick = [=] {
				if (controller) {
					AuthorGram::VirusTotal::ShowApiKeyBox(controller);
				}
			},
			.keywords = { u"virustotal"_q, u"scan"_q, u"antivirus"_q },
			.visual = {
				.icon = &st::menuIconSearch,
				.about = tr::lng_authorgram_vt_about,
			},
		});
	}
	if (AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::PrivacyPro)) {
		const auto exifBtn = AddRow(builder, {
			.id = u"authorgram/privacy/exif-scrub"_q,
			.title = tr::lng_authorgram_exif_scrub(),
			.toggled = AuthorGram::PrivacyPrefs::ExifScrubValue(),
			.keywords = { u"exif"_q, u"metadata"_q, u"photo"_q },
			.visual = {
				.icon = &st::menuIconPhoto,
				.about = tr::lng_authorgram_exif_scrub_about,
			},
		});
		if (exifBtn) {
			exifBtn->toggledChanges(
			) | rpl::on_next([](bool value) {
				AuthorGram::PrivacyPrefs::SetExifScrubEnabled(value);
			}, exifBtn->lifetime());
		}
		const auto phishBtn = AddRow(builder, {
			.id = u"authorgram/privacy/phishing-guard"_q,
			.title = tr::lng_authorgram_phishing_guard(),
			.toggled = AuthorGram::PrivacyPrefs::PhishingGuardValue(),
			.keywords = { u"phishing"_q, u"url"_q, u"guard"_q },
			.visual = {
				.icon = &st::menuIconLock,
				.about = tr::lng_authorgram_phishing_guard_about,
			},
		});
		if (phishBtn) {
			phishBtn->toggledChanges(
			) | rpl::on_next([](bool value) {
				AuthorGram::PrivacyPrefs::SetPhishingGuardEnabled(value);
			}, phishBtn->lifetime());
		}
	}
	AddRow(builder, {
		.id = u"authorgram/privacy/unblock-all"_q,
		.title = tr::lng_authorgram_unblock_all(),
		.onClick = [=] {
			if (controller) {
				Admin::ConfirmUnblockAll(controller);
			}
		},
		.keywords = { u"blocked"_q, u"unblock"_q },
		.visual = {
			.icon = &st::menuIconUnblock,
			.about = tr::lng_authorgram_unblock_all_about,
		},
		.st = &st::authorgramSettingsAttentionButtonDescribed,
	});
	AddRow(builder, {
		.id = u"authorgram/privacy/qr-scan"_q,
		.title = tr::lng_authorgram_qr_scan(),
		.onClick = [=] {
			if (controller) {
				Privacy::ShowQrScanner(controller);
			}
		},
		.keywords = { u"QR"_q, u"login"_q, u"scan"_q },
		.visual = {
			.icon = &st::menuIconQrCode,
			.about = tr::lng_authorgram_qr_scan_row_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/privacy/qr-create"_q,
		.title = rpl::single(u"Create QR code"_q),
		.onClick = [=] {
			if (controller) {
				const auto uid = int64_t(controller->session().userId().bare);
				Privacy::ShowQrGenerator(
					controller,
					QString(),
					Ext::CanUseCapability(uid, Ext::Capability::AdvancedQr));
			}
		},
		.keywords = { u"QR"_q, u"create"_q, u"generate"_q },
		.visual = {
			.icon = &st::menuIconQrCode,
		},
	});
	EndSection(builder, tr::lng_authorgram_qr_scan_about);
});

const SectionBuildMethod PrivacySection::kBuild = kMeta.build;

} // namespace

Settings::Type PrivacyId() {
	return PrivacySection::Id();
}

} // namespace AuthorGram
