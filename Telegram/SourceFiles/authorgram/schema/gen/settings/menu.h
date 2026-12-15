// Generated from proto/authorgram/settings/v1/menu.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Menu {

[[nodiscard]] bool ValidateConfig(const QByteArray &value);

inline const auto kMenuConfig = Option<QByteArray>{
	"authorgram.messageMenu",
	Scope::Device,
	QByteArray(),
	Category::Menu,
	"lng_authorgram_menu",
	0,
	&ValidateConfig };
inline constexpr auto kConfirmRepeat = Option<bool>{
	"authorgram.confirmRepeat",
	Scope::Device,
	false,
	Category::Menu,
	"lng_authorgram_menu_confirm_repeat",
	0 };
inline const auto kQuickRatingFirst = Option<QString>{
	"authorgram.quickRatingFirst",
	Scope::Device,
	QString(),
	Category::Menu,
	"lng_authorgram_quick_rating_first",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 256));
	} };
inline const auto kQuickRatingSecond = Option<QString>{
	"authorgram.quickRatingSecond",
	Scope::Device,
	QString(),
	Category::Menu,
	"lng_authorgram_quick_rating_second",
	0,
	[](const QString &value) {
		return (value == QString())
			|| ((value.toUcs4().size() <= 256));
	} };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kMenuConfig));
	Expects(registry.Add(kConfirmRepeat));
	Expects(registry.Add(kQuickRatingFirst));
	Expects(registry.Add(kQuickRatingSecond));
}

} // namespace AuthorGram::Menu
