#pragma once

#include <gsl/pointers>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram {

void ShowRestartPrompt(gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram
