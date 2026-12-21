// Generated from proto/authorgram/settings/v1/services.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/codec.h"

namespace AuthorGram::ServiceSettings {

[[nodiscard]] bool ValidServicesBytes(const QByteArray &value);
[[nodiscard]] bool ValidSendTranslationsBytes(const QByteArray &value);
[[nodiscard]] bool ValidProxyNotes(const QByteArray &value);

inline const auto kServicesConfig = Option<QByteArray>{
	"authorgram.services",
	Scope::Device,
	QByteArray(),
	Category::Services,
	"lng_authorgram_services",
	0,
	&ValidServicesBytes };
inline constexpr auto kPreferSystemAi = Option<bool>{
	"authorgram.preferSystemAi",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_system_ai",
	static_cast<unsigned>(Flag::RefreshComposeButtons) };
inline constexpr auto kTranslationContext = Option<bool>{
	"authorgram.translationContext",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_translation_context",
	0 };
inline constexpr auto kChatTranslationWithoutPremium = Option<bool>{
	"authorgram.chatTranslationWithoutPremium",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_chat_translation",
	0 };
inline constexpr auto kAutoTranslateChats = Option<bool>{
	"authorgram.autoTranslateChats",
	Scope::Account,
	false,
	Category::Services,
	"lng_authorgram_auto_translate_chats",
	0 };
inline const auto kSendTranslations = Option<QByteArray>{
	"authorgram.sendTranslations",
	Scope::Account,
	QByteArray(),
	Category::Services,
	"lng_authorgram_send_translation",
	0,
	&ValidSendTranslationsBytes };
inline constexpr auto kInstantViewTranslation = Option<bool>{
	"authorgram.instantViewTranslation",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_instant_view_translation",
	0 };
inline constexpr auto kAutoTranscribe = Option<int>{
	"authorgram.autoTranscribe",
	Scope::Account,
	0,
	Category::Services,
	"lng_authorgram_auto_transcribe",
	0,
	[](const int &value) {
		return (value == 0)
			|| ((value >= 0) && (value <= 2));
	} };
inline const auto kProxySubscription = Option<QString>{
	"authorgram.proxySubscription",
	Scope::Device,
	QString(),
	Category::Services,
	"lng_authorgram_proxy_subscription",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 2048) && (Codec::Matches(value, QString::fromUtf8("^(https://[^\\s]+)?$"))));
	} };
inline const auto kProxyNotes = Option<QByteArray>{
	"authorgram.proxyNotes",
	Scope::Device,
	QByteArray(),
	Category::Services,
	"lng_authorgram_proxy_notes",
	0,
	&ValidProxyNotes };
inline constexpr auto kPauseProxyOnVpn = Option<bool>{
	"authorgram.pauseProxyOnVpn",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_proxy_vpn",
	0 };
inline const auto kCustomDoh = Option<QString>{
	"authorgram.customDoh",
	Scope::Device,
	QString(),
	Category::Services,
	"lng_authorgram_custom_doh",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 253) && (Codec::Matches(value, QString::fromUtf8("^(([A-Za-z0-9]([A-Za-z0-9-]{0,61}[A-Za-z0-9])?\\.)+[A-Za-z]{2,63})?$"))));
	} };
inline constexpr auto kSystemDns = Option<bool>{
	"authorgram.systemDns",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_system_dns",
	0 };
inline constexpr auto kFasterTransfers = Option<bool>{
	"authorgram.fasterTransfers",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_faster_transfers",
	0 };
inline constexpr auto kAndroidWebApps = Option<bool>{
	"authorgram.androidWebApps",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_android_web_apps",
	0 };
inline constexpr auto kProxyPausedByVpn = Option<bool>{
	"authorgram.proxyPausedByVpn",
	Scope::Device,
	false,
	Category::Services,
	"lng_authorgram_proxy_vpn",
	static_cast<unsigned>(Flag::Hidden) };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kServicesConfig));
	Expects(registry.Add(kPreferSystemAi));
	Expects(registry.Add(kTranslationContext));
	Expects(registry.Add(kChatTranslationWithoutPremium));
	Expects(registry.Add(kAutoTranslateChats));
	Expects(registry.Add(kSendTranslations));
	Expects(registry.Add(kInstantViewTranslation));
	Expects(registry.Add(kAutoTranscribe));
	Expects(registry.Add(kProxySubscription));
	Expects(registry.Add(kProxyNotes));
	Expects(registry.Add(kPauseProxyOnVpn));
	Expects(registry.Add(kCustomDoh));
	Expects(registry.Add(kSystemDns));
	Expects(registry.Add(kFasterTransfers));
	Expects(registry.Add(kAndroidWebApps));
	Expects(registry.Add(kProxyPausedByVpn));
}

} // namespace AuthorGram::ServiceSettings
