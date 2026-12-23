#include "authorgram/hooks/peer_menu.h"

#include "authorgram/ag_badges_ui.h"
#include "authorgram/ag_bookmarks_ui.h"
#include "authorgram/ag_crypto_ui.h"
#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "authorgram/admin/shortcuts.h"
#include "authorgram/admin/upgrade.h"
#include "authorgram/chats/chat_cache.h"
#include "authorgram/chats/chat_settings.h"
#include "authorgram/chats/local_pins.h"
#include "authorgram/chats/options.h"
#include "authorgram/chats/quick_actions.h"
#include "authorgram/features/inspector/box.h"
#include "authorgram/features/jump/box.h"
#include "authorgram/features/purge/box.h"
#include "authorgram/features/stories/composer.h"
#include "authorgram/filters/model.h"
#include "authorgram/filters/reveal.h"
#include "authorgram/services/summary.h"
#include "authorgram/hooks/privacy/alias.h"
#include "authorgram/schema/gen/settings/media.h"
#include "authorgram/settings/rules.h"
#include "authorgram/media/bulk_download.h"
#include "authorgram/privacy/alias_row.h"
#include "authorgram/privacy/options.h"
#include "authorgram/privacy/hidden.h"
#include "authorgram/services/send_translation.h"
#include "data/data_forum_topic.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "history/history.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_common.h"
#include "ui/boxes/confirm_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/menu/menu_add_action_callback.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <array>
#include <vector>

namespace AuthorGram::Hooks {

namespace {

void AddChatEncryptionRow(const ChatSettingsContext &context) {
	const auto controller = context.controller;
	const auto peer = context.peer;
	const auto uid = qint64(controller->session().userId().bare);
	if (!AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::Encryption)
		|| AuthorGram::Ext::IsSpyDisabledForPeer(
			AuthorGram::Badges::BotApiPeerId(peer))) {
		return;
	}
	const auto targetDialogId = AuthorGram::CryptoUi::DialogIdForPeer(peer);
	const auto statusText = [=] {
		if (!AuthorGram::CryptoUi::IsEncryptedForPeer(peer)) {
			return tr::lng_authorgram_config_off(tr::now);
		}
		return AuthorGram::CryptoUi::IsFileEncryptedForPeer(peer)
			? tr::lng_authorgram_crypto_status_files(tr::now)
			: tr::lng_authorgram_config_on(tr::now);
	};
	auto labelProducer = rpl::single(
		rpl::empty
	) | rpl::then(
		AuthorGram::CryptoUi::EncryptionChanges(
		) | rpl::filter([=](int64_t changedId) {
			return changedId == 0 || changedId == targetDialogId;
		}) | rpl::map_to(rpl::empty)
	) | rpl::map([=] {
		return statusText();
	});
	::Settings::AddButtonWithLabel(
		context.container,
		tr::lng_authorgram_crypto_menu(),
		std::move(labelProducer),
		st::settingsButtonNoIcon
	)->setClickedCallback([=] {
		AuthorGram::CryptoUi::ShowChatEncryptionBox(controller, peer);
	});
}

void AddBookmarksRow(const ChatSettingsContext &context) {
	const auto controller = context.controller;
	const auto peer = context.peer;
	context.container->add(object_ptr<Ui::SettingsButton>(
		context.container,
		tr::lng_authorgram_bookmarks_title(),
		st::settingsButtonNoIcon
	))->setClickedCallback([=] {
		AuthorGram::Bookmarks::ShowBookmarksBox(controller, peer);
	});
}

void AddRegexFiltersRow(const ChatSettingsContext &context) {
	const auto controller = context.controller;
	const auto uid = qint64(controller->session().userId().bare);
	if (!AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::AdvancedFilters)) {
		return;
	}
	context.container->add(object_ptr<Ui::SettingsButton>(
		context.container,
		tr::lng_authorgram_filters_title(),
		st::settingsButtonNoIcon
	))->setClickedCallback([=] {
		controller->uiShow()->hideLayer();
		controller->showSettings(AuthorGram::RulesId());
	});
}

void AddJumpFirstRow(const ChatSettingsContext &context) {
	const auto controller = context.controller;
	const auto peer = context.peer;
	context.container->add(object_ptr<Ui::SettingsButton>(
		context.container,
		tr::lng_authorgram_jump_to_beginning(),
		st::settingsButtonNoIcon
	))->setClickedCallback([=] {
		controller->uiShow()->hideLayer();
		controller->showPeerHistory(
			peer,
			Window::SectionShow::Way::Forward,
			MsgId(1));
	});
}

void AddClearCacheRow(const ChatSettingsContext &context) {
	const auto controller = context.controller;
	const auto history = context.peer->owner().history(context.peer);
	context.container->add(object_ptr<Ui::SettingsButton>(
		context.container,
		tr::lng_authorgram_quick_clear_cache(),
		st::settingsButtonNoIcon
	))->setClickedCallback([=] {
		controller->show(Ui::MakeConfirmBox({
			.text = tr::lng_authorgram_quick_clear_cache_confirm(),
			.confirmed = [=](Fn<void()> &&close) {
				const auto amount = Chats::ClearLoadedMediaCache(history);
				close();
				controller->uiShow()->showToast(
					tr::lng_authorgram_quick_clear_cache_done(
						tr::now,
						lt_amount,
						QString::number(amount)));
			},
			.confirmText = tr::lng_authorgram_quick_clear_cache(),
		}));
	});
}

