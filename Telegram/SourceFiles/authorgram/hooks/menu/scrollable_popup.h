#pragma once

#include "base/unique_qptr.h"

class QWidget;

namespace style {
struct PopupMenu;
} // namespace style

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace AuthorGram::Menu {

[[nodiscard]] base::unique_qptr<Ui::PopupMenu> CreateScrollablePopupMenu(
	QWidget *parent,
	const style::PopupMenu &st,
	int extraVerticalReserve = 0);

} // namespace AuthorGram::Menu
