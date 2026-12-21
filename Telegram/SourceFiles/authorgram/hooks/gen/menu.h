// Generated from proto/authorgram/settings/v1/menu.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <rpl/producer.h>

namespace AuthorGram::Hooks::Menu {

[[nodiscard]] QByteArray MenuConfig();
[[nodiscard]] rpl::producer<QByteArray> MenuConfigValue();
[[nodiscard]] bool ConfirmRepeat();
[[nodiscard]] rpl::producer<bool> ConfirmRepeatValue();
[[nodiscard]] QString QuickRatingFirst();
[[nodiscard]] rpl::producer<QString> QuickRatingFirstValue();
[[nodiscard]] QString QuickRatingSecond();
[[nodiscard]] rpl::producer<QString> QuickRatingSecondValue();

} // namespace AuthorGram::Hooks::Menu
