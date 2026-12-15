#pragma once

#include <QtCore/QString>

namespace AuthorGram::Media {

[[nodiscard]] QString DownloadFolderName(const QString &name, quint64 id);

} // namespace AuthorGram::Media
