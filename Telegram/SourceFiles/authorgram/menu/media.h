#pragma once

class HistoryItem;
namespace Ui {
class PopupMenu;
} // namespace Ui
namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Menu {

void InsertMediaInfoAction(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);

void InsertCopyAsStickerAction(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);

} // namespace AuthorGram::Menu
