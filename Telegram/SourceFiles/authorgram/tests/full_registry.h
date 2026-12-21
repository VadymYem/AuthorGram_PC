#pragma once

#include "authorgram/core/options.h"
#include "authorgram/menu/model.h"
#include "authorgram/schema/gen/settings/chats.h"
#include "authorgram/schema/gen/settings/compose.h"
#include "authorgram/schema/gen/settings/filters.h"
#include "authorgram/schema/gen/settings/ghost.h"
#include "authorgram/schema/gen/settings/history.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "authorgram/schema/gen/settings/links.h"
#include "authorgram/schema/gen/settings/media.h"
#include "authorgram/schema/gen/settings/menu.h"
#include "authorgram/schema/gen/settings/messages.h"
#include "authorgram/schema/gen/settings/privacy.h"
#include "authorgram/schema/gen/settings/services.h"
#include "authorgram/schema/gen/settings/snapshot.h"

namespace AuthorGram::Tests {

[[nodiscard]] inline Registry FullRegistry() {
	auto registry = Registry();
	Chats::RegisterOptions(registry);
	Compose::RegisterOptions(registry);
	Filters::RegisterOptions(registry);
	AuthorGramGhost::RegisterOptions(registry);
	AuthorGramKHistorySettings::RegisterOptions(registry);
	Interface::RegisterOptions(registry);
	Links::RegisterOptions(registry);
	Media::RegisterOptions(registry);
	Menu::RegisterOptions(registry);
	Messages::RegisterOptions(registry);
	Privacy::RegisterOptions(registry);
	ServiceSettings::RegisterOptions(registry);
	Snapshot::RegisterOptions(registry);
	return registry;
}

} // namespace AuthorGram::Tests
