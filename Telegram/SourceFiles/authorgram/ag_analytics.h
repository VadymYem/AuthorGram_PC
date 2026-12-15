#pragma once

#include <rpl/producer.h>

namespace AuthorGram::Analytics {

void Start();
[[nodiscard]] bool IsEnabled();
void SetEnabled(bool enabled);
[[nodiscard]] rpl::producer<bool> EnabledValue();

} // namespace AuthorGram::Analytics
