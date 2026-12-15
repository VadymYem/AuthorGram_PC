#pragma once

#include "base/basic_types.h"
#include "authorgram/hooks/menu/selection.h"

#include <vector>

class HistoryItem;
struct FullMsgId;

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Menu {

struct Context {
	not_null<Ui::PopupMenu*> menu;
	HistoryItem *item = nullptr;
	not_null<Window::SessionController*> controller;
	const std::vector<FullMsgId> &selected;
	SelectionTarget selection;
};

using Contributor = Fn<void(const Context &context)>;

void AddContributor(Contributor contributor);
void Contribute(const Context &context);

} // namespace AuthorGram::Menu
