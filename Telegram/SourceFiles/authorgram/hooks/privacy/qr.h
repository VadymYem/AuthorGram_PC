#pragma once

class QImage;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Privacy {

void ScanQrFromMedia(
	Window::SessionController *controller,
	const QImage &image);

} // namespace AuthorGram::Privacy
