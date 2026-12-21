#pragma once

class HistoryItem;

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Lyrics {

void InsertMessageAction(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);

void ShowLyricsForItem(
	Window::SessionController *controller,
	HistoryItem *item);

} // namespace AuthorGram::Lyrics
