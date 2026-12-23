#include "authorgram/settings/interface.h"

#include "authorgram/ag_glass_ui.h"
#include "authorgram/core/build_flags.h"
#include "authorgram/interface/global_shortcut.h"

#include "authorgram/interface/options.h"
#include "authorgram/settings/fonts.h"
#include "authorgram/hooks/interface/main_menu.h"
#include "authorgram/interface/app_icon.h"
#include "authorgram/settings/gen/interface_rows.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/quiet_hours.h"
#include "authorgram/settings/restart.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/input_field.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"
#include "styles/style_settings.h"

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class InterfaceSection final : public Page<InterfaceSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_interface();
	}

	static const SectionBuildMethod kBuild;

};

QString RoundnessLabel(int value) {
	return (value
		? QString::number(value) + u"%"_q
		: tr::lng_authorgram_preview_follow(tr::now))
		+ u" · "_q + tr::lng_authorgram_restart_required(tr::now);
}

void RoundnessBox(
		not_null<Ui::GenericBox*> box,
		const Option<int> &option,
		QString title,
		not_null<Window::SessionController*> controller) {
	box->setTitle(std::move(title));
	const auto current = ForDevice().Get(option);
	const auto field = box->addRow(object_ptr<Ui::InputField>(
		box,
		st::defaultInputField,
		tr::lng_authorgram_roundness_hint(),
		current ? QString::number(current) : QString()));
	field->setInputMethodHints(Qt::ImhDigitsOnly);
	box->setFocusCallback([=] { field->setFocusFast(); });
	const auto submit = [=] {
		const auto text = field->getLastText().trimmed();
		auto valid = false;
		const auto value = text.isEmpty() ? 0 : text.toInt(&valid);
		if ((!text.isEmpty() && !valid)
			|| (value != 0 && (value < 10 || value > 100))) {
			field->showError();
			return;
		}
		if (value != current) {
			Expects(ForDevice().Set(option, value));
			ShowRestartPrompt(controller);
		}
		box->closeBox();
	};
	field->submits(
	) | rpl::on_next([=](auto) { submit(); }, field->lifetime());
	box->addButton(tr::lng_settings_save(), submit);
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

void AddRoundness(
		SectionBuilder &builder,
		const Option<int> &option,
		rpl::producer<QString> title,
		QString id,
		QStringList keywords,
		RowVisual visual) {
	const auto controller = builder.controller();
	AddRow(builder, {
		.id = std::move(id),
		.title = std::move(title),
		.label = ForDevice().Value(option) | rpl::map(RoundnessLabel),
		.onClick = [=] {
			controller->show(Box([=](not_null<Ui::GenericBox*> box) {
				RoundnessBox(box, option, (option.key == Interface::kBubbleRoundness.key)
					? tr::lng_authorgram_bubble_roundness(tr::now)
					: tr::lng_authorgram_avatar_roundness(tr::now), controller);
			}));
		},
		.keywords = std::move(keywords),
		.visual = std::move(visual),
	});
}

QString DelayLabel(int milliseconds) {
	return milliseconds
		? QString::number(milliseconds / 1000.0)
			+ tr::lng_authorgram_seconds_suffix(tr::now)
		: tr::lng_authorgram_preview_follow(tr::now);
}

void DelayBox(
		not_null<Ui::GenericBox*> box,
		const Option<int> &option,
		QString title) {
	box->setTitle(std::move(title));
	const auto group = std::make_shared<Ui::RadiobuttonGroup>(
		ForDevice().Get(option));
	for (const auto value : { 0, 500, 1000, 2000, 5000, 10000, 30000, 60000 }) {
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, group, value, DelayLabel(value), st::settingsSendType),
			st::settingsSendTypePadding);
	}
	group->setChangedCallback([=](int value) {
		Expects(ForDevice().Set(option, value));
		box->closeBox();
	});
}

void AddDelay(
		SectionBuilder &builder,
		const Option<int> &option,
		rpl::producer<QString> title,
		QString id,
		RowVisual visual) {
	const auto controller = builder.controller();
	AddRow(builder, {
		.id = std::move(id),
		.title = std::move(title),
		.label = ForDevice().Value(option) | rpl::map(DelayLabel),
		.onClick = [=] {
			controller->show(Box([=](not_null<Ui::GenericBox*> box) {
				DelayBox(box, option, option.key == Interface::kNotificationDelay.key
					? tr::lng_authorgram_notification_delay(tr::now)
					: tr::lng_authorgram_other_device_notification_delay(tr::now));
			}));
		},
		.keywords = { u"notification"_q, u"delay"_q },
		.visual = std::move(visual),
	});
}

