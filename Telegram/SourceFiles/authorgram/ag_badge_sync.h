#pragma once

#include <rpl/producer.h>

namespace AuthorGram::Badges {

void Start();
void RefreshNow();
[[nodiscard]] rpl::producer<> Updates();
void FireUpdates();

} // namespace AuthorGram::Badges
