#pragma once

#include <gsl/pointers>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::App {

void ScheduleChannelPrompt(
	gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram::App
