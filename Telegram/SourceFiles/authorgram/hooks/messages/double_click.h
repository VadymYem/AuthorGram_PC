#pragma once

#include <gsl/pointers>

class HistoryItem;

namespace AuthorGram::Messages {

[[nodiscard]] bool EditOnDoubleClick(gsl::not_null<HistoryItem*> item);

} // namespace AuthorGram::Messages
