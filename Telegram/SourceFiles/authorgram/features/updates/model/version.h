#pragma once

#include "base/basic_types.h"

#include <QtCore/QString>

namespace AuthorGram::Updates {

// A suffix after the numbers, as in 7.3-beta, marks a pre-release.
[[nodiscard]] bool IsNewer(const QString &candidate, const QString &current);

[[nodiscard]] bool IsUpdateNewer(
	const QString &candidateVersion,
	int64 candidateBuild,
	const QString &candidateCommit,
	const QString &currentVersion,
	int64 currentBuild,
	const QString &currentCommit);

} // namespace AuthorGram::Updates
