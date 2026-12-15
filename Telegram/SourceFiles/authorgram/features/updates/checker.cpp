#include "authorgram/features/updates/checker.h"
#include "authorgram/adapters/qtnetwork/manager.h"

#include "authorgram/core/build_flags.h"
#include "authorgram/core/build_info.h"

#include "authorgram/features/updates/install_target.h"
#include "authorgram/features/updates/model/manifest.h"
#include "authorgram/features/updates/model/version.h"
#include "authorgram/features/updates/updater.h"
#include "authorgram/hooks/gen/interface.h"
#include "core/application.h"
#include "core/version.h"
#include "lang/lang_keys.h"
#include "window/window_controller.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QPointer>
#include <QtCore/QTimer>
#include <QtNetwork/QNetworkReply>

#include <string_view>

namespace AuthorGram::Updates {
namespace {

constexpr auto kFirstCheckDelay = 30 * 1000;
constexpr auto kCheckInterval = 24 * 60 * 60 * 1000;
constexpr auto kRequestTimeout = 30 * 1000;
constexpr auto kToastDuration = crl::time(12000);
constexpr auto kMaximumResponse = qint64(512 * 1024);
constexpr auto kReleases = "https://github.com/VadymYem/AuthorGram_PC/releases/";
constexpr auto kApiLatest = "https://api.github.com/repos/VadymYem/AuthorGram_PC/releases/latest";

[[nodiscard]] int64 CurrentBuildNumber() {
	bool ok = false;
	const auto parsed = QString::fromLatin1(kBuildNumber).toLongLong(&ok);
	return ok ? parsed : 0;
}

[[nodiscard]] bool FollowsNightly() {
	return (std::string_view(kBuildChannel) == "nightly")
		&& (std::string_view(kBuildCommit).size() == 40);
}

[[nodiscard]] QString Releases(const QString &path) {
	return QString::fromLatin1(kReleases) + path;
}

[[nodiscard]] QString ExpectedAssetName(
		const InstallTarget &target,
		const QString &arch) {
	if (target.os == u"windows"_q) {
		return u"AuthorGram-windows-%1-%2.exe"_q.arg(
			arch,
			(target.kind == u"installer"_q) ? u"setup"_q : u"portable"_q);
	} else if (target.os == u"macos"_q) {
		return u"AuthorGram-macos-%1.dmg"_q.arg(arch);
	}
	if (target.kind == u"appimage"_q) {
		return u"AuthorGram-linux-%1.AppImage"_q.arg(arch);
	} else if (target.kind == u"deb"_q) {
		return (arch == u"x86_64"_q)
			? u"AuthorGram-linux-amd64.deb"_q
			: u"AuthorGram-linux-%1.deb"_q.arg(arch);
	} else if (target.kind == u"rpm"_q) {
		return u"AuthorGram-linux-%1.rpm"_q.arg(arch);
	} else if (target.kind == u"flatpak"_q || target.kind == u"snap"_q) {
		return u"AuthorGram-linux-%1.%2"_q.arg(arch, target.kind);
	} else if (target.kind == u"pacman"_q) {
		return u"AuthorGram-linux-%1.pkg.tar.zst"_q.arg(arch);
	}
	return u"AuthorGram-linux-%1-portable"_q.arg(arch);
}

[[nodiscard]] std::optional<AvailableUpdate> ParseGitHubReleaseApi(
		const QByteArray &json) {
	const auto root = QJsonDocument::fromJson(json).object();
	const auto tag = root.value(u"tag_name"_q).toString();
	if (tag.isEmpty() || root.value(u"draft"_q).toBool()
		|| root.value(u"prerelease"_q).toBool()) {
		return std::nullopt;
	}
	auto version = tag;
	if (version.startsWith(u'v') || version.startsWith(u'V')) {
		version.remove(0, 1);
	}
	const auto commitish = root.value(u"target_commitish"_q).toString();
	const auto commit = (commitish.size() == 40) ? commitish : QString();
	if (!IsUpdateNewer(
			version,
			0,
			commit,
			QString::fromLatin1(AppVersionStr),
			CurrentBuildNumber(),
			QString::fromLatin1(kBuildCommit))) {
		return std::nullopt;
	}
	const auto target = CurrentInstall();
	const auto exactName = ExpectedAssetName(target, target.arch);
	const auto altDebName = (target.os == u"linux"_q && target.kind == u"deb"_q)
		? u"AuthorGram-linux-%1.deb"_q.arg(target.arch)
		: QString();
	const auto universalName = (target.os == u"macos"_q)
		? ExpectedAssetName(target, u"universal"_q)
		: QString();

	QString chosenName;
	QString chosenUrl;
	QString chosenSha;
	int64 chosenSize = 0;

	const auto assets = root.value(u"assets"_q).toArray();
	for (const auto &passName : { exactName, altDebName, universalName }) {
		if (passName.isEmpty() || !chosenUrl.isEmpty()) {
			continue;
		}
		for (const auto &entry : assets) {
			const auto obj = entry.toObject();
			if (obj.value(u"name"_q).toString() == passName) {
				chosenName = passName;
				chosenUrl = obj.value(u"browser_download_url"_q).toString();
				chosenSize = int64(obj.value(u"size"_q).toDouble());
				const auto digest = obj.value(u"digest"_q).toString();
				if (digest.startsWith(u"sha256:"_q)) {
					chosenSha = digest.mid(7).toLower();
				}
				break;
			}
		}
	}
	const auto page = root.value(u"html_url"_q).toString();
	return AvailableUpdate{
		.id = commit.isEmpty() ? tag : u"%1:%2"_q.arg(tag, commit.left(7)),
		.version = version,
		.page = page.isEmpty() ? Releases(u"tag/"_q + tag) : page,
		.download = chosenUrl,
		.assetName = chosenName,
		.sha256 = chosenSha,
		.size = chosenSize,
		.notes = root.value(u"body"_q).toString(),
		.commit = commit,
	};
}

[[nodiscard]] TextWithEntities AvailableText(const AvailableUpdate &update) {
	const auto versionLabel = (update.buildNumber > 0)
		? u"%1 (build %2)"_q.arg(update.version).arg(update.buildNumber)
		: update.version;
	const auto page = tr::link(versionLabel, update.page);
	if (update.download.isEmpty()) {
		return tr::lng_authorgram_update_available(
			tr::now,
			lt_version,
			page,
			tr::marked);
	}
	return tr::lng_authorgram_update_download(
		tr::now,
		lt_version,
		page,
		lt_link,
		tr::link(tr::lng_authorgram_update_download_link(tr::now), update.download),
		tr::marked);
}

[[nodiscard]] std::optional<AvailableUpdate> NewRelease(
		const ReleaseManifest &manifest) {
	const auto currentBuild = CurrentBuildNumber();
	const auto currentCommit = QString::fromLatin1(kBuildCommit);
	const auto newer = FollowsNightly()
		? (manifest.channel == u"nightly"_q
			&& manifest.commit != currentCommit)
		: (manifest.channel == u"release"_q
			&& IsUpdateNewer(
				manifest.version,
				manifest.buildNumber,
				manifest.commit,
				QString::fromLatin1(AppVersionStr),
				currentBuild,
				currentCommit));
	if (!newer) {
		return std::nullopt;
	}
	const auto asset = ChooseAsset(manifest, CurrentInstall());
	const auto updateId = FollowsNightly()
		? manifest.commit
		: u"%1:%2:%3"_q.arg(
			manifest.tag,
			QString::number(manifest.buildNumber),
			manifest.commit.left(7));
	return AvailableUpdate{
		.id = updateId,
		.version = FollowsNightly()
			? u"Nightly (%1)"_q.arg(manifest.commit.left(7))
			: manifest.version,
		.page = Releases(u"tag/"_q + manifest.tag),
		.download = asset ? asset->url : QString(),
		.assetName = asset ? asset->name : QString(),
		.sha256 = asset ? asset->sha256 : QString(),
		.size = asset ? asset->size : 0,
		.notes = manifest.notes,
		.buildNumber = manifest.buildNumber,
		.commit = manifest.commit,
	};
}

class Checker final : public QObject {
public:
	explicit Checker(QObject *parent) : QObject(parent) {
		connect(&_timer, &QTimer::timeout, this, [=] {
			_timer.setInterval(kCheckInterval);
			if (Hooks::Interface::CheckUpdates()) {
				request(nullptr);
			}
		});
		_timer.start(kFirstCheckDelay);
	}

