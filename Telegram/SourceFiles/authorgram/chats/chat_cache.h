#pragma once

#include <gsl/pointers>

class History;

namespace AuthorGram::Chats {

[[nodiscard]] int ClearLoadedMediaCache(gsl::not_null<History*> history);

} // namespace AuthorGram::Chats
