#include "authorgram/core/options.h"
#include "authorgram/menu/model.h"
#include "authorgram/schema/gen/settings/chats.h"
#include "authorgram/schema/gen/settings/compose.h"
#include "authorgram/schema/gen/settings/filters.h"
#include "authorgram/schema/gen/settings/ghost.h"
#include "authorgram/schema/gen/settings/history.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "authorgram/schema/gen/settings/links.h"
#include "authorgram/schema/gen/settings/media.h"
#include "authorgram/schema/gen/settings/menu.h"
#include "authorgram/schema/gen/settings/messages.h"
#include "authorgram/schema/gen/settings/privacy.h"
#include "authorgram/schema/gen/settings/services.h"
#include "authorgram/schema/gen/settings/snapshot.h"
#include "authorgram/tests/full_registry.h"
#include "authorgram/tests/require.h"

#include <doctest/doctest.h>
#include <map>
#include <string>
#include <string_view>

namespace {

const auto kInertDefaults = std::map<std::string_view, std::string_view>{
	{ "authorgram.quickReplies", "two empty reply slots show nothing" },
	{ "authorgram.ghostHideReadReceipts", "inert while ghost mode is off" },
	{ "authorgram.ghostHideStoryViews", "inert while ghost mode is off" },
	{ "authorgram.ghostHideOnline", "inert while ghost mode is off" },
	{ "authorgram.ghostHideTyping", "inert while ghost mode is off" },
	{ "authorgram.checkUpdates", "replaces the updater that builds disable" },
	{ "authorgram.stickerScale", "100 percent is the upstream size" },
	{ "authorgram.fadeDeletedMessages", "needs history recording, off by default" },
	{ "authorgram.highlightHistoryMarks", "needs history recording, off by default" },
	{ "authorgram.historyQuoteDeletedReplies", "needs deleted messages kept in chat, off by default" },
};

const auto kGatedMenuActions = std::map<AuthorGram::Menu::ActionId, std::string_view>{
	{ AuthorGram::Menu::ActionId::DownloadQueue, "needs sequential downloads, off by default" },
	{ AuthorGram::Menu::ActionId::EditHistory, "needs history recording, off by default" },
	{ AuthorGram::Menu::ActionId::DeletedMessages, "needs history recording, off by default" },
	{ AuthorGram::Menu::ActionId::RestoredMedia, "only in the history viewer, which needs recording" },
	{ AuthorGram::Menu::ActionId::HistoryExclusion, "needs history recording, off by default" },
	{ AuthorGram::Menu::ActionId::ReadUntilHere, "needs ghost read receipts, off by default" },
	{ AuthorGram::Menu::ActionId::QuickRatingFirst, "needs a quick rating, unset by default" },
	{ AuthorGram::Menu::ActionId::QuickRatingSecond, "needs a quick rating, unset by default" },
};

void RequireKey(bool value, const char *message, std::string_view key) {
	INFO((std::string("option ") + std::string(key)));
	::Require(value, message);
}

[[nodiscard]] bool Neutral(const AuthorGram::OptionInfo &entry) {
	using Type = AuthorGram::OptionInfo::ValueType;
	switch (entry.type) {
	case Type::Boolean:
	case Type::Integer: return entry.fallbackRaw == "0";
	case Type::String: return entry.fallbackRaw == "s";
	case Type::Object: return entry.fallbackRaw.isEmpty();
	}
	return false;
}

} // namespace

TEST_CASE("NeutralDefaults") {
	using namespace AuthorGram;
	const auto registry = Tests::FullRegistry();
	auto inert = std::size_t();
	for (const auto &entry : registry.All()) {
		const auto listed = kInertDefaults.contains(entry.key);
		if (Neutral(entry)) {
			RequireKey(!listed, "listed default is already neutral", entry.key);
		} else {
			RequireKey(listed, "default is not off, zero or empty", entry.key);
			++inert;
		}
	}
	RequireKey(inert == kInertDefaults.size(), "unknown listed default", {});
	for (const auto &entry : Menu::kEntries) {
		const auto shown = (Menu::DefaultVisibility(entry.id)
			== Menu::Visibility::Show);
		if (int(entry.id) < int(Menu::ActionId::Repeat)) {
			RequireKey(shown, "upstream menu action hidden", entry.titleKey);
		} else if (kGatedMenuActions.contains(entry.id)) {
			RequireKey(shown, "listed menu action is already hidden", entry.titleKey);
		} else {
			RequireKey(!shown, "AuthorGram menu action shown by default", entry.titleKey);
		}
	}
}
