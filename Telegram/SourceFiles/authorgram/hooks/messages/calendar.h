#pragma once

#include <QtCore/QString>

#include <optional>

class QDate;

namespace AuthorGram::Messages {

[[nodiscard]] std::optional<QString> PersianDayOfMonth(const QDate &date);
[[nodiscard]] std::optional<QString> PersianDayOfMonthShort(
	const QDate &date);
[[nodiscard]] std::optional<QString> PersianMonth(const QDate &date);

} // namespace AuthorGram::Messages
