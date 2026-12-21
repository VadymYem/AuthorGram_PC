#include "authorgram/app/online_menu.h"

#include "authorgram/ext_ui_hooks.h"
#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "base/unixtime.h"
#include "data/data_changes.h"
#include "data/data_user.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_common.h"
#include "ui/widgets/buttons.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"

namespace AuthorGram::App {
namespace {

[[nodiscard]] QString OwnStatus(gsl::not_null<Main::Session*> session) {
	auto invisible = false;
	auto hidden = QString();
	const auto detailed = ForDevice().Get(Interface::kOnlineStatusDetailed);
	const auto usedExtraStatus = AuthorGram::ExtUi::FormatExtraOwnOnlineStatus(
		session,
		detailed,
		invisible,
		hidden);
	const auto online = (!usedExtraStatus || !invisible)
		&& session->user()->lastseen().isOnline(base::unixtime::now());
	auto result = online
		? tr::lng_authorgram_online_self_visible(tr::now)
		: tr::lng_authorgram_online_self_offline(tr::now);
	if (detailed && !hidden.isEmpty()) {
		result += u" \u00B7 "_q
			+ tr::lng_authorgram_online_self_hidden(tr::now, lt_list, hidden);
	}
	return result;
}

} // namespace

void AddOwnOnlineStatus(
		gsl::not_null<Window::SessionController*> controller,
		const Hooks::MainMenuAction &addAction) {
	if (!ForDevice().Get(Interface::kOnlineStatusSelf)) {
		return;
	}
	const auto session = &controller->session();
	auto &account = ForAccount(session);
	auto text = rpl::merge(
		session->changes().peerFlagsValue(
			session->user(),
			Data::PeerUpdate::Flag::OnlineStatus) | rpl::to_empty,
		account.changes() | rpl::to_empty,
		ForDevice().changes() | rpl::to_empty
	) | rpl::map([=] {
		return OwnStatus(session);
	}) | rpl::distinct_until_changed();
	addAction(std::move(text), { &st::menuIconWhenOnline });
}

} // namespace AuthorGram::App
