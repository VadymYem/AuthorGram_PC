#include "authorgram/ag_virustotal_ui.h"

#include "authorgram/ag_support_ui.h"
#include "authorgram/ext_host.h"
#include "base/weak_ptr.h"
#include "core/file_utilities.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_file_origin.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_widgets.h"

#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

#include <rpl/event_stream.h>

namespace AuthorGram::VirusTotal {
namespace {

constexpr auto kVtTimeoutMs = 20000;

[[nodiscard]] QString KeyFilePath() {
	return cWorkingDir() + u"tdata/authorgram/vt_key.dat"_q;
}

[[nodiscard]] QString ReadKey() {
	QFile f(KeyFilePath());
	if (!f.open(QIODevice::ReadOnly)) {
		return QString();
	}
	return QString::fromUtf8(f.read(256)).trimmed();
}

void WriteKey(const QString &key) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QFile f(KeyFilePath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(key.trimmed().toUtf8());
	}
}

[[nodiscard]] QNetworkAccessManager &Manager() {
	static QNetworkAccessManager mgr;
	return mgr;
}

} // namespace

bool HasApiKey() {
	return !ReadKey().isEmpty();
}

void SetApiKey(const QString &key) {
	WriteKey(key);
}

void ShowApiKeyBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	const auto uid = qint64(controller->session().userId().bare);
	if (!Ext::CanUseCapability(uid, Ext::Capability::VirusTotal)) {
		ShowSupportAuthorGramBox(controller);
		return;
	}
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_vt_title());
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_vt_about(),
			st::boxLabel));
		Ui::AddSkip(box->verticalLayout(), 6);
		const auto field = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			tr::lng_authorgram_vt_key_ph(),
			ReadKey()));
		box->setFocusCallback([=] { field->setFocusFast(); });
		box->addButton(tr::lng_settings_save(), [=] {
			WriteKey(field->getLastText().trimmed());
			controller->showToast(tr::lng_settings_save(tr::now));
			box->closeBox();
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

void CheckDocument(
		Window::SessionController *controller,
		not_null<HistoryItem*> item) {
	if (!controller) {
		return;
	}
	const auto uid = qint64(controller->session().userId().bare);
	if (!Ext::CanUseCapability(uid, Ext::Capability::VirusTotal)) {
		ShowSupportAuthorGramBox(controller);
		return;
	}
	const auto key = ReadKey();
	if (key.isEmpty()) {
		ShowApiKeyBox(controller);
		return;
	}
	const auto media = item->media();
	const auto document = media ? media->document() : nullptr;
	if (!document) {
		return;
	}
	const auto path = document->filepath(true);
	if (path.isEmpty()) {
		controller->showToast(tr::lng_authorgram_vt_download_first(tr::now));
		if (!document->loading()) {
			document->save(item->fullId(), QString());
		}
		return;
	}
	QFile file(path);
	if (!file.open(QIODevice::ReadOnly)) {
		controller->showToast(tr::lng_authorgram_config_read_error(tr::now));
		return;
	}
	QCryptographicHash sha(QCryptographicHash::Sha256);
	if (!sha.addData(&file)) {
		controller->showToast(tr::lng_authorgram_config_read_error(tr::now));
		return;
	}
	const auto hashHex = QString::fromLatin1(sha.result().toHex());
	controller->showToast(tr::lng_authorgram_vt_checking(tr::now));
	QNetworkRequest req(QUrl(u"https://www.virustotal.com/api/v3/files/"_q + hashHex));
	req.setTransferTimeout(kVtTimeoutMs);
	req.setRawHeader("x-apikey", key.toUtf8());
	const auto weak = base::make_weak(controller);
	const auto reply = Manager().get(req);
	QObject::connect(reply, &QNetworkReply::finished, reply, [=] {
		const auto status = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		const auto body = reply->read(1024 * 1024);
		reply->deleteLater();
		const auto ctrl = weak.get();
		if (!ctrl) {
			return;
		}
		if (status == 404) {
			ctrl->show(Box([=](not_null<Ui::GenericBox*> box) {
				box->setTitle(tr::lng_authorgram_vt_title());
				box->addRow(object_ptr<Ui::FlatLabel>(
					box,
					rpl::single(tr::lng_authorgram_vt_not_found(tr::now, lt_value, hashHex)),
					st::boxLabel));
				box->addButton(tr::lng_close(), [=] { box->closeBox(); });
			}));
			return;
		}
		const auto root = QJsonDocument::fromJson(body).object();
		const auto stats = root.value(u"data"_q).toObject()
			.value(u"attributes"_q).toObject()
			.value(u"last_analysis_stats"_q).toObject();
		const auto malicious = stats.value(u"malicious"_q).toInt();
		const auto suspicious = stats.value(u"suspicious"_q).toInt();
		const auto harmless = stats.value(u"harmless"_q).toInt();
		const auto undetected = stats.value(u"undetected"_q).toInt();
		const auto reportUrl = u"https://www.virustotal.com/gui/file/"_q + hashHex;
		const auto summary = tr::lng_authorgram_vt_result(
			tr::now,
			lt_amount, QString::number(malicious),
			lt_total, QString::number(suspicious),
			lt_value, QString::number(harmless + undetected),
			lt_text, hashHex);
		ctrl->show(Box([=](not_null<Ui::GenericBox*> box) {
			box->setTitle(tr::lng_authorgram_vt_title());
			const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
				box,
				rpl::single(summary),
				st::boxLabel));
			label->setSelectable(true);
			box->addButton(tr::lng_authorgram_vt_open_report(), [=] {
				File::OpenUrl(reportUrl);
			});
			box->addButton(tr::lng_close(), [=] { box->closeBox(); });
		}));
	});
}

} // namespace AuthorGram::VirusTotal

namespace AuthorGram::PrivacyPrefs {
namespace {

[[nodiscard]] QString PrefsPath() {
	return cWorkingDir() + u"tdata/authorgram/privacy_pro.json"_q;
}

[[nodiscard]] QJsonObject LoadObj() {
	QFile f(PrefsPath());
	if (!f.open(QIODevice::ReadOnly)) {
		return QJsonObject();
	}
	return QJsonDocument::fromJson(f.read(8192)).object();
}

void SaveObj(const QJsonObject &obj) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QFile f(PrefsPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

rpl::event_stream<bool> &ExifStream() {
	static rpl::event_stream<bool> stream;
	return stream;
}

rpl::event_stream<bool> &PhishingStream() {
	static rpl::event_stream<bool> stream;
	return stream;
}

} // namespace

bool ExifScrubEnabled() {
	return LoadObj().value(u"scrubExif"_q).toBool(false);
}

void SetExifScrubEnabled(bool enabled) {
	auto obj = LoadObj();
	obj.insert(u"scrubExif"_q, enabled);
	SaveObj(obj);
	ExifStream().fire_copy(enabled);
}

rpl::producer<bool> ExifScrubValue() {
	return rpl::single(ExifScrubEnabled()) | rpl::then(ExifStream().events());
}

bool PhishingGuardEnabled() {
	return LoadObj().value(u"phishingGuard"_q).toBool(false);
}

void SetPhishingGuardEnabled(bool enabled) {
	auto obj = LoadObj();
	obj.insert(u"phishingGuard"_q, enabled);
	SaveObj(obj);
	PhishingStream().fire_copy(enabled);
}

rpl::producer<bool> PhishingGuardValue() {
	return rpl::single(PhishingGuardEnabled())
		| rpl::then(PhishingStream().events());
}

} // namespace AuthorGram::PrivacyPrefs
