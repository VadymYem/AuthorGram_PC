#include "serein/hooks/ghost.h"

#include "serein/privacy/options.h"
#include "ui/widgets/buttons.h"

namespace Serein::Hooks {

void BindStreamerToggle(gsl::not_null<Ui::SettingsButton*> button) {
	button->toggleOn(ForDevice().Value(Privacy::kDemoMode));
	button->toggledChanges(
	) | rpl::filter([=](bool enabled) {
		return enabled != ForDevice().Get(Privacy::kDemoMode);
	}) | rpl::on_next([=](bool enabled) {
		Expects(ForDevice().Set(Privacy::kDemoMode, enabled));
	}, button->lifetime());
}

} // namespace Serein::Hooks
