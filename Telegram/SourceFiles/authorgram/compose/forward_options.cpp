#include "authorgram/hooks/messages/forward.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/compose.h"

namespace AuthorGram {

int Hooks::RememberedForwardOptions() {
	auto &options = ForDevice();
	return options.Get(Compose::kRememberForwardOptions)
		? options.Get(Compose::kLastForwardOptions)
		: 0;
}

void Hooks::RememberForwardOptions(int value, bool shown) {
	auto &options = ForDevice();
	if (shown && options.Get(Compose::kRememberForwardOptions)) {
		Expects(options.Set(Compose::kLastForwardOptions, value));
	}
}

} // namespace AuthorGram
