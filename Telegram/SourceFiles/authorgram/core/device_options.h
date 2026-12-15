#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::details {

[[nodiscard]] inline Options &SharedDeviceOptions(RawPrefs &prefs) {
	static auto options = Options(prefs);
	return options;
}

} // namespace AuthorGram::details
