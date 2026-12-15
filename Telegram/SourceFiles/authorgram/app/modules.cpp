#include "authorgram/app/modules.h"

#include "authorgram/ag_analytics.h"
#include "authorgram/ag_badge_sync.h"
#include "authorgram/ag_crypto_ui.h"
#include "authorgram/ext_ui_hooks.h"
#include "main/main_session.h"
#include "authorgram/hooks/display/view_refresher.h"
#include "authorgram/app/inspector.h"
#include "authorgram/app/message_menu.h"
#include "authorgram/chats/reading_tracking.h"
#include "authorgram/chats/recent_tracking.h"
#include "authorgram/features/updates/checker.h"
#include "authorgram/privacy/auto_demo.h"
#include "authorgram/privacy/hidden.h"
#include "authorgram/privacy/screenshot_protection.h"
#include "authorgram/filters/subscription.h"

#include "authorgram/app/shortcuts.h"

#include "authorgram/hooks/chats/sort.h"
#include "authorgram/hooks/chats/managed_folders.h"
#include "authorgram/hooks/interface/roundness.h"
#include "authorgram/hooks/interface/text.h"
#include "authorgram/interface/app_icon.h"
#include "authorgram/interface/fonts.h"
#include "authorgram/interface/global_shortcut.h"
#include "authorgram/media/voice_denoise.h"
#include "authorgram/media/player.h"
#include "authorgram/messages/chinese_warmup.h"
#include "authorgram/messages/selection_limit.h"
#include "authorgram/network/vpn_proxy.h"
#include "authorgram/services/auto_transcription.h"
#include "authorgram/settings/lock.h"

#include <array>

namespace AuthorGram::App {
namespace {

void StartBadgeSessionRefresh(not_null<Main::Session*> session) {
	AuthorGram::Badges::Updates(
	) | rpl::on_next([=] {
		AuthorGram::CryptoUi::InvalidateCacheAndRefresh(session);
		ViewRefresher::Refresh(session->data());
	}, session->lifetime());
}

constexpr auto kModules = std::array{
	Module{ "interface.fonts", Interface::StartFonts },
	Module{ "interface.roundness", Interface::StartRoundness },
	Module{ "interface.text", Interface::StartUiText },
	Module{ "interface.app_icon", Interface::StartAppIcon },
	Module{
		"authorgram.ext",
		AuthorGram::ExtUi::RegisterExtraModules,
		AuthorGram::ExtUi::StartExtraSessionModules,
	},
	Module{ "updates.check", Updates::StartUpdateChecks },
	Module{ "authorgram.analytics", AuthorGram::Analytics::Start },
	Module{ "authorgram.badges", AuthorGram::Badges::Start, StartBadgeSessionRefresh },
	Module{ "chats.managed", nullptr, Chats::WatchManagedChats },
	Module{ "chats.sorting", nullptr, Chats::WatchSorting },
	Module{ "app.shortcuts", StartShortcuts },
	Module{ "app.message_menu", RegisterMessageMenu },
	Module{ "app.inspector", RegisterInspector },
	Module{ "privacy.hidden", nullptr, Privacy::WatchHiddenChats },
	Module{ "privacy.auto_demo", Privacy::StartAutoDemoMode },
	Module{ "privacy.screenshot_protection", Privacy::StartScreenshotProtection },
	Module{ "privacy.settings_lock", StartSettingsLock },
	Module{ "media.playback", Media::StartPlaybackTools },
	Module{ "media.voice_denoise", Media::StartVoiceDenoise },
	Module{ "messages.selection_limit", Messages::StartSelectionLimit },
	Module{ "messages.chinese_warmup", Messages::StartChineseWarmUp },
	Module{ "interface.global_shortcut", Interface::StartGlobalShortcut },
	Module{ "network.vpn_proxy", Network::StartVpnProxyPause },
	Module{ "filters.subscription", Filters::StartRuleSubscription },
	Module{ "chats.recent", nullptr, nullptr, Chats::TrackRecentChats },
	Module{ "services.auto_transcribe", nullptr, WatchAutoTranscription },
	Module{
		"chats.reading_position",
		nullptr,
		nullptr,
		Chats::TrackReadingPositions,
	},
};

} // namespace

std::span<const Module> Modules() {
	return kModules;
}

} // namespace AuthorGram::App
