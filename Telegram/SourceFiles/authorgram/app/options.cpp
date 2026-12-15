#include "authorgram/core/options.h"

#include "authorgram/adapters/tdesktop/prefs.h"
#include "authorgram/ext_ui_hooks.h"
#include "authorgram/core/device_options.h"
#include "authorgram/core/session_lifetime.h"
#include "authorgram/chats/options.h"
#include "authorgram/compose/options.h"
#include "authorgram/filters/model.h"
#include "authorgram/hooks/services/model.h"
#include "authorgram/interface/options.h"
#include "authorgram/links/model.h"
#include "authorgram/media/options.h"
#include "authorgram/menu/model.h"
#include "authorgram/messages/options.h"
#include "authorgram/privacy/alias.h"
#include "authorgram/privacy/options.h"
#include "authorgram/snapshot/snapshot.h"
#include "core/application.h"
#include "main/main_account.h"
#include "main/main_session.h"

#include <map>
#include <memory>

namespace AuthorGram {

Options &ForDevice() {
	static auto prefs = Adapters::DevicePrefs(Core::App().settings());
	return details::SharedDeviceOptions(prefs);
}

Options &ForAccount(gsl::not_null<Main::Session*> session) {
	struct State {
		explicit State(Storage::Account &account)
		: prefs(account), options(prefs, Scope::Account) {
		}
		Adapters::AccountPrefs prefs;
		Options options;
		rpl::lifetime lifetime;
	};
	static auto states = std::map<Main::Session*, std::unique_ptr<State>>();
	const auto found = states.find(session);
	if (found != states.end()) {
		return found->second->options;
	}
	const auto inserted = states.emplace(
		session, std::make_unique<State>(session->local())).first;
	// Reachable from inside Session(), before its lifetime is constructed.
	details::BindSessionCleanup(
		session,
		session->account().sessionValue(),
		[session] { states.erase(session); },
		inserted->second->lifetime);
	return inserted->second->options;
}

const Registry &RegisteredOptions() {
	static const auto registry = [] {
		auto result = Registry();
		Chats::RegisterOptions(result);
		Interface::RegisterOptions(result);
		Compose::RegisterOptions(result);
		Media::RegisterOptions(result);
		Menu::RegisterOptions(result);
		Privacy::RegisterOptions(result);
		Privacy::RegisterAliasOptions(result);
		Messages::RegisterOptions(result);
		Filters::RegisterOptions(result);
		Links::RegisterOptions(result);
		Snapshot::RegisterOptions(result);
		ServiceSettings::RegisterOptions(result);
		AuthorGram::ExtUi::RegisterExtraOptions(result);
		return result;
	}();
	return registry;
}

} // namespace AuthorGram
