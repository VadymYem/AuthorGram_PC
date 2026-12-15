#pragma once

#include "authorgram/schema/gen/settings/privacy.h"

namespace AuthorGram::Privacy {

[[nodiscard]] inline bool DemoMode() {
	return ForDevice().Get(kDemoMode);
}

} // namespace AuthorGram::Privacy
