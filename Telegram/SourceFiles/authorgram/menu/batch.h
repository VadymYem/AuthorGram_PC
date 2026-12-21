#pragma once

#include "data/data_types.h"
#include "base/basic_types.h"
#include "authorgram/hooks/menu/selection.h"

class HistoryItem;
namespace Ui {
class PopupMenu;
} // namespace Ui
namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Menu {

void InsertBatchActions(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller,
	MessageIdsList selected,
	SelectionTarget selection);

} // namespace AuthorGram::Menu
