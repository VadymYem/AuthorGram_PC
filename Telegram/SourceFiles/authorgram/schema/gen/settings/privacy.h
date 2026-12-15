// Generated from proto/authorgram/settings/v1/privacy.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Privacy {

inline constexpr auto kDemoMode = Option<bool>{
	"authorgram.demoMode",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_demo_mode",
	0 };
inline constexpr auto kAutoDemoMode = Option<bool>{
	"authorgram.autoDemoMode",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_auto_demo_mode",
	0 };
inline constexpr auto kLockSettings = Option<bool>{
	"authorgram.lockSettings",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_lock_settings",
	0 };
inline constexpr auto kProfileIdFormat = Option<int>{
	"authorgram.profileIdFormat",
	Scope::Device,
	0,
	Category::Privacy,
	"lng_authorgram_profile_id_format",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline constexpr auto kShowProfileDc = Option<bool>{
	"authorgram.showProfileDc",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_show_profile_dc",
	0 };
inline constexpr auto kShowRegistrationDate = Option<bool>{
	"authorgram.showRegistrationDate",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_show_registration_date",
	0 };
inline constexpr auto kShowContactStatus = Option<bool>{
	"authorgram.showContactStatus",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_show_contact_status",
	0 };
inline constexpr auto kShowSessionDetails = Option<bool>{
	"authorgram.showSessionDetails",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_show_session_details",
	0 };
inline constexpr auto kLocalNames = Option<bool>{
	"authorgram.localNames",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_local_names",
	0 };
inline constexpr auto kHideProfileGifts = Option<bool>{
	"authorgram.hideProfileGifts",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hide_profile_gifts",
	0 };
inline constexpr auto kHideReadTime = Option<bool>{
	"authorgram.hideReadTime",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hide_read_time",
	0 };
inline constexpr auto kHideSharePhonePrompt = Option<bool>{
	"authorgram.hideSharePhonePrompt",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hide_share_phone_prompt",
	0 };
inline constexpr auto kHideCreateTodo = Option<bool>{
	"authorgram.hideCreateTodo",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hide_create_todo",
	0 };
inline constexpr auto kSaveProtectedContent = Option<bool>{
	"authorgram.saveProtectedContent",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_save_protected_content",
	0 };
inline constexpr auto kAutoBackupExports = Option<bool>{
	"authorgram.autoBackupExports",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_auto_backup_exports",
	static_cast<unsigned>(Flag::Hidden) };
inline constexpr auto kHiddenChatsEnabled = Option<bool>{
	"authorgram.hiddenChatsEnabled",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hidden_chats_enabled",
	0 };
inline const auto kHiddenChatIds = Option<QString>{
	"authorgram.hiddenChatIds",
	Scope::Account,
	QString(),
	Category::Privacy,
	"lng_authorgram_hidden_chats",
	static_cast<unsigned>(Flag::Hidden),
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 24000));
	} };
inline constexpr auto kHiddenAccountsEnabled = Option<bool>{
	"authorgram.hiddenAccountsEnabled",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_hidden_accounts_enabled",
	0 };
inline const auto kHiddenAccountIds = Option<QString>{
	"authorgram.hiddenAccountIds",
	Scope::Device,
	QString(),
	Category::Privacy,
	"lng_authorgram_hidden_account_ids",
	static_cast<unsigned>(Flag::Hidden),
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 24000));
	} };
inline constexpr auto kAccountNetworkControls = Option<bool>{
	"authorgram.accountNetworkControls",
	Scope::Device,
	false,
	Category::Privacy,
	"lng_authorgram_account_network_controls",
	0 };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kDemoMode));
	Expects(registry.Add(kAutoDemoMode));
	Expects(registry.Add(kLockSettings));
	Expects(registry.Add(kProfileIdFormat));
	Expects(registry.Add(kShowProfileDc));
	Expects(registry.Add(kShowRegistrationDate));
	Expects(registry.Add(kShowContactStatus));
	Expects(registry.Add(kShowSessionDetails));
	Expects(registry.Add(kLocalNames));
	Expects(registry.Add(kHideProfileGifts));
	Expects(registry.Add(kHideReadTime));
	Expects(registry.Add(kHideSharePhonePrompt));
	Expects(registry.Add(kHideCreateTodo));
	Expects(registry.Add(kSaveProtectedContent));
	Expects(registry.Add(kAutoBackupExports));
	Expects(registry.Add(kHiddenChatsEnabled));
	Expects(registry.Add(kHiddenChatIds));
	Expects(registry.Add(kHiddenAccountsEnabled));
	Expects(registry.Add(kHiddenAccountIds));
	Expects(registry.Add(kAccountNetworkControls));
}

} // namespace AuthorGram::Privacy
