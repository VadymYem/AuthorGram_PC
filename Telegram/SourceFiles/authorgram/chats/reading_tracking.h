#pragma once

#include <gsl/pointers>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Chats {

void TrackReadingPositions(gsl::not_null<Window::SessionController*> window);

} // namespace AuthorGram::Chats