	void request(Fn<void(CheckResult)> done) {
		if (done) {
			_waiting.push_back(std::move(done));
		} else {
			_announce = true;
		}
		if (_reply) {
			return;
		}
		const auto currentStatus = _state.current().status;
		if (currentStatus == Status::Downloading
			|| currentStatus == Status::Installing) {
			return;
		}
		_state = UpdateState{
			.status = Status::Checking,
			.update = _state.current().update,
		};
		_reply = Adapters::Download({
			.url = QUrl(Releases(FollowsNightly()
				? u"download/nightly/release.json"_q
				: u"latest/download/release.json"_q)),
			.maximumSize = kMaximumResponse,
			.timeout = kRequestTimeout,
		}, crl::guard(this, [=](std::optional<QByteArray> body) {
			finishedManifest(std::move(body));
		}));
	}

	void startInstall(const AvailableUpdate &update) {
		const auto current = _state.current().status;
		if (current == Status::Downloading || current == Status::Installing) {
			return;
		}
		_state = UpdateState{
			.status = Status::Downloading,
			.update = update,
			.progress = 0,
		};
		DownloadAndInstall(
			update,
			crl::guard(this, [=](int percent) {
				setProgress(percent);
			}),
			crl::guard(this, [=](QString error) {
				setFinished(error);
			}));
	}

	void setProgress(int percent) {
		const auto current = _state.current();
		if (current.status != Status::Downloading) {
			return;
		}
		_state = UpdateState{
			.status = Status::Downloading,
			.update = current.update,
			.progress = percent,
		};
	}

	void setInstalling() {
		const auto current = _state.current();
		_state = UpdateState{
			.status = Status::Installing,
			.update = current.update,
			.progress = 100,
		};
	}

