#pragma once

namespace Window { class SessionController; }

namespace AuthorGram::Media {

void ShowExpandedPlayer(gsl::not_null<Window::SessionController*> controller);
void StartPlaybackTools();

} // namespace AuthorGram::Media
