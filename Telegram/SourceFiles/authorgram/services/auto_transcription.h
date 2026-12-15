#pragma once

#include <gsl/pointers>

namespace Main {
class Session;
} // namespace Main

namespace AuthorGram {

void WatchAutoTranscription(gsl::not_null<Main::Session*> session);

} // namespace AuthorGram