	void setFinished(const QString &error) {
		const auto current = _state.current();
		if (error.isEmpty()) {
			_state = UpdateState{
				.status = current.update ? Status::Available : Status::UpToDate,
				.update = current.update,
			};
			return;
		}
		_state = UpdateState{
			.status = current.update ? Status::Available : Status::Failed,
			.update = current.update,
			.error = error,
		};
		if (const auto window = Core::App().activePrimaryWindow()) {
			window->showToast(error);
		}
	}

	void showDialog() {
		if (const auto &update = _state.current().update) {
			if (const auto window = Core::App().activePrimaryWindow()) {
				ShowUpdateDialog(window, *update);
			}
		}
	}

	[[nodiscard]] rpl::producer<UpdateState> state() const {
		return _state.value();
	}

private:
	void finishedManifest(std::optional<QByteArray> body) {
		_reply = nullptr;
		const auto manifest = body ? ParseManifest(*body) : std::nullopt;
		if (manifest) {
			completeCheck(true, NewRelease(*manifest));
			return;
		}
		if (!FollowsNightly()) {
			_reply = Adapters::Download({
				.url = QUrl(QString::fromLatin1(kApiLatest)),
				.maximumSize = kMaximumResponse,
				.timeout = kRequestTimeout,
				.headers = {
					{ "Accept", "application/vnd.github+json" },
				},
			}, crl::guard(this, [=](std::optional<QByteArray> apiBody) {
				finishedApiFallback(std::move(apiBody));
			}));
			return;
		}
		completeCheck(false, std::nullopt);
	}

	void finishedApiFallback(std::optional<QByteArray> body) {
		_reply = nullptr;
		if (!body) {
			completeCheck(false, std::nullopt);
			return;
		}
		const auto obj = QJsonDocument::fromJson(*body).object();
		if (obj.value(u"tag_name"_q).toString().isEmpty()) {
			completeCheck(false, std::nullopt);
			return;
		}
		completeCheck(true, ParseGitHubReleaseApi(*body));
	}

	void completeCheck(bool ok, std::optional<AvailableUpdate> update) {
		const auto result = !ok
			? CheckResult::Failed
			: update
			? CheckResult::Available
			: CheckResult::UpToDate;
		_state = UpdateState{
			.status = !ok
				? Status::Failed
				: update
				? Status::Available
				: Status::UpToDate,
			.update = ok ? update : _state.current().update,
		};
		const auto manual = !_waiting.empty();
		const auto announce = base::take(_announce);
		if (update && (manual || (announce && update->id != _announced))) {
			_announced = update->id;
			if (const auto window = Core::App().activePrimaryWindow()) {
				window->showToast(AvailableText(*update), kToastDuration);
				ShowUpdateDialog(window, *update);
			}
		}
		for (const auto &done : base::take(_waiting)) {
			done(result);
		}
	}

	QTimer _timer;
	QPointer<QNetworkReply> _reply;
	std::vector<Fn<void(CheckResult)>> _waiting;
	rpl::variable<UpdateState> _state;
	QString _announced;
	bool _announce = false;

};

QPointer<Checker> Instance;

} // namespace

void StartUpdateChecks() {
	if (!kSystemPackage && !Instance) {
		Instance = new Checker(&Core::App());
	}
}

bool UpdateChecksAvailable() {
	return Instance != nullptr;
}

QString FormattedAppVersion() {
	auto result = u"v%1"_q.arg(QString::fromLatin1(AppVersionStr));
	const auto build = CurrentBuildNumber();
	const auto commit = QString::fromLatin1(kBuildCommit);
	auto parts = QStringList();
	if (build > 0) {
		parts.append(u"build %1"_q.arg(build));
	}
	if (commit.size() >= 7) {
		parts.append(commit.left(7));
	}
	if (!parts.isEmpty()) {
		result += u" (%1)"_q.arg(parts.join(u" \u00B7 "_q));
	}
	return result;
}

QString ReleasesUrl() {
	return Releases(QString());
}

void CheckForUpdatesNow(Fn<void(CheckResult)> done) {
	if (Instance) {
		Instance->request(std::move(done));
	} else if (done) {
		done(CheckResult::Failed);
	}
}

void StartDownloadAndInstall(const AvailableUpdate &update) {
	if (Instance) {
		Instance->startInstall(update);
	}
}

void ShowAvailableUpdateDialog() {
	if (Instance) {
		Instance->showDialog();
	}
}

void ReportUpdateProgress(int percent) {
	if (Instance) {
		Instance->setProgress(percent);
	}
}

void ReportUpdateInstalling() {
	if (Instance) {
		Instance->setInstalling();
	}
}

void ReportUpdateFinished(const QString &error) {
	if (Instance) {
		Instance->setFinished(error);
	}
}

rpl::producer<UpdateState> StateValue() {
	if (!Instance) {
		return rpl::single(UpdateState{
			.status = kSystemPackage ? Status::Managed : Status::Unknown,
		});
	}
	return Instance->state();
}

} // namespace AuthorGram::Updates
