#include "authorgram/hooks/interface/main_menu.h"

#include "authorgram/ag_bookmarks_ui.h"
#include "authorgram/ag_feed_ui.h"
#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "authorgram/app/online_menu.h"
#include "authorgram/chats/recent_tracking.h"
#include "authorgram/privacy/hidden.h"
#include "authorgram/privacy/options.h"
#include "authorgram/privacy/network.h"
#include "mtproto/mtp_instance.h"
#include "authorgram/features/stories/composer.h"
#include "authorgram/hooks/ghost.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "authorgram/schema/gen/settings/media.h"
#include "data/data_user.h"
#include "info/downloads/info_downloads_widget.h"
#include "info/info_memento.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_common.h"
#include "ui/widgets/buttons.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"

namespace AuthorGram::Hooks {

void FillMainMenu(
		gsl::not_null<Window::SessionController*> controller,
		const MainMenuAction &addAction) {
	App::AddOwnOnlineStatus(controller, addAction);
	const auto &mtp = controller->session().mtp();
	const auto networkEnabled = mtp.networkEnabled();
	if (ForDevice().Get(AuthorGram::Privacy::kAccountNetworkControls) || !networkEnabled) {
		auto title = rpl::single(networkEnabled) | rpl::then(
			mtp.networkEnabledChanges()
		) | rpl::map([](bool enabled) {
			return enabled
				? tr::lng_authorgram_disconnect_account(tr::now)
				: tr::lng_authorgram_reconnect_account(tr::now);
		});
		addAction(std::move(title),
			{ &st::menuIconNetwork }
		)->setClickedCallback([=] { AuthorGram::Privacy::ToggleAccountNetwork(controller); });
	}
	if (ForDevice().Get(AuthorGram::Privacy::kHiddenChatsEnabled)) {
		addAction(tr::lng_authorgram_hidden_chats(), { &st::menuIconArchive }
		)->setClickedCallback([=] { AuthorGram::Privacy::ShowHiddenChats(controller); });
	}
	if (AuthorGram::Privacy::HiddenAccountsAvailable()) {
		addAction(tr::lng_authorgram_hidden_accounts(), { &st::menuIconLock }
		)->setClickedCallback([=] { AuthorGram::Privacy::ShowHiddenAccounts(controller); });
	}
	addAction(tr::lng_downloads_section(), { &st::menuIconDownload }
	)->setClickedCallback([=] { controller->showSection(Info::Downloads::Make(controller->session().user())); });
	addAction(tr::lng_authorgram_feed_title(), { &st::menuIconChannel }
	)->setClickedCallback([=] { AuthorGram::Feed::ShowFeedBox(controller); });
	addAction(tr::lng_authorgram_bookmarks_title(), { &st::menuIconFave }
	)->setClickedCallback([=] { AuthorGram::Bookmarks::ShowBookmarksBox(controller); });
	if (ForDevice().Get(AuthorGram::Media::kStoryPosting)) {
		addAction(
			tr::lng_authorgram_story_new(),
			{ &st::menuIconStoriesSavedSection }
		)->setClickedCallback([=] {
			AuthorGram::Stories::StartPosting(
				controller->uiShow(),
				controller->session().user());
		});
	}
	if (!ForDevice().Get(AuthorGram::Interface::kMenuShortcuts)) {
		return;
	}
	AuthorGram::ExtUi::FillExtraMainMenu(controller, addAction);
	BindStreamerToggle(
		addAction(tr::lng_authorgram_demo_mode(), { &st::menuIconVideoChat }));
	addAction(
		tr::lng_authorgram_recent_chats(),
		{ &st::menuIconTimer }
	)->setClickedCallback([=] {
		AuthorGram::Chats::ShowRecentChats(controller);
	});
}

} // namespace AuthorGram::Hooks
