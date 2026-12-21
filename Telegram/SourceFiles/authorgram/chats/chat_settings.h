#pragma once

#include "authorgram/ports/chat_settings.h"

#include <span>

namespace AuthorGram::Chats {

void ShowChatSettings(
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer,
	std::span<const ChatSettingsRow> rows);

void AddLocalPinRow(const ChatSettingsContext &context);

} // namespace AuthorGram::Chats
