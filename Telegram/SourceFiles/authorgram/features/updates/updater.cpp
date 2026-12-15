#include "authorgram/features/updates/updater.h"

#include "authorgram/adapters/qtnetwork/manager.h"
#include "authorgram/features/updates/install_target.h"
#include "core/application.h"
#include "core/click_handler_types.h"
#include "lang/lang_keys.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/labels.h"
#include "window/window_controller.h"
#include "styles/style_layers.h"
#include "styles/style_boxes.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QProcess>
#include <QtCore/QStandardPaths>
#include <QtCore/QTextStream>
#include <QtCore/QUrl>
#include <QtGui/QDesktopServices>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

#include <cstdio>
#include <memory>

namespace AuthorGram::Updates {
namespace {

constexpr auto kMaxDownloadBytes = qint64(512) * 1024 * 1024;
constexpr auto kDownloadTimeoutMs = 10 * 60 * 1000;

[[nodiscard]] bool AllowedDownloadUrl(const QUrl &url) {
	if (!url.isValid() || url.scheme() != u"https"_q) {
		return false;
	}
	const auto host = url.host().toLower();
	return (host == u"github.com"_q)
		|| host.endsWith(u".githubusercontent.com"_q);
}

[[nodiscard]] QString SafeAssetFilename(const AvailableUpdate &update) {
	if (!update.assetName.isEmpty()
		&& !update.assetName.contains(u'/')
		&& !update.assetName.contains(u'\\')
		&& !update.assetName.contains(u"..")) {
		return update.assetName;
	}
	const auto pathName = QFileInfo(QUrl(update.download).path()).fileName();
	if (!pathName.isEmpty()) {
		return pathName;
	}
	return u"AuthorGram-update.bin"_q;
}

[[nodiscard]] QString PrepareTargetPath(const QString &fileName) {
#if defined(Q_OS_WIN)
	const auto target = CurrentInstall();
	if (target.kind == u"portable"_q) {
		const auto exePath = QCoreApplication::applicationFilePath();
		if (!exePath.isEmpty()
			&& QFileInfo(QFileInfo(exePath).absolutePath()).isWritable()) {
			return exePath + u".new"_q;
		}
	}
#elif !defined(Q_OS_MAC)
	const auto target = CurrentInstall();
	if (target.kind == u"appimage"_q || target.kind == u"portable"_q) {
		const auto appImage = qEnvironmentVariable("APPIMAGE");
		const auto exePath = (!appImage.isEmpty() && target.kind == u"appimage"_q)
			? appImage
			: QCoreApplication::applicationFilePath();
		if (!exePath.isEmpty()
			&& QFileInfo(QFileInfo(exePath).absolutePath()).isWritable()) {
			return exePath + u".new"_q;
		}
	}
	if (target.kind == u"deb"_q) {
		const auto downloads = QStandardPaths::writableLocation(
			QStandardPaths::DownloadLocation);
		if (!downloads.isEmpty() && QFileInfo(downloads).isWritable()) {
			QDir().mkpath(downloads);
			return QDir(downloads).filePath(fileName);
		}
	}
#endif // !Q_OS_WIN && !Q_OS_MAC
	const auto dirPath = QStandardPaths::writableLocation(
		QStandardPaths::TempLocation) + u"/AuthorGramUpdate"_q;
	QDir().mkpath(dirPath);
	return QDir(dirPath).filePath(fileName);
}

[[nodiscard]] QString ApplyDownloadedUpdate(
		const QString &downloadedPath,
		const AvailableUpdate &update) {
#if defined(Q_OS_WIN)
	const auto target = CurrentInstall();
	if (target.kind == u"installer"_q
		|| downloadedPath.endsWith(u"-setup.exe"_q, Qt::CaseInsensitive)) {
		if (!QProcess::startDetached(downloadedPath, { u"/SILENT"_q })) {
			return u"Could not launch the update installer."_q;
		}
		Core::Quit();
		return QString();
	}
	const auto currentExe = QDir::toNativeSeparators(
		QCoreApplication::applicationFilePath());
	const auto nextExe = QDir::toNativeSeparators(downloadedPath);
	const auto scriptPath = QDir(QStandardPaths::writableLocation(
		QStandardPaths::TempLocation)).filePath(u"ag_apply_update.cmd"_q);
	auto script = QFile(scriptPath);
	if (!script.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
		return u"Could not write the update helper script."_q;
	}
	const auto pid = QCoreApplication::applicationPid();
	auto args = QCoreApplication::arguments();
	if (!args.isEmpty()) {
		args.removeFirst();
	}
	QString argLine;
	for (const auto &arg : args) {
		auto escaped = arg;
		escaped.replace(u'"', u"\"\""_q);
		argLine += u" \"%1\""_q.arg(escaped);
	}
	QTextStream out(&script);
	out << "@echo off\r\n"
		<< "set \"PID=" << pid << "\"\r\n"
		<< "set \"SRC=" << nextExe << "\"\r\n"
		<< "set \"DST=" << currentExe << "\"\r\n"
		<< "for /L %%i in (1,1,40) do (\r\n"
		<< "  tasklist /FI \"PID eq %PID%\" 2>NUL | find /I \"%PID%\" >NUL\r\n"
		<< "  if errorlevel 1 goto apply\r\n"
		<< "  ping -n 2 127.0.0.1 >NUL\r\n"
		<< ")\r\n"
		<< ":apply\r\n"
		<< "move /Y \"%SRC%\" \"%DST%\" >NUL\r\n"
		<< "start \"\" \"%DST%\"" << argLine << "\r\n"
		<< "del \"%~f0\"\r\n";
	script.close();
	if (!QProcess::startDetached(u"cmd.exe"_q, { u"/C"_q, QDir::toNativeSeparators(scriptPath) })) {
		return u"Could not start the Windows update helper."_q;
	}
	Core::Quit();
	return QString();
#elif defined(Q_OS_MAC)
	Q_UNUSED(update);
	if (!QProcess::startDetached(u"/usr/bin/open"_q, { downloadedPath })) {
		return u"Could not open the downloaded disk image."_q;
	}
	if (const auto window = Core::App().activePrimaryWindow()) {
		window->showToast(u"Disk image mounted. Drag AuthorGram to Applications."_q);
	}
	return QString();
#else // !Q_OS_WIN && !Q_OS_MAC
	const auto target = CurrentInstall();
	if ((target.kind == u"appimage"_q || target.kind == u"portable"_q)
		&& downloadedPath.endsWith(u".new"_q)) {
		const auto appImage = qEnvironmentVariable("APPIMAGE");
		const auto destPath = (!appImage.isEmpty() && target.kind == u"appimage"_q)
			? appImage
			: QCoreApplication::applicationFilePath();
		QFile::setPermissions(
			downloadedPath,
			QFileDevice::ReadOwner
				| QFileDevice::WriteOwner
				| QFileDevice::ExeOwner
				| QFileDevice::ReadGroup
				| QFileDevice::ExeGroup
				| QFileDevice::ReadOther
				| QFileDevice::ExeOther);
		const auto fromBytes = QFile::encodeName(downloadedPath);
		const auto toBytes = QFile::encodeName(destPath);
		if (std::rename(fromBytes.constData(), toBytes.constData()) != 0) {
			QFile::remove(downloadedPath);
			return u"Could not replace the running AuthorGram binary."_q;
		}
		const auto pid = QCoreApplication::applicationPid();
		auto args = QCoreApplication::arguments();
		if (!args.isEmpty()) {
			args.removeFirst();
		}
		const auto scriptPath = QDir(QStandardPaths::writableLocation(
			QStandardPaths::TempLocation)).filePath(
				u"ag_relaunch_%1.sh"_q.arg(pid));
		auto script = QFile(scriptPath);
		if (script.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
			QTextStream out(&script);
			out << "#!/bin/sh\n"
				<< "PID=" << pid << "\n"
				<< "i=0\n"
				<< "while kill -0 \"$PID\" 2>/dev/null && [ \"$i\" -lt 75 ]; do\n"
				<< "  sleep 0.2\n"
				<< "  i=$((i + 1))\n"
				<< "done\n"
				<< "rm -f \"$0\"\n"
				<< "exec \"$@\"\n";
			script.close();
			QFile::setPermissions(
				scriptPath,
				QFileDevice::ReadOwner
					| QFileDevice::WriteOwner
					| QFileDevice::ExeOwner);
			auto scriptArgs = QStringList{ scriptPath, destPath };
			scriptArgs.append(args);
			if (QProcess::startDetached(u"/bin/sh"_q, scriptArgs)) {
				Core::Quit();
				return QString();
			}
		}
		if (!QProcess::startDetached(destPath, args)) {
			return u"Updated binary, but could not relaunch AuthorGram."_q;
		}
		Core::Quit();
		return QString();
	}
	if (target.kind == u"deb"_q
		&& downloadedPath.endsWith(u".deb"_q, Qt::CaseInsensitive)
		&& QFile::exists(u"/usr/bin/pkexec"_q)
		&& QProcess::startDetached(
			u"/usr/bin/pkexec"_q,
			{ u"apt-get"_q, u"install"_q, u"-y"_q, u"--reinstall"_q, downloadedPath })) {
		if (const auto window = Core::App().activePrimaryWindow()) {
			window->showToast(
				u"Installing .deb package (your tdata is preserved). Restart after installation completes."_q);
		}
		return QString();
	}
	const auto dirUrl = QUrl::fromLocalFile(QFileInfo(downloadedPath).absolutePath());
	QDesktopServices::openUrl(dirUrl);
	if (const auto window = Core::App().activePrimaryWindow()) {
		window->showToast(
			u"Update package downloaded: %1 (install with: sudo apt install %2)"_q.arg(
				SafeAssetFilename(update),
				downloadedPath));
	}
	return QString();
#endif // !Q_OS_WIN && !Q_OS_MAC
}

} // namespace

bool CanSelfUpdate(const AvailableUpdate &update) {
	return AllowedDownloadUrl(QUrl(update.download));
}

void ShowUpdateDialog(
		gsl::not_null<Window::Controller*> window,
		const AvailableUpdate &update) {
	window->show(Box([=](not_null<Ui::GenericBox*> box) {
		auto titleVersion = update.version;
		if (update.buildNumber > 0) {
			titleVersion += u" (build %1)"_q.arg(update.buildNumber);
		}
		box->setTitle(rpl::single(u"AuthorGram "_q + titleVersion));
		auto header = u"Installed: %1\nAvailable: v%2"_q.arg(
			FormattedAppVersion(),
			update.version);
		if (update.buildNumber > 0) {
			header += u" · build %1"_q.arg(update.buildNumber);
		}
		if (!update.commit.isEmpty()) {
			header += u" (%1)"_q.arg(update.commit.left(7));
		}
		if (!update.sha256.isEmpty()) {
			header += u"\nSHA-256 verified before install"_q;
		}
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			rpl::single(header),
			st::boxLabel));
		const auto notes = update.notes.trimmed().isEmpty()
			? tr::lng_authorgram_update_available(
				tr::now,
				lt_version,
				update.version)
			: update.notes.trimmed().left(4000);
		const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			rpl::single(notes),
			st::boxLabel));
		label->setSelectable(true);
		if (CanSelfUpdate(update)) {
			const auto actionLabel = (CurrentInstall().kind == u"deb"_q)
				? u"Download & Install .deb"_q
				: u"Update & Restart"_q;
			box->addButton(rpl::single(actionLabel), [=] {
				box->closeBox();
				StartDownloadAndInstall(update);
			});
		}
		box->addButton(tr::lng_cancel(), [=] {
			box->closeBox();
		});
		if (!update.page.isEmpty()) {
			box->addLeftButton(rpl::single(u"GitHub"_q), [=] {
				UrlClickHandler::Open(update.page);
			});
		}
	}));
}

