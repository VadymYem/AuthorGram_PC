// Generated from proto/authorgram/settings/v1/privacy.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/privacy.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/privacy.h"

namespace AuthorGram::Hooks::Privacy {

bool DemoMode() {
	return ForDevice().Get(AuthorGram::Privacy::kDemoMode);
}

rpl::producer<bool> DemoModeValue() {
	return ForDevice().Value(AuthorGram::Privacy::kDemoMode);
}

bool AutoDemoMode() {
	return ForDevice().Get(AuthorGram::Privacy::kAutoDemoMode);
}

rpl::producer<bool> AutoDemoModeValue() {
	return ForDevice().Value(AuthorGram::Privacy::kAutoDemoMode);
}

bool LockSettings() {
	return ForDevice().Get(AuthorGram::Privacy::kLockSettings);
}

rpl::producer<bool> LockSettingsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kLockSettings);
}

int ProfileIdFormat() {
	return ForDevice().Get(AuthorGram::Privacy::kProfileIdFormat);
}

rpl::producer<int> ProfileIdFormatValue() {
	return ForDevice().Value(AuthorGram::Privacy::kProfileIdFormat);
}

bool ShowProfileDc() {
	return ForDevice().Get(AuthorGram::Privacy::kShowProfileDc);
}

rpl::producer<bool> ShowProfileDcValue() {
	return ForDevice().Value(AuthorGram::Privacy::kShowProfileDc);
}

bool ShowRegistrationDate() {
	return ForDevice().Get(AuthorGram::Privacy::kShowRegistrationDate);
}

rpl::producer<bool> ShowRegistrationDateValue() {
	return ForDevice().Value(AuthorGram::Privacy::kShowRegistrationDate);
}

bool ShowContactStatus() {
	return ForDevice().Get(AuthorGram::Privacy::kShowContactStatus);
}

rpl::producer<bool> ShowContactStatusValue() {
	return ForDevice().Value(AuthorGram::Privacy::kShowContactStatus);
}

bool ShowSessionDetails() {
	return ForDevice().Get(AuthorGram::Privacy::kShowSessionDetails);
}

rpl::producer<bool> ShowSessionDetailsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kShowSessionDetails);
}

bool LocalNames() {
	return ForDevice().Get(AuthorGram::Privacy::kLocalNames);
}

rpl::producer<bool> LocalNamesValue() {
	return ForDevice().Value(AuthorGram::Privacy::kLocalNames);
}

bool HideProfileGifts() {
	return ForDevice().Get(AuthorGram::Privacy::kHideProfileGifts);
}

rpl::producer<bool> HideProfileGiftsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHideProfileGifts);
}

bool HideReadTime() {
	return ForDevice().Get(AuthorGram::Privacy::kHideReadTime);
}

rpl::producer<bool> HideReadTimeValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHideReadTime);
}

bool HideSharePhonePrompt() {
	return ForDevice().Get(AuthorGram::Privacy::kHideSharePhonePrompt);
}

rpl::producer<bool> HideSharePhonePromptValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHideSharePhonePrompt);
}

bool HideCreateTodo() {
	return ForDevice().Get(AuthorGram::Privacy::kHideCreateTodo);
}

rpl::producer<bool> HideCreateTodoValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHideCreateTodo);
}

bool SaveProtectedContent() {
	return ForDevice().Get(AuthorGram::Privacy::kSaveProtectedContent);
}

rpl::producer<bool> SaveProtectedContentValue() {
	return ForDevice().Value(AuthorGram::Privacy::kSaveProtectedContent);
}

bool AutoBackupExports() {
	return ForDevice().Get(AuthorGram::Privacy::kAutoBackupExports);
}

rpl::producer<bool> AutoBackupExportsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kAutoBackupExports);
}

bool HiddenChatsEnabled() {
	return ForDevice().Get(AuthorGram::Privacy::kHiddenChatsEnabled);
}

rpl::producer<bool> HiddenChatsEnabledValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHiddenChatsEnabled);
}

QString HiddenChatIds(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::Privacy::kHiddenChatIds);
}

rpl::producer<QString> HiddenChatIdsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::Privacy::kHiddenChatIds);
}

bool HiddenAccountsEnabled() {
	return ForDevice().Get(AuthorGram::Privacy::kHiddenAccountsEnabled);
}

rpl::producer<bool> HiddenAccountsEnabledValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHiddenAccountsEnabled);
}

QString HiddenAccountIds() {
	return ForDevice().Get(AuthorGram::Privacy::kHiddenAccountIds);
}

rpl::producer<QString> HiddenAccountIdsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kHiddenAccountIds);
}

bool AccountNetworkControls() {
	return ForDevice().Get(AuthorGram::Privacy::kAccountNetworkControls);
}

rpl::producer<bool> AccountNetworkControlsValue() {
	return ForDevice().Value(AuthorGram::Privacy::kAccountNetworkControls);
}

} // namespace AuthorGram::Hooks::Privacy
