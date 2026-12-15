#pragma once

#include <QtCore/QString>

namespace AuthorGram::Compose {

struct MentionQuery {
	quint64 userId = 0;
	QString username;
};

[[nodiscard]] MentionQuery ParseMentionQuery(const QString &input);

} // namespace AuthorGram::Compose
