#pragma once

#include <rpl/producer.h>

namespace AuthorGram::Compose {

[[nodiscard]] rpl::producer<> ButtonsChanged();

} // namespace AuthorGram::Compose
