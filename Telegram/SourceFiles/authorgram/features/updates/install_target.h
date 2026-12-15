#pragma once

#include "authorgram/features/updates/model/manifest.h"

namespace AuthorGram::Updates {

[[nodiscard]] InstallTarget CurrentInstall();

} // namespace AuthorGram::Updates
