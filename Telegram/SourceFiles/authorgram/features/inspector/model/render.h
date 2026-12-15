#pragma once

#include "authorgram/features/inspector/model/tl_tree.h"

#include <QtCore/QByteArray>

namespace AuthorGram::Inspector {

[[nodiscard]] QString RenderText(const Node &root);
[[nodiscard]] QByteArray RenderJson(const Node &root);
[[nodiscard]] QString Humanize(const QString &name);

} // namespace AuthorGram::Inspector
