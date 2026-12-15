#pragma once

#include <gsl/pointers>

class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram {

[[nodiscard]] bool CanSummarizeChats();
void ShowChatSummary(
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer);

} // namespace AuthorGram