constexpr auto kStandardChatSettingsRows = std::array<ChatSettingsRow, 9>{
	&AddChatEncryptionRow,
	&AddBookmarksRow,
	&AuthorGram::Chats::AddLocalPinRow,
	&AuthorGram::Privacy::AddAliasRow,
	&AddRegexFiltersRow,
	&AuthorGram::AddSendTranslationRow,
	&AuthorGram::Media::AddMediaDownloadRow,
	&AddJumpFirstRow,
	&AddClearCacheRow,
};

} // namespace

void FillHistoryMenu(
		const Ui::Menu::MenuCallback &addAction,
		gsl::not_null<Window::SessionController*> controller,
		gsl::not_null<PeerData*> peer,
		Data::ForumTopic *topic) {
	if (!topic) AuthorGram::Privacy::AddHideChatAction(addAction, controller, peer);
	const auto weak = base::make_weak(topic);
	if (!topic && ForDevice().Get(Chats::kChatSettingsMenu)) {
		addAction(tr::lng_authorgram_chat_settings(tr::now), [=] {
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
		addAction(tr::lng_authorgram_jump_to_beginning(tr::now), [=] {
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
		addAction(tr::lng_authorgram_quick_jump(tr::now), [=] {
			Jump::ShowJumpBox(controller, peer);
		}, &st::menuIconShowInChat);
	}
	if (!topic) {
		Chats::FillQuickActions(addAction, controller, peer);
	}
	if (!topic && ForDevice().Get(Chats::kChatQuickActions)) {
		addAction(tr::lng_authorgram_inspector_chat_title(tr::now), [=] {
			Inspector::ShowPeerDetails(controller, peer);
		}, &st::menuIconInfo);
	}
	if (!topic) {
		AuthorGram::ExtUi::FillExtraPeerMenu(addAction, controller, peer);
		if (!AuthorGram::Ext::IsSpyDisabledForPeer(
				AuthorGram::CryptoUi::DialogIdForPeer(peer))) {
			addAction(tr::lng_authorgram_crypto_menu(tr::now), [=] {
				AuthorGram::CryptoUi::ShowChatEncryptionBox(controller, peer);
			}, &st::menuIconLock);
		}
		addAction(tr::lng_authorgram_bookmarks_title(tr::now), [=] {
			AuthorGram::Bookmarks::ShowBookmarksBox(controller, peer);
		}, &st::menuIconFave);
	}
	if (!topic
		&& ForDevice().Get(AuthorGram::Media::kStoryPosting)
		&& peer->isChannel()
		&& peer->canPostStories()) {
		addAction(tr::lng_authorgram_story_post_channel(tr::now), [=] {
			AuthorGram::Stories::StartPosting(controller->uiShow(), peer);
		}, &st::menuIconStoriesSavedSection);
	}
	if (!topic && CanSummarizeChats()) {
		addAction(tr::lng_authorgram_summary_action(tr::now), [=] {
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
			? tr::lng_authorgram_local_unpin(tr::now)
			: tr::lng_authorgram_local_pin(tr::now), [=] {
			if (!pinned && full) {
				controller->uiShow()->showToast(
					tr::lng_authorgram_local_pin_limit(tr::now));
				return;
			}
			auto &options = ForAccount(&controller->session());
			Expects(options.Set(
				Chats::kLocalPins,
				Chats::ToggleLocalPin(options.Get(Chats::kLocalPins), id)));
		}, pinned ? &st::menuIconUnpin : &st::menuIconPin);
	}
	if (AuthorGram::Ext::CanUseCapability(
			qint64(controller->session().userId().bare),
			AuthorGram::Ext::Capability::AdvancedFilters)) {
		if (const auto filters = AuthorGram::Filters::ReadRules(
				ForAccount(&controller->session()).Get(AuthorGram::Filters::kRules))
			; !topic && filters && filters->enabled) {
			const auto history = controller->session().data().history(peer);
			const auto revealed = AuthorGram::Filters::Revealed(history);
			addAction(revealed
				? tr::lng_authorgram_filter_hide_in_chat(tr::now)
				: tr::lng_authorgram_filter_show_in_chat(tr::now), [=] {
				AuthorGram::Filters::ToggleRevealed(history);
			}, revealed ? &st::menuIconCaptionHide : &st::menuIconShowAll);
		}
	}
	if (!topic
		&& ForDevice().Get(Chats::kManagementShortcuts)
		&& Purge::CanDeleteMine(peer)) {
		addAction({
			.text = tr::lng_authorgram_delete_mine(tr::now),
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
		addAction(tr::lng_authorgram_peer_alias(tr::now), [=] {
			Privacy::ShowAlias(show, peer);
		}, &st::menuIconEdit);
	}
	if (ForDevice().Get(Chats::kManagementShortcuts)
		&& Admin::CanUpgradeToSupergroup(peer)) {
		addAction(tr::lng_authorgram_upgrade_supergroup(tr::now), [=] {
			Admin::ConfirmUpgradeToSupergroup(controller, peer);
		}, &st::menuIconGroups);
	}
	Admin::FillManagementShortcuts(addAction, controller, peer);
}

} // namespace AuthorGram::Hooks
