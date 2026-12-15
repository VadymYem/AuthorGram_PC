#include "serein/app/inspector.h"

#include "authorgram/ext_ui_hooks.h"
#include "serein/features/inspector/sources.h"
#include "serein/menu/details.h"

namespace Serein::App {

void RegisterInspector() {
	AuthorGram::ExtUi::RegisterExtraInspector();
	Inspector::AddFactsProvider([](gsl::not_null<HistoryItem*> item) {
		return Menu::StickerFacts(item);
	});
}

} // namespace Serein::App
