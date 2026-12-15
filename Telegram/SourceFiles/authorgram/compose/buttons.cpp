#include "authorgram/hooks/compose/buttons.h"

#include "authorgram/core/options.h"

namespace AuthorGram::Compose {

rpl::producer<> ButtonsChanged() {
	return ForDevice().changes()
		| rpl::filter([](std::string_view key) {
			return RegisteredOptions().HasFlag(
				key, Flag::RefreshComposeButtons);
		})
		| rpl::to_empty;
}

} // namespace AuthorGram::Compose
