#include "authorgram/hooks/menu/scrollable_popup.h"

#include "ui/widgets/popup_menu.h"

#include <QtGui/QCursor>
#include <QtGui/QGuiApplication>
#include <QtGui/QScreen>
#include <QtGui/QWindow>
#include <QtWidgets/QWidget>

#include <algorithm>

namespace AuthorGram::Menu {
namespace {

[[nodiscard]] int AvailableScreenHeight(QWidget *parent) {
	if (parent) {
		if (const auto win = parent->window()) {
			if (const auto handle = win->windowHandle()) {
				if (const auto screen = handle->screen()) {
					return screen->availableGeometry().height();
				}
			}
		}
	}
	if (const auto screen = QGuiApplication::screenAt(QCursor::pos())) {
		return screen->availableGeometry().height();
	}
	if (const auto screen = QGuiApplication::primaryScreen()) {
		return screen->availableGeometry().height();
	}
	return 720;
}

[[nodiscard]] style::PopupMenu MakeScrollablePopupStyle(
		QWidget *parent,
		const style::PopupMenu &base,
		int extraVerticalReserve) {
	auto copy = base;
	const auto avail = AvailableScreenHeight(parent);
	const auto maxH = std::clamp(avail - 112 - extraVerticalReserve, 240, 760);
	if (copy.maxHeight == 0 || copy.maxHeight > maxH) {
		copy.maxHeight = maxH;
	}
	return copy;
}

struct ScrollablePopupStyleHolder {
	style::PopupMenu menuStyle;
};

class ScrollablePopupMenu final
	: private ScrollablePopupStyleHolder
	, public Ui::PopupMenu {
public:
	ScrollablePopupMenu(
		QWidget *parent,
		const style::PopupMenu &base,
		int extraVerticalReserve)
	: ScrollablePopupStyleHolder{
		MakeScrollablePopupStyle(parent, base, extraVerticalReserve),
	}
	, Ui::PopupMenu(parent, menuStyle) {
	}

};

} // namespace

base::unique_qptr<Ui::PopupMenu> CreateScrollablePopupMenu(
		QWidget *parent,
		const style::PopupMenu &st,
		int extraVerticalReserve) {
	return base::make_unique_q<ScrollablePopupMenu>(
		parent,
		st,
		extraVerticalReserve);
}

} // namespace AuthorGram::Menu
