#include "authorgram/settings/ayu_migration.h"

#include "base/basic_types.h"
#include "authorgram/core/exchange.h"
#include "authorgram/tests/full_registry.h"
#include "authorgram/tests/memory_prefs.h"
#include "authorgram/tests/require.h"

#include <doctest/doctest.h>
#include <QtCore/QJsonDocument>

namespace {

using namespace AuthorGram;

[[nodiscard]] QJsonObject Parse(const QByteArray &bytes) {
	return QJsonDocument::fromJson(bytes).object();
}

TEST_CASE("AyuSettingsImportThroughExchange") {
	const auto source = Parse(R"json({
		"disableAds": true,
		"disableStories": true,
		"showAttachButtonInMessageField": false,
		"showPeerId": 2,
		"monoFont": "Menlo",
		"shadowBanIds": [12345678901],
		"translationProvider": 1
	})json");
	const auto migrated = MigrateAyuSettings(source, 12345678901);
	Require(!migrated.settings.isEmpty(), "Ayu settings were not converted");
	Require(migrated.skippedKeys == QStringList{
		u"shadowBanIds"_q, u"translationProvider"_q,
	}, "unsupported keys were not reported");
	Require(!migrated.settings.contains("12345678901"),
		"source account IDs leaked into the settings backup");

	auto devicePrefs = Tests::MemoryPrefs();
	auto accountPrefs = Tests::MemoryPrefs();
	auto device = Options(devicePrefs);
	auto account = Options(accountPrefs, Scope::Account);
	const auto registry = Tests::FullRegistry();
	const auto plan = Exchange::PlanImport(
		device, &account, registry, migrated.settings);
	Require(plan.error.isEmpty() && plan.skippedKeys.isEmpty(),
		"converted options must be transferable");
	Require(Exchange::Apply(device, &account, registry, plan).applied,
		"converted options must apply through the normal exchange");
	Require(device.Get(Chats::kHideSponsoredMessages)
		&& device.Get(Chats::kHideStories)
		&& device.Get(Compose::kHideAttachButton)
		&& device.Get(Privacy::kProfileIdFormat) == 1
		&& device.Get(Interface::kMonospaceFont) == u"Menlo"_q,
		"device preferences failed to migrate");
}

TEST_CASE("AyuSettingsImportRejectsInvalidValues") {
	for (const auto &invalid : {
			R"({"disableAds":true,"hideFastShare":"false"})",
			R"({"disableAds":true,"showPeerId":1.5})",
			R"({"disableAds":true,"monoFont":"Family\nName"})",
		}) {
		Require(MigrateAyuSettings(Parse(invalid), 42).settings.isEmpty(),
			"malformed supported values must not be partially imported");
	}
	Require(MigrateAyuSettings(Parse(R"({"unrelated":true})"), 42)
		.settings.isEmpty(), "unrelated JSON must not produce an import");
}

} // namespace
