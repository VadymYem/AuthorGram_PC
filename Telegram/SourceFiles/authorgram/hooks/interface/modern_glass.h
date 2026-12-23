#pragma once

#include "base/basic_types.h"

class Painter;
class QBrush;
class QRect;
class QWidget;

namespace Main {
class Session;
} // namespace Main

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Interface {

[[nodiscard]] bool ModernGlassEnabled(not_null<Main::Session*> session);
[[nodiscard]] bool ModernGlassEnabled();
void SetModernGlassActiveSession(Main::Session *session);

bool PaintGlassTopBar(
	Painter &p,
	not_null<QWidget*> widget,
	Window::SessionController *controller);
bool PaintGlassComposeBar(
	Painter &p,
	not_null<QWidget*> widget,
	QRect rect,
	Window::SessionController *controller);
bool PaintGlassDialogRow(
	Painter &p,
	QRect geometry,
	bool active,
	bool selected,
	const QBrush &defaultBg);

} // namespace AuthorGram::Interface