const auto kMeta = BuildHelper({
	.id = InterfaceSection::Id(),
	.parentId = HomeId(),
	.title = Interface::kSubpageTitle,
	.icon = Interface::kSubpageIcon,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();
	Interface::AddLayout(builder, {
		.bubbleRoundness = [&] {
			const auto session = builder.session();
			const auto uid = int64_t(session->userId().bare);
			AddRow(builder, {
				.id = u"authorgram/interface/modern-glass"_q,
				.title = tr::lng_authorgram_glass_title(),
				.label = rpl::single(rpl::empty_value{}) | rpl::then(
					Interface::ModernGlassChanges()
				) | rpl::map([uid](rpl::empty_value) {
					if (!Interface::IsModernGlassAllowed(uid)) {
						return tr::lng_authorgram_support_col_pro(tr::now);
					}
					return Interface::LoadModernGlassConfig().enabled
						? tr::lng_authorgram_glass_on(tr::now)
						: tr::lng_authorgram_config_off(tr::now);
				}),
				.onClick = [=] {
					if (controller) {
						Interface::ShowModernGlassBox(controller);
					}
				},
				.keywords = { u"glass"_q, u"blur"_q, u"web"_q, u"modern"_q },
				.visual = {
					.icon = &st::menuIconPalette,
					.about = tr::lng_authorgram_glass_row_about,
				},
			});
			AddRoundness(builder, Interface::kBubbleRoundness,
				tr::lng_authorgram_bubble_roundness(),
				u"authorgram/interface/bubble-roundness"_q,
				{ u"bubble"_q, u"roundness"_q },
				{
					.icon = &st::menuIconChatDiscuss,
					.about = tr::lng_authorgram_bubble_roundness_about,
				});
		},
		.avatarRoundness = [&] {
			AddRoundness(builder, Interface::kAvatarRoundness,
				tr::lng_authorgram_avatar_roundness(),
				u"authorgram/interface/avatar-roundness"_q,
				{ u"avatar"_q, u"roundness"_q },
				{
					.icon = &st::menuIconUniqueProfile,
					.about = tr::lng_authorgram_avatar_roundness_about,
				});
		},
		.uniformAvatarShapes = [&] {
			const auto button = AddRow(builder, {
				.id = u"authorgram/interface/uniform-avatars"_q,
				.title = tr::lng_authorgram_uniform_avatar_shapes(),
				.label = rpl::single(tr::lng_authorgram_restart_required(tr::now)),
				.toggled = ForDevice().Value(Interface::kUniformAvatarShapes),
				.keywords = { u"forum"_q, u"channel"_q, u"avatar"_q },
				.shown = ForDevice().Value(Interface::kAvatarRoundness)
					| rpl::map([](int value) { return value != 0; }),
				.visual = {
					.icon = &st::menuIconTopics,
					.about = tr::lng_authorgram_uniform_avatar_shapes_about,
				},
			});
			if (button) {
				button->toggledChanges(
				) | rpl::on_next([=](bool value) {
					Expects(ForDevice().Set(Interface::kUniformAvatarShapes, value));
					ShowRestartPrompt(controller);
				}, button->lifetime());
			}
		},
		.monospaceFont = [&] { AddMonospaceFont(builder); },
		.mainMenu = [&] {
			AddRow(builder, {
				.id = u"authorgram/interface/main-menu"_q,
				.title = tr::lng_authorgram_main_menu(),
				.onClick = [=] { controller->show(Box(Interface::MainMenuBox)); },
				.keywords = { u"menu"_q, u"order"_q, u"visibility"_q },
				.visual = {
					.icon = &st::menuIconReorder,
					.about = tr::lng_authorgram_main_menu_row_about,
				},
			});
			AddRow(builder, {
				.id = u"authorgram/interface/app-icon"_q,
				.title = tr::lng_authorgram_app_icon(),
				.label = Interface::CustomAppIconValue(
				) | rpl::map([](bool custom) {
					return custom
						? tr::lng_authorgram_app_icon_custom(tr::now)
						: tr::lng_authorgram_app_icon_default(tr::now);
				}),
				.onClick = [=] { controller->show(Box(Interface::AppIconBox)); },
				.keywords = { u"icon"_q, u"dock"_q, u"taskbar"_q },
				.visual = {
					.icon = &st::menuIconAuthorGram,
					.about = tr::lng_authorgram_app_icon_row_about,
				},
			});
		},
		.notificationDelay = [&] {
			AddDelay(builder, Interface::kNotificationDelay,
				tr::lng_authorgram_notification_delay(),
				u"authorgram/interface/notification-delay"_q,
				{
					.icon = &st::menuIconHourglass,
					.about = tr::lng_authorgram_notification_delay_about,
				});
		},
		.otherDeviceNotificationDelay = [&] {
			AddDelay(builder, Interface::kOtherDeviceNotificationDelay,
				tr::lng_authorgram_other_device_notification_delay(),
				u"authorgram/interface/other-device-notification-delay"_q,
				{
					.icon = &st::menuIconDevices,
					.about = tr::lng_authorgram_other_device_notification_delay_about,
				});
		},
		.quietHours = [&] { Interface::AddQuietHours(builder); },
		.globalShortcut = [&] {
			AddRow(builder, {
				.id = u"authorgram/interface/global-shortcut"_q,
				.title = tr::lng_authorgram_global_shortcut(),
				.label = ForDevice().Value(
					Interface::kGlobalShortcut
				) | rpl::map([](const QByteArray &value) {
					return value.isEmpty()
						? tr::lng_authorgram_config_off(tr::now)
						: tr::lng_authorgram_global_shortcut_set(tr::now);
				}),
				.onClick = [=] {
					controller->show(Box(Interface::GlobalShortcutBox));
				},
				.keywords = { u"hotkey"_q, u"shortcut"_q, u"global"_q },
				.visual = {
					.icon = &st::menuIconShortcut,
					.about = tr::lng_authorgram_global_shortcut_row_about,
				},
			});
		},
		.checkUpdates = [&] {
			if (kSystemPackage) {
				return;
			}
			AddToggle(builder, {
				.option = &Interface::kCheckUpdates,
				.title = tr::lng_authorgram_check_updates,
				.id = u"authorgram/interface/check-updates"_q,
				.keywords = { u"updates"_q, u"GitHub"_q, u"version"_q },
				.icon = &st::menuIconDownload,
				.about = tr::lng_authorgram_check_updates_about,
			});
		},
	});
});

const SectionBuildMethod InterfaceSection::kBuild = kMeta.build;

} // namespace

Settings::Type InterfaceId() {
	return InterfaceSection::Id();
}

} // namespace AuthorGram
