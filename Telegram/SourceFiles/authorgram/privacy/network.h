#pragma once

namespace Window { class SessionController; }

namespace AuthorGram::Privacy {

void ToggleAccountNetwork(gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram::Privacy
