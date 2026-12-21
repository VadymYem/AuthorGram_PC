#include "authorgram/privacy/alias_row.h"

#include "authorgram/privacy/alias.h"
#include "authorgram/privacy/options.h"
#include "data/data_peer.h"
#include "lang/lang_keys.h"
#include "settings/settings_common.h"
#include "ui/widgets/buttons.h"
#include "window/window_session_controller.h"

#include "styles/style_settings.h"

namespace AuthorGram::Privacy {

void AddAliasRow(const ChatSettingsContext &context) {
	const auto peer = context.peer;
	if (peer->isSelf()) {
		return;
	}
	const auto controller = context.controller;
	::Settings::AddButtonWithLabel(
		context.container,
		tr::lng_authorgram_peer_alias(),
		ForAccount(&peer->session()).Value(
			kAliases
		) | rpl::map([=](const QByteArray &) { return Alias(peer); }),
		st::settingsButtonNoIcon
	)->setClickedCallback([=] {
		ShowAlias(controller->uiShow(), peer);
	});
}

} // namespace AuthorGram::Privacy
