#pragma once

#include "base/basic_types.h"

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Feed {

void ShowFeedChannelsBoxImpl(
	Window::SessionController *controller,
	Fn<void()> onSaved);

} // namespace AuthorGram::Feed
