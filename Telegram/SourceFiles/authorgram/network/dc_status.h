#pragma once

#include <gsl/pointers>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Network {

void ShowDatacenterStatus(gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram::Network
