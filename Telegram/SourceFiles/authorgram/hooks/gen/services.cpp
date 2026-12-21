// Generated from proto/authorgram/settings/v1/services.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/services.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/services.h"

namespace AuthorGram::Hooks::ServiceSettings {

QByteArray ServicesConfig() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kServicesConfig);
}

rpl::producer<QByteArray> ServicesConfigValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kServicesConfig);
}

bool PreferSystemAi() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kPreferSystemAi);
}

rpl::producer<bool> PreferSystemAiValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kPreferSystemAi);
}

bool TranslationContext() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kTranslationContext);
}

rpl::producer<bool> TranslationContextValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kTranslationContext);
}

bool ChatTranslationWithoutPremium() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kChatTranslationWithoutPremium);
}

rpl::producer<bool> ChatTranslationWithoutPremiumValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kChatTranslationWithoutPremium);
}

bool AutoTranslateChats(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::ServiceSettings::kAutoTranslateChats);
}

rpl::producer<bool> AutoTranslateChatsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::ServiceSettings::kAutoTranslateChats);
}

QByteArray SendTranslations(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::ServiceSettings::kSendTranslations);
}

rpl::producer<QByteArray> SendTranslationsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::ServiceSettings::kSendTranslations);
}

bool InstantViewTranslation() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kInstantViewTranslation);
}

rpl::producer<bool> InstantViewTranslationValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kInstantViewTranslation);
}

int AutoTranscribe(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(AuthorGram::ServiceSettings::kAutoTranscribe);
}

rpl::producer<int> AutoTranscribeValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(AuthorGram::ServiceSettings::kAutoTranscribe);
}

QString ProxySubscription() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kProxySubscription);
}

rpl::producer<QString> ProxySubscriptionValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kProxySubscription);
}

QByteArray ProxyNotes() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kProxyNotes);
}

rpl::producer<QByteArray> ProxyNotesValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kProxyNotes);
}

bool PauseProxyOnVpn() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kPauseProxyOnVpn);
}

rpl::producer<bool> PauseProxyOnVpnValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kPauseProxyOnVpn);
}

QString CustomDoh() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kCustomDoh);
}

rpl::producer<QString> CustomDohValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kCustomDoh);
}

bool SystemDns() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kSystemDns);
}

rpl::producer<bool> SystemDnsValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kSystemDns);
}

bool FasterTransfers() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kFasterTransfers);
}

rpl::producer<bool> FasterTransfersValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kFasterTransfers);
}

bool AndroidWebApps() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kAndroidWebApps);
}

rpl::producer<bool> AndroidWebAppsValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kAndroidWebApps);
}

bool ProxyPausedByVpn() {
	return ForDevice().Get(AuthorGram::ServiceSettings::kProxyPausedByVpn);
}

rpl::producer<bool> ProxyPausedByVpnValue() {
	return ForDevice().Value(AuthorGram::ServiceSettings::kProxyPausedByVpn);
}

} // namespace AuthorGram::Hooks::ServiceSettings
