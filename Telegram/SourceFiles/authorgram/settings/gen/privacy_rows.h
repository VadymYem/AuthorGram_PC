// Generated from proto/authorgram/settings/v1/privacy.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "base/basic_types.h"
#include "lang/lang_keys.h"
#include "authorgram/schema/gen/settings/privacy.h"
#include "authorgram/settings/rows.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"

#include <array>

namespace AuthorGram::Privacy {

inline const auto kToggleRows = std::array<ToggleRow, 16>{ {
	{
		.option = &kDemoMode,
		.title = tr::lng_authorgram_demo_mode,
		.id = u"authorgram/privacy/demo-mode"_q,
		.keywords = { u"presentation"_q, u"capture"_q },
		.icon = &st::menuIconSpoiler,
		.tile = &st::settingsIconBg4,
		.about = tr::lng_authorgram_demo_mode_about,
	},
	{
		.option = &kAutoDemoMode,
		.title = tr::lng_authorgram_auto_demo_mode,
		.id = u"authorgram/privacy/auto-demo-mode"_q,
		.keywords = { u"presentation"_q, u"OBS"_q, u"recording"_q, u"streaming"_q },
		.icon = &st::menuIconStartStreamWith,
		.tile = &st::settingsIconBg4,
		.about = tr::lng_authorgram_auto_demo_mode_about,
	},
	{
		.option = &kLockSettings,
		.title = tr::lng_authorgram_lock_settings,
		.id = u"authorgram/privacy/lock-settings"_q,
		.keywords = { u"lock"_q, u"passcode"_q, u"settings"_q },
		.icon = &st::menuIcon2SV,
		.tile = &st::settingsIconBg4,
		.about = tr::lng_authorgram_lock_settings_about,
	},
	{
		.option = &kShowProfileDc,
		.title = tr::lng_authorgram_show_profile_dc,
		.id = u"authorgram/privacy/show-profile-dc"_q,
		.keywords = { u"profile"_q, u"DC"_q },
		.icon = &st::menuIconStorage,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_show_profile_dc_about,
	},
	{
		.option = &kShowRegistrationDate,
		.title = tr::lng_authorgram_show_registration_date,
		.id = u"authorgram/privacy/show-registration-date"_q,
		.keywords = { u"profile"_q, u"registration"_q, u"account age"_q },
		.icon = &st::menuIconSchedule,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_show_registration_date_about,
	},
	{
		.option = &kShowContactStatus,
		.title = tr::lng_authorgram_show_contact_status,
		.id = u"authorgram/privacy/show-contact-status"_q,
		.keywords = { u"profile"_q, u"contact"_q, u"mutual contact"_q },
		.icon = &st::menuIconInvite,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_show_contact_status_about,
	},
	{
		.option = &kShowSessionDetails,
		.title = tr::lng_authorgram_show_session_details,
		.id = u"authorgram/privacy/show-session-details"_q,
		.keywords = { u"sessions"_q, u"devices"_q, u"API ID"_q, u"login"_q },
		.icon = &st::menuIconDevices,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_show_session_details_about,
	},
	{
		.option = &kLocalNames,
		.title = tr::lng_authorgram_local_names,
		.id = u"authorgram/privacy/local-names"_q,
		.keywords = { u"local name"_q, u"alias"_q, u"rename"_q, u"nickname"_q },
		.icon = &st::menuIconTagRename,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_local_names_about,
	},
	{
		.option = &kHideProfileGifts,
		.title = tr::lng_authorgram_hide_profile_gifts,
		.id = u"authorgram/privacy/hide-profile-gifts"_q,
		.keywords = { u"profile"_q, u"gifts"_q },
		.icon = &st::menuIconGiftPremium,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_hide_profile_gifts_about,
	},
	{
		.option = &kHideReadTime,
		.title = tr::lng_authorgram_hide_read_time,
		.id = u"authorgram/privacy/hide-read-time"_q,
		.keywords = { u"read"_q, u"time"_q },
		.icon = &st::menuIconMarkRead,
		.tile = &st::settingsIconBg5,
		.about = tr::lng_authorgram_hide_read_time_about,
	},
	{
		.option = &kHideSharePhonePrompt,
		.title = tr::lng_authorgram_hide_share_phone_prompt,
		.id = u"authorgram/privacy/hide-share-phone-prompt"_q,
		.keywords = { u"share"_q, u"phone"_q },
		.icon = &st::menuIconPhone,
		.tile = &st::settingsIconBg5,
		.about = tr::lng_authorgram_hide_share_phone_prompt_about,
	},
	{
		.option = &kHideCreateTodo,
		.title = tr::lng_authorgram_hide_create_todo,
		.id = u"authorgram/privacy/hide-create-todo"_q,
		.keywords = { u"todo"_q, u"list"_q },
		.icon = &st::menuIconCreateTodoList,
		.tile = &st::settingsIconBg5,
		.about = tr::lng_authorgram_hide_create_todo_about,
	},
	{
		.option = &kSaveProtectedContent,
		.title = tr::lng_authorgram_save_protected_content,
		.id = u"authorgram/privacy/save-protected-content"_q,
		.keywords = { u"protected"_q, u"save"_q, u"copy"_q, u"noforwards"_q },
		.icon = &st::menuIconSaveImage,
		.tile = &st::settingsIconBg5,
		.about = tr::lng_authorgram_save_protected_content_about,
	},
	{
		.option = &kHiddenChatsEnabled,
		.title = tr::lng_authorgram_hidden_chats_enabled,
		.id = u"authorgram/privacy/hidden-chats-enabled"_q,
		.keywords = {  },
		.icon = &st::menuIconArchive,
		.tile = &st::settingsIconBg3,
		.about = tr::lng_authorgram_hidden_chats_enabled_about,
	},
	{
		.option = &kHiddenAccountsEnabled,
		.title = tr::lng_authorgram_hidden_accounts_enabled,
		.id = u"authorgram/privacy/hidden-accounts-enabled"_q,
		.keywords = {  },
		.icon = &st::menuIconLock,
		.tile = &st::settingsIconBg3,
		.about = tr::lng_authorgram_hidden_accounts_enabled_about,
	},
	{
		.option = &kAccountNetworkControls,
		.title = tr::lng_authorgram_account_network_controls,
		.id = u"authorgram/privacy/account-network-controls"_q,
		.keywords = {  },
		.icon = &st::menuIconNetwork,
		.tile = &st::settingsIconBg3,
		.about = tr::lng_authorgram_account_network_controls_about,
	},
} };

inline void AddLayout(
		::Settings::Builder::SectionBuilder &builder) {
	AddSection(builder, {
		u"authorgram/privacy/screen"_q,
		tr::lng_authorgram_section_screen,
		{ u"streamer"_q, u"screen"_q, u"lock"_q },
	});
	AddToggle(builder, kToggleRows[0]);
	AddNote(builder, tr::lng_authorgram_demo_mode_note);
	AddToggle(builder, kToggleRows[1]);
	AddNote(builder, tr::lng_authorgram_auto_demo_mode_note);
	AddToggle(builder, kToggleRows[2]);
	EndSection(builder, tr::lng_authorgram_lock_settings_note);
	AddSection(builder, {
		u"authorgram/privacy/profiles"_q,
		tr::lng_authorgram_section_profiles,
		{ u"profile"_q, u"ID"_q },
	});
	AddChoice(builder, {
		.option = &kProfileIdFormat,
		.title = tr::lng_authorgram_profile_id_format,
		.id = u"authorgram/privacy/profile-id-format"_q,
		.keywords = { u"profile"_q, u"ID"_q },
		.values = { 0, 1, 2 },
		.labels = { tr::lng_authorgram_id_off, tr::lng_authorgram_id_bot_api, tr::lng_authorgram_id_raw },
		.icon = &st::menuIconPersonal,
		.tile = &st::settingsIconBg2,
		.about = tr::lng_authorgram_profile_id_format_about,
	});
	AddToggle(builder, kToggleRows[3]);
	AddToggle(builder, kToggleRows[4]);
	AddNote(builder, tr::lng_authorgram_registration_date_note);
	AddToggle(builder, kToggleRows[5]);
	AddNote(builder, tr::lng_authorgram_contact_status_note);
	AddToggle(builder, kToggleRows[6]);
	AddNote(builder, tr::lng_authorgram_session_details_note);
	AddToggle(builder, kToggleRows[7]);
	AddNote(builder, tr::lng_authorgram_local_names_note);
	AddToggle(builder, kToggleRows[8]);
	EndSection(builder);
	AddSection(builder, {
		u"authorgram/privacy/prompts"_q,
		tr::lng_authorgram_section_prompts,
		{ u"prompt"_q, u"protected"_q },
	});
	AddToggle(builder, kToggleRows[9]);
	AddToggle(builder, kToggleRows[10]);
	AddToggle(builder, kToggleRows[11]);
	AddToggle(builder, kToggleRows[12]);
	EndSection(builder, tr::lng_authorgram_save_protected_content_note);
	AddSection(builder, {
		u"authorgram/privacy/hidden"_q,
		tr::lng_authorgram_hidden_chats,
		{  },
	});
	AddToggle(builder, kToggleRows[13]);
	AddToggle(builder, kToggleRows[14]);
	AddToggle(builder, kToggleRows[15]);
	EndSection(builder);
}

inline constexpr auto kSubpageTitle = &tr::lng_authorgram_privacy;
inline constexpr auto kSubpageAbout = &tr::lng_authorgram_page_privacy_about;
inline const auto kSubpageIcon = &st::menuIconLock;
inline const auto kSubpageTile = &st::settingsIconBg4;

inline void AddSubpageButton(
		::Settings::Builder::SectionBuilder &builder,
		::Settings::Type section) {
	AddPageButton(builder, {
		.title = (*kSubpageTitle)(),
		.section = section,
		.icon = kSubpageIcon,
		.tile = kSubpageTile,
		.keywords = { u"privacy"_q, u"phone"_q },
		.about = *kSubpageAbout,
	});
}

} // namespace AuthorGram::Privacy
