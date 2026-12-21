#include "authorgram/hooks/tray.h"

#include "authorgram/ext_ui_hooks.h"
#include "authorgram/privacy/options.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "lang/lang_keys.h"
#include "platform/platform_tray.h"

namespace AuthorGram::Hooks {

void FillTrayMenu(Platform::Tray &tray) {
	if (!ForDevice().Get(AuthorGram::Interface::kMenuShortcuts)) {
		return;
	}
	tray.addAction(
		ForDevice().Value(Privacy::kDemoMode) | rpl::map([](bool enabled) {
			return enabled
				? tr::lng_authorgram_demo_mode_disable(tr::now)
				: tr::lng_authorgram_demo_mode_enable(tr::now);
		}),
		[] {
			auto &options = ForDevice();
			Expects(options.Set(
				Privacy::kDemoMode,
				!options.Get(Privacy::kDemoMode)));
		});
	AuthorGram::ExtUi::FillExtraTrayMenu(tray);
}

} // namespace AuthorGram::Hooks
