#include "authorgram/ag_analytics.h"

#include "base/basic_types.h"
#include "core/version.h"
#include "authorgram/adapters/qtnetwork/manager.h"
#include "authorgram/core/build_info.h"
#include "authorgram/features/updates/install_target.h"
#include "settings.h"

#include <rpl/variable.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QLocale>
#include <QtCore/QSaveFile>
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtCore/QUrlQuery>
#include <QtCore/QUuid>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

namespace AuthorGram::Analytics {
namespace {

constexpr auto kMeasurementId = "G-6LN7QL6SP2";
constexpr auto kCollectEndpoint = "https://www.google-analytics.com/g/collect";
constexpr auto kPageLocation = "https://authorche.top/authorgram";
constexpr auto kPageTitle = "AuthorGram Desktop";
constexpr auto kInitialDelayMs = 15 * 1000;
constexpr auto kDailyIntervalMs = 24 * 60 * 60 * 1000;
constexpr auto kRequestTimeoutMs = 10 * 1000;

struct State {
	bool loaded = false;
	bool started = false;
	QString clientId;
	qint64 sessionId = 0;
	qint64 sessionCount = 0;
	rpl::variable<bool> enabled = true;
};

State &Storage() {
	static auto state = State();
	return state;
}

[[nodiscard]] QString StatePath() {
	return cWorkingDir() + u"tdata/authorgram/analytics_state.json"_q;
}

void SaveState() {
	const auto &state = Storage();
	const auto path = StatePath();
	if (!QDir().mkpath(QFileInfo(path).absolutePath())) {
		return;
	}

	auto root = QJsonObject();
	root.insert(u"enabled"_q, state.enabled.current());
	root.insert(u"client_id"_q, state.clientId);
	root.insert(u"session_count"_q, state.sessionCount);

	auto file = QSaveFile(path);
	if (!file.open(QIODevice::WriteOnly)) {
		return;
	}
	const auto payload = QJsonDocument(root).toJson(QJsonDocument::Compact);
	if (file.write(payload) != payload.size()) {
		return;
	}
	[[maybe_unused]] const auto committed = file.commit();
}

void EnsureLoaded() {
	auto &state = Storage();
	if (state.loaded) {
		return;
	}
	state.loaded = true;

	auto needsSave = false;
	auto file = QFile(StatePath());
	if (file.open(QIODevice::ReadOnly)) {
		const auto doc = QJsonDocument::fromJson(file.readAll());
		if (doc.isObject()) {
			const auto obj = doc.object();
			if (obj.contains(u"enabled"_q) && obj.value(u"enabled"_q).isBool()) {
				state.enabled = obj.value(u"enabled"_q).toBool();
			}
			const auto cid = obj.value(u"client_id"_q).toString().trimmed();
			if (!cid.isEmpty()) {
				state.clientId = cid;
			}
			const auto count = obj.value(u"session_count"_q).toInteger(0);
			if (count > 0) {
				state.sessionCount = count;
			}
		}
	}
	if (state.clientId.isEmpty()) {
		state.clientId = QUuid::createUuid().toString(QUuid::WithoutBraces);
		needsSave = true;
	}
	if (needsSave) {
		SaveState();
	}
}

void SendEvent(const QString &eventName) {
	EnsureLoaded();
	const auto &state = Storage();
	if (!state.enabled.current()) {
		return;
	}

	const auto target = AuthorGram::Updates::CurrentInstall();
	auto query = QUrlQuery();
	query.addQueryItem(u"v"_q, u"2"_q);
	query.addQueryItem(u"tid"_q, QString::fromLatin1(kMeasurementId));
	query.addQueryItem(u"cid"_q, state.clientId);
	query.addQueryItem(u"sid"_q, QString::number(state.sessionId));
	query.addQueryItem(u"sct"_q, QString::number(state.sessionCount));
	query.addQueryItem(u"seg"_q, u"1"_q);
	query.addQueryItem(u"en"_q, eventName);
	query.addQueryItem(u"dl"_q, QString::fromLatin1(kPageLocation));
	query.addQueryItem(u"dt"_q, QString::fromLatin1(kPageTitle));
	query.addQueryItem(
		u"ul"_q,
		QLocale::system().bcp47Name().toLower());
	query.addQueryItem(u"ep.platform"_q, target.os);
	query.addQueryItem(u"ep.arch"_q, target.arch);
	query.addQueryItem(u"ep.install_kind"_q, target.kind);
	query.addQueryItem(
		u"ep.app_version"_q,
		QString::fromLatin1(AppVersionStr));
	query.addQueryItem(
		u"ep.build_channel"_q,
		QString::fromLatin1(AuthorGram::kBuildChannel));

	auto url = QUrl(QString::fromLatin1(kCollectEndpoint));
	url.setQuery(query);

	auto request = QNetworkRequest(url);
	request.setTransferTimeout(kRequestTimeoutMs);
	request.setHeader(
		QNetworkRequest::ContentTypeHeader,
		QByteArray("text/plain;charset=UTF-8"));
	request.setHeader(
		QNetworkRequest::UserAgentHeader,
		QByteArray("AuthorGram/") + QByteArray(AppVersionStr));

	const auto reply = AuthorGram::Adapters::SharedNetwork().post(
		request,
		QByteArray());
	if (!reply) {
		return;
	}
	QObject::connect(reply, &QNetworkReply::finished, reply, [reply] {
		reply->deleteLater();
	});
}

} // namespace

void Start() {
	EnsureLoaded();
	auto &state = Storage();
	if (state.started) {
		return;
	}
	state.started = true;
	state.sessionId = QDateTime::currentSecsSinceEpoch();
	state.sessionCount += 1;
	SaveState();

	const auto app = QCoreApplication::instance();
	QTimer::singleShot(kInitialDelayMs, app, [] {
		SendEvent(u"app_launch"_q);
	});

	const auto timer = new QTimer(app);
	timer->setInterval(kDailyIntervalMs);
	QObject::connect(timer, &QTimer::timeout, app, [] {
		SendEvent(u"app_active"_q);
	});
	timer->start();
}

bool IsEnabled() {
	EnsureLoaded();
	return Storage().enabled.current();
}

void SetEnabled(bool enabled) {
	EnsureLoaded();
	auto &state = Storage();
	if (state.enabled.current() == enabled) {
		return;
	}
	state.enabled = enabled;
	SaveState();
}

rpl::producer<bool> EnabledValue() {
	EnsureLoaded();
	return Storage().enabled.value();
}

} // namespace AuthorGram::Analytics
