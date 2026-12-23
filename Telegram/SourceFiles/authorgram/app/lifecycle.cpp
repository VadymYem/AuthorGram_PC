#include "authorgram/hooks/app.h"

#include "authorgram/ext_host.h"
#include "authorgram/hooks/interface/modern_glass.h"
#include "authorgram/app/channel_prompt.h"
#include "authorgram/app/modules.h"
#include "core/application.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "settings.h"
#include "window/window_session_controller.h"

#include <set>

namespace AuthorGram::Hooks {
namespace {

void SessionStarted(gsl::not_null<Main::Session*> session) {
	for (const auto &module : App::Modules()) {
		if (module.sessionStarted) {
			module.sessionStarted(session);
		}
	}
}

void TrackAccounts() {
	static auto tracked = std::set<Main::Account*>();
	for (const auto &[index, account] : Core::App().domain().accounts()) {
		const auto raw = account.get();
		if (!tracked.emplace(raw).second) {
			continue;
		}
		raw->lifetime().add([=] { tracked.erase(raw); });
		raw->sessionValue(
		) | rpl::filter([](Main::Session *session) {
			return session != nullptr;
		}) | rpl::on_next([](Main::Session *session) {
			SessionStarted(session);
		}, raw->lifetime());
	}
}

} // namespace

void OnWindowStarted(gsl::not_null<Window::SessionController*> window) {
	AuthorGram::Interface::SetModernGlassActiveSession(&window->session());
	for (const auto &module : App::Modules()) {
		if (module.windowStarted) {
			module.windowStarted(window);
		}
	}
	App::ScheduleChannelPrompt(window);
}

void OnApplicationStarted() {
	AuthorGram::Ext::Initialize((cWorkingDir() + u"tdata/authorgram"_q).toStdString());
	static auto lifetime = rpl::lifetime();
	for (const auto &module : App::Modules()) {
		if (module.started) {
			module.started();
		}
	}
	TrackAccounts();
	Core::App().domain().accountsChanges(
	) | rpl::on_next(TrackAccounts, lifetime);
}

} // namespace AuthorGram::Hooks