void DownloadAndInstall(
		const AvailableUpdate &update,
		Fn<void(int percent)> onProgress,
		Fn<void(QString error)> onFinished) {
	const auto url = QUrl(update.download);
	if (!AllowedDownloadUrl(url)) {
		if (onFinished) {
			onFinished(u"Invalid GitHub update URL."_q);
		}
		return;
	}
	const auto safeName = SafeAssetFilename(update);
	const auto targetPath = PrepareTargetPath(safeName);
	auto file = std::make_shared<QFile>(targetPath);
	if (!file->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		if (onFinished) {
			onFinished(u"Cannot write temporary update file."_q);
		}
		return;
	}
	auto hasher = std::make_shared<QCryptographicHash>(
		QCryptographicHash::Sha256);
	auto bytesWritten = std::make_shared<qint64>(0);
	auto aborted = std::make_shared<bool>(false);

	auto request = QNetworkRequest(url);
	request.setAttribute(
		QNetworkRequest::RedirectPolicyAttribute,
		QNetworkRequest::NoLessSafeRedirectPolicy);
	request.setRawHeader("User-Agent", "AuthorGram");
	request.setTransferTimeout(kDownloadTimeoutMs);

	const auto reply = Adapters::SharedNetwork().get(request);
	QObject::connect(reply, &QNetworkReply::readyRead, reply, [=] {
		const auto chunk = reply->readAll();
		if (chunk.isEmpty()) {
			return;
		}
		if ((*bytesWritten + chunk.size()) > kMaxDownloadBytes) {
			*aborted = true;
			reply->abort();
			return;
		}
		if (file->write(chunk) != chunk.size()) {
			*aborted = true;
			reply->abort();
			return;
		}
		*bytesWritten += chunk.size();
		hasher->addData(chunk);
	});
	QObject::connect(
		reply,
		&QNetworkReply::downloadProgress,
		reply,
		[=](qint64 received, qint64 total) {
			const auto effectiveTotal = (total > 0) ? total : update.size;
			if (effectiveTotal > 0 && onProgress) {
				const auto pct = int(qBound(
					qint64(0),
					(received * 100) / effectiveTotal,
					qint64(99)));
				onProgress(pct);
			}
		});
	QObject::connect(reply, &QNetworkReply::finished, reply, [=] {
		reply->deleteLater();
		const auto tail = reply->readAll();
		if (!tail.isEmpty() && !*aborted) {
			if ((*bytesWritten + tail.size()) <= kMaxDownloadBytes
				&& file->write(tail) == tail.size()) {
				*bytesWritten += tail.size();
				hasher->addData(tail);
			} else {
				*aborted = true;
			}
		}
		file->flush();
		file->close();

		if (*aborted || reply->error() != QNetworkReply::NoError || *bytesWritten <= 0) {
			QFile::remove(targetPath);
			if (onFinished) {
				onFinished(u"Failed to download the update package."_q);
			}
			return;
		}
		if (update.size > 0 && *bytesWritten != update.size) {
			QFile::remove(targetPath);
			if (onFinished) {
				onFinished(u"Downloaded file size mismatch."_q);
			}
			return;
		}
		if (!update.sha256.isEmpty()) {
			const auto digest = QString::fromLatin1(
				hasher->result().toHex()).toLower();
			if (digest != update.sha256.toLower()) {
				QFile::remove(targetPath);
				if (onFinished) {
					onFinished(u"SHA-256 verification failed for update package."_q);
				}
				return;
			}
		}
		ReportUpdateInstalling();
		const auto installError = ApplyDownloadedUpdate(targetPath, update);
		if (onFinished) {
			onFinished(installError);
		}
	});
}

} // namespace AuthorGram::Updates
