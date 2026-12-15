#pragma once

#include "base/basic_types.h"

class HistoryItem;
class PeerData;

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Bookmarks {

[[nodiscard]] bool IsBookmarked(not_null<HistoryItem*> item);
void Toggle(
	Window::SessionController *controller,
	not_null<HistoryItem*> item);
void InsertMessageAction(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);
void ShowBookmarksBox(
	Window::SessionController *controller,
	PeerData *filterPeer = nullptr);

} // namespace AuthorGram::Bookmarks
