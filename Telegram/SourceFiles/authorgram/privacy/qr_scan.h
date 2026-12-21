#pragma once

#include <gsl/pointers>

#include <QtCore/QString>

class QImage;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Privacy {

void ShowQrScanner(gsl::not_null<Window::SessionController*> controller);
void ScanQrImage(
	gsl::not_null<Window::SessionController*> controller,
	const QImage &image);
void ShowQrGenerator(
	gsl::not_null<Window::SessionController*> controller,
	const QString &initialText = QString(),
	bool allowPalettes = false);

} // namespace AuthorGram::Privacy
