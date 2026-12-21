#include "authorgram/app/shortcuts.h"

#include "authorgram/ext_ui_hooks.h"
#include "authorgram/chats/recent_tracking.h"

#include "authorgram/hooks/interface/shortcuts.h"
#include "authorgram/privacy/options.h"
#include "authorgram/privacy/hidden.h"
#include "core/application.h"
#include "core/shortcuts.h"
#include "lang/lang_keys.h"
#include "window/window_controller.h"

namespace AuthorGram::App {
namespace {

void Announce(const QString &text) {
	if (const auto window = Core::App().activeWindow()) {
		window->showToast(text);
	}
}

bool ToggleDemoMode() {
	auto &options = ForDevice();
	const auto enabled = !options.Get(Privacy::kDemoMode);
	Expects(options.Set(Privacy::kDemoMode, enabled));
	Announce(enabled
		? tr::lng_authorgram_demo_mode_enabled(tr::now)
		: tr::lng_authorgram_demo_mode_disabled(tr::now));
	return true;
}

bool ShowRecent() {
	const auto window = Core::App().activeWindow();
	const auto controller = window ? window->sessionController() : nullptr;
	if (!controller) {
		return false;
	}
	Chats::ShowRecentChats(controller);
	return true;
}

} // namespace

void StartShortcuts() {
	static auto lifetime = rpl::lifetime();
	Shortcuts::Requests(
	) | rpl::on_next([](not_null<Shortcuts::Request*> request) {
		using Command = Shortcuts::Command;
		const auto window = Core::App().activeWindow();
		const auto controller = window ? window->sessionController() : nullptr;
		request->check(Command::AuthorGramHiddenChats) && request->handle([=] {
			if (!controller || !ForDevice().Get(Privacy::kHiddenChatsEnabled)) return false;
			Privacy::ShowHiddenChats(controller);
			return true;
		});
		request->check(Command::AuthorGramHiddenAccounts) && request->handle([=] {
			if (!controller || !Privacy::HiddenAccountsAvailable()) return false;
			Privacy::ShowHiddenAccounts(controller);
			return true;
		});
		if (AuthorGram::ExtUi::HandleExtraShortcut(request)) {
			return;
		}
		request->check(Command::AuthorGramToggleDemoMode)
			&& request->handle(ToggleDemoMode);
		request->check(Command::AuthorGramRecentChats)
			&& request->handle(ShowRecent);
	}, lifetime);
}

} // namespace AuthorGram::App

namespace AuthorGram::Hooks {

std::vector<ShortcutEntry> ShortcutEntries() {
	using Command = Shortcuts::Command;
	auto result = std::vector<ShortcutEntry>();
	AuthorGram::ExtUi::AppendExtraShortcuts(result);
	result.push_back({
		Command::AuthorGramToggleDemoMode,
		tr::lng_authorgram_shortcut_presentation(),
	});
	result.push_back({
		Command::AuthorGramRecentChats,
		tr::lng_authorgram_shortcut_recent_chats(),
	});
	result.push_back({ Command::AuthorGramHiddenChats, tr::lng_authorgram_hidden_chats() });
	result.push_back({ Command::AuthorGramHiddenAccounts, tr::lng_authorgram_hidden_accounts() });
	return result;
}

} // namespace AuthorGram::Hooks
