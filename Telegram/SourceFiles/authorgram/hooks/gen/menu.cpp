// Generated from proto/authorgram/settings/v1/menu.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/menu.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/menu.h"

namespace AuthorGram::Hooks::Menu {

QByteArray MenuConfig() {
	return ForDevice().Get(AuthorGram::Menu::kMenuConfig);
}

rpl::producer<QByteArray> MenuConfigValue() {
	return ForDevice().Value(AuthorGram::Menu::kMenuConfig);
}

bool ConfirmRepeat() {
	return ForDevice().Get(AuthorGram::Menu::kConfirmRepeat);
}

rpl::producer<bool> ConfirmRepeatValue() {
	return ForDevice().Value(AuthorGram::Menu::kConfirmRepeat);
}

QString QuickRatingFirst() {
	return ForDevice().Get(AuthorGram::Menu::kQuickRatingFirst);
}

rpl::producer<QString> QuickRatingFirstValue() {
	return ForDevice().Value(AuthorGram::Menu::kQuickRatingFirst);
}

QString QuickRatingSecond() {
	return ForDevice().Get(AuthorGram::Menu::kQuickRatingSecond);
}

rpl::producer<QString> QuickRatingSecondValue() {
	return ForDevice().Value(AuthorGram::Menu::kQuickRatingSecond);
}

} // namespace AuthorGram::Hooks::Menu
