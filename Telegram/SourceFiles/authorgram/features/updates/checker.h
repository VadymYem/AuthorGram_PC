#pragma once

#include "base/basic_types.h"

#include <rpl/producer.h>

#include <optional>

namespace AuthorGram::Updates {

struct AvailableUpdate {
	QString id;
	QString version;
	QString page;
	QString download;
	QString assetName;
	QString sha256;
	int64 size = 0;
	QString notes;
	int64 buildNumber = 0;
	QString commit;

	friend inline bool operator==(
		const AvailableUpdate &,
		const AvailableUpdate &) = default;
};

enum class CheckResult {
	UpToDate,
	Available,
	Failed,
};

enum class Status {
	Unknown,
	Checking,
	UpToDate,
	Available,
	Downloading,
	Installing,
	Failed,
	Managed,
};

struct UpdateState {
	Status status = Status::Unknown;
	std::optional<AvailableUpdate> update;
	int progress = 0;
	QString error;

	friend inline bool operator==(
		const UpdateState &,
		const UpdateState &) = default;
};

void StartUpdateChecks();

[[nodiscard]] bool UpdateChecksAvailable();
[[nodiscard]] QString FormattedAppVersion();
[[nodiscard]] QString ReleasesUrl();
void CheckForUpdatesNow(Fn<void(CheckResult)> done);
void StartDownloadAndInstall(const AvailableUpdate &update);
void ShowAvailableUpdateDialog();
void ReportUpdateProgress(int percent);
void ReportUpdateInstalling();
void ReportUpdateFinished(const QString &error);
[[nodiscard]] rpl::producer<UpdateState> StateValue();

} // namespace AuthorGram::Updates
