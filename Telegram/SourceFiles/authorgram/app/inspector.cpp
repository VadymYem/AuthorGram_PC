#include "authorgram/app/inspector.h"

#include "authorgram/ext_ui_hooks.h"
#include "authorgram/features/inspector/sources.h"
#include "authorgram/menu/details.h"

namespace AuthorGram::App {

void RegisterInspector() {
	AuthorGram::ExtUi::RegisterExtraInspector();
	Inspector::AddFactsProvider([](gsl::not_null<HistoryItem*> item) {
		return Menu::StickerFacts(item);
	});
}

} // namespace AuthorGram::App
