#pragma once

#include "authorgram/ports/chat_settings.h"

namespace AuthorGram::Media {

void DownloadChatMedia(
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer);
void AddMediaDownloadRow(const ChatSettingsContext &context);

} // namespace AuthorGram::Media
