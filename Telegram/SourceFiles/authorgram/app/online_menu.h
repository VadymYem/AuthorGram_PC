#pragma once

#include "authorgram/hooks/interface/main_menu.h"

namespace AuthorGram::App {

void AddOwnOnlineStatus(
	gsl::not_null<Window::SessionController*> controller,
	const Hooks::MainMenuAction &addAction);

} // namespace AuthorGram::App
