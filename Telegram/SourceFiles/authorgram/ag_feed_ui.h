#pragma once

#include <cstdint>
#include <vector>

namespace Main {
class Session;
} // namespace Main

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Feed {

void ApplyImportedChannels(
	Main::Session *session,
	const std::vector<int64_t> &channels);

void ApplyImportedFeedConfig(
	Main::Session *session,
	bool includeArchived,
	const std::vector<int64_t> &channels,
	const QString &categoriesJson);

void ShowFeedBox(Window::SessionController *controller);
void ShowFeedChannelsBox(Window::SessionController *controller);

} // namespace AuthorGram::Feed
