#include "authorgram/features/updates/model/version.h"

#include <QtCore/QVersionNumber>

#include <optional>

namespace AuthorGram::Updates {
namespace {

struct Version {
	QVersionNumber number;
	bool prerelease = false;
};

[[nodiscard]] std::optional<Version> Parse(QString value) {
	if (value.startsWith(u'v') || value.startsWith(u'V')) {
		value.remove(0, 1);
	}
	auto suffix = qsizetype(0);
	const auto number = QVersionNumber::fromString(value, &suffix);
	if (number.isNull()) {
		return std::nullopt;
	}
	return Version{ number.normalized(), suffix < value.size() };
}

} // namespace

bool IsNewer(const QString &candidate, const QString &current) {
	const auto left = Parse(candidate);
	const auto right = Parse(current);
	if (!left || !right) {
		return false;
	}
	const auto order = QVersionNumber::compare(left->number, right->number);
	return (order > 0)
		|| (order == 0 && right->prerelease && !left->prerelease);
}

bool IsUpdateNewer(
		const QString &candidateVersion,
		int64 candidateBuild,
		const QString &candidateCommit,
		const QString &currentVersion,
		int64 currentBuild,
		const QString &currentCommit) {
	if (IsNewer(candidateVersion, currentVersion)) {
		return true;
	}
	const auto left = Parse(candidateVersion);
	const auto right = Parse(currentVersion);
	if (!left || !right) {
		return false;
	}
	const auto order = QVersionNumber::compare(left->number, right->number);
	if (order != 0 || (!right->prerelease && left->prerelease)) {
		return false;
	}
	if (!candidateCommit.isEmpty() && !currentCommit.isEmpty()) {
		if (candidateCommit.compare(currentCommit, Qt::CaseInsensitive) == 0) {
			return false;
		}
	}
	if (candidateBuild > 0 && currentBuild > 0) {
		if (candidateBuild != currentBuild) {
			return candidateBuild > currentBuild;
		}
	} else if (candidateBuild > 0 && !currentCommit.isEmpty()) {
		return true;
	}
	return !candidateCommit.isEmpty()
		&& !currentCommit.isEmpty()
		&& (candidateCommit.compare(currentCommit, Qt::CaseInsensitive) != 0);
}

} // namespace AuthorGram::Updates
