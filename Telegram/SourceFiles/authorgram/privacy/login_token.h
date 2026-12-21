#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QString>

#include <optional>

namespace AuthorGram::Privacy {

[[nodiscard]] std::optional<QByteArray> ParseLoginToken(const QString &text);

} // namespace AuthorGram::Privacy
