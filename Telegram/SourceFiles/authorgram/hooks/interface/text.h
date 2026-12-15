#pragma once

#include <QtCore/QString>

namespace AuthorGram::Interface {

[[nodiscard]] QString HalfwidthPunctuation(QString value);
[[nodiscard]] QString UiText(QString value);
void StartUiText();

} // namespace AuthorGram::Interface
