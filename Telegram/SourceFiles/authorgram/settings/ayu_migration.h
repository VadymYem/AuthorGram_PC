#pragma once

#include <QtCore/QByteArray>
#include <QtCore/QJsonObject>
#include <QtCore/QStringList>

namespace AuthorGram {

struct AyuMigration {
	QByteArray settings;
	QStringList skippedKeys;
};

[[nodiscard]] AyuMigration MigrateAyuSettings(
	const QJsonObject &source,
	quint64 userId);

} // namespace AuthorGram
