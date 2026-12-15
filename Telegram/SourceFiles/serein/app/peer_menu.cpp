#include "serein/hooks/peer_menu.h"

#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "serein/admin/shortcuts.h"
#include "serein/admin/upgrade.h"
#include "serein/chats/chat_settings.h"
#include "serein/chats/local_pins.h"
#include "serein/chats/options.h"
#include "serein/chats/quick_actions.h"
#include "serein/features/inspector/box.h"
#include "serein/features/jump/box.h"
#include "serein/features/purge/box.h"
#include "serein/features/stories/composer.h"
#include "serein/filters/model.h"
#include "serein/filters/reveal.h"
#include "serein/services/summary.h"
#include "serein/hooks/privacy/alias.h"
#include "serein/schema/gen/settings/media.h"
#include "serein/media/bulk_download.h"
#include "serein/privacy/alias_row.h"
#include "serein/privacy/options.h"
#include "serein/privacy/hidden.h"
#include "serein/services/send_translation.h"
#include "data/data_forum_topic.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/widgets/menu/menu_add_action_callback.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"

#include <array>
#include <vector>

namespace Serein::Hooks {

namespace {

constexpr auto kStandardChatSettingsRows = std::array<ChatSettingsRow, 4>{
	&Serein::AddSendTranslationRow,
	&Serein::Chats::AddLocalPinRow,
	&Serein::Privacy::AddAliasRow,
	&Serein::Media::AddMediaDownloadRow,
};

} // namespace

void FillHistoryMenu(
		const Ui::Menu::MenuCallback &addAction,
		gsl::not_null<Window::SessionController*> controller,
		gsl::not_null<PeerData*> peer,
		Data::ForumTopic *topic) {
	if (!topic) Serein::Privacy::AddHideChatAction(addAction, controller, peer);
	const auto weak = base::make_weak(topic);
	if (!topic && ForDevice().Get(Chats::kChatSettingsMenu)) {
		addAction(tr::lng_serein_chat_settings(tr::now), [=] {
			auto rows = std::vector<ChatSettingsRow>(
				kStandardChatSettingsRows.begin(),
				kStandardChatSettingsRows.end());
			AuthorGram::ExtUi::AppendExtraChatSettingsRows(
				controller,
				peer,
				rows);
			Chats::ShowChatSettings(
				controller,
				peer,
				std::span<const ChatSettingsRow>(rows));
		}, &st::menuIconSettings);
	}
	if (ForDevice().Get(Chats::kChatQuickActions)) {
		addAction(tr::lng_serein_jump_to_beginning(tr::now), [=] {
			if (!topic) {
				controller->showPeerHistory(
					peer,
					Window::SectionShow::Way::Forward,
					MsgId(1));
			} else if (const auto strong = weak.get()) {
				controller->showTopic(
					strong,
					strong->rootId(),
					Window::SectionShow::Way::Forward);
			}
		}, &st::menuIconShowInChat);
		addAction(tr::lng_serein_quick_jump(tr::now), [=] {
			Jump::ShowJumpBox(controller, peer);
		}, &st::menuIconShowInChat);
	}
	if (!topic) {
		Chats::FillQuickActions(addAction, controller, peer);
	}
	if (!topic && ForDevice().Get(Chats::kChatQuickActions)) {
		addAction(tr::lng_serein_inspector_chat_title(tr::now), [=] {
			Inspector::ShowPeerDetails(controller, peer);
		}, &st::menuIconInfo);
	}
	if (!topic) {
		AuthorGram::ExtUi::FillExtraPeerMenu(addAction, controller, peer);
	}
	if (!topic
		&& ForDevice().Get(Serein::Media::kStoryPosting)
		&& peer->isChannel()
		&& peer->canPostStories()) {
		addAction(tr::lng_serein_story_post_channel(tr::now), [=] {
			Serein::Stories::StartPosting(controller->uiShow(), peer);
		}, &st::menuIconStoriesSavedSection);
	}
	if (!topic && CanSummarizeChats()) {
		addAction(tr::lng_serein_summary_action(tr::now), [=] {
			ShowChatSummary(controller, peer);
		}, &st::menuIconTranslate);
	}
	if (!topic && ForDevice().Get(Chats::kLocalPinning)) {
		const auto id = SerializePeerId(peer->id);
		const auto pins = Chats::ParseLocalPins(
			ForAccount(&controller->session()).Get(Chats::kLocalPins));
		const auto pinned = std::find(pins.begin(), pins.end(), id)
			!= pins.end();
		const auto full = int(pins.size()) >= Chats::kLocalPinsLimit;
		addAction(pinned
			? tr::lng_serein_local_unpin(tr::now)
			: tr::lng_serein_local_pin(tr::now), [=] {
			if (!pinned && full) {
				controller->uiShow()->showToast(
					tr::lng_serein_local_pin_limit(tr::now));
				return;
			}
			auto &options = ForAccount(&controller->session());
			Expects(options.Set(
				Chats::kLocalPins,
				Chats::ToggleLocalPin(options.Get(Chats::kLocalPins), id)));
		}, pinned ? &st::menuIconUnpin : &st::menuIconPin);
	}
	if (const auto filters = Serein::Filters::ReadRules(
			ForAccount(&controller->session()).Get(Serein::Filters::kRules))
		; !topic && filters && filters->enabled) {
		const auto history = controller->session().data().history(peer);
		const auto revealed = Serein::Filters::Revealed(history);
		addAction(revealed
			? tr::lng_serein_filter_hide_in_chat(tr::now)
			: tr::lng_serein_filter_show_in_chat(tr::now), [=] {
			Serein::Filters::ToggleRevealed(history);
		}, revealed ? &st::menuIconCaptionHide : &st::menuIconShowAll);
	}
	if (!topic
		&& ForDevice().Get(Chats::kManagementShortcuts)
		&& Purge::CanDeleteMine(peer)) {
		addAction({
			.text = tr::lng_serein_delete_mine(tr::now),
			.handler = [=] {
				Purge::ShowDeleteMine(controller, peer);
			},
			.icon = &st::menuIconDeleteAttention,
			.isAttention = true,
		});
	}
}

void FillProfileMenu(
		const Ui::Menu::MenuCallback &addAction,
		gsl::not_null<Window::SessionController*> controller,
		gsl::not_null<PeerData*> peer,
		Data::ForumTopic *topic) {
	if (topic || peer->isSelf() || peer->migrateTo()) {
		return;
	}
	const auto show = controller->uiShow();
	if (ForDevice().Get(Privacy::kLocalNames)) {
		addAction(tr::lng_serein_peer_alias(tr::now), [=] {
			Privacy::ShowAlias(show, peer);
		}, &st::menuIconEdit);
	}
	if (ForDevice().Get(Chats::kManagementShortcuts)
		&& Admin::CanUpgradeToSupergroup(peer)) {
		addAction(tr::lng_serein_upgrade_supergroup(tr::now), [=] {
			Admin::ConfirmUpgradeToSupergroup(controller, peer);
		}, &st::menuIconGroups);
	}
	Admin::FillManagementShortcuts(addAction, controller, peer);
}

} // namespace Serein::Hooks
