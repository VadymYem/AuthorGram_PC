#include "authorgram/ag_voice_store.h"

#include "core/application.h"
#include "data/data_session.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"
#include "speech/speech_catalog.h"
#include "speech/speech_settings.h"
#include "speech/speech_store.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

namespace AuthorGram::VoiceStore {
namespace {

constexpr auto kVoiceTimeoutMs = 60000;

[[nodiscard]] QString ConfigPath() {
	return cWorkingDir() + u"tdata/authorgram/voice_providers.json"_q;
}

[[nodiscard]] QNetworkAccessManager &Manager() {
	static QNetworkAccessManager mgr;
	return mgr;
}

} // namespace

Voice::VoiceConfig Load() {
	Voice::VoiceConfig cfg;
	QFile f(ConfigPath());
	if (!f.open(QIODevice::ReadOnly)) {
		return cfg;
	}
	const auto obj = QJsonDocument::fromJson(f.read(64 * 1024)).object();
	const auto sel = obj.value(u"provider"_q).toInt(0);
	if (sel >= 0 && sel <= 5) {
		cfg.selected = static_cast<Voice::Provider>(sel);
	}
	cfg.cfAccountId = obj.value(u"cfAccountId"_q).toString().toStdString();
	cfg.cfApiToken = obj.value(u"cfApiToken"_q).toString().toStdString();
	cfg.geminiApiKey = obj.value(u"geminiApiKey"_q).toString().toStdString();
	cfg.geminiModel = obj.value(u"geminiModel"_q).toString().toStdString();
	cfg.openAiBase = obj.value(u"openAiBase"_q).toString().toStdString();
	cfg.openAiKey = obj.value(u"openAiKey"_q).toString().toStdString();
	cfg.openAiModel = obj.value(u"openAiModel"_q).toString().toStdString();
	cfg.localModelLang = obj.value(u"localModelLang"_q).toString().toStdString();
	return cfg;
}

void Save(const Voice::VoiceConfig &cfg) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	const auto obj = QJsonObject{
		{ u"provider"_q, int(cfg.selected) },
		{ u"cfAccountId"_q, QString::fromStdString(cfg.cfAccountId) },
		{ u"cfApiToken"_q, QString::fromStdString(cfg.cfApiToken) },
		{ u"geminiApiKey"_q, QString::fromStdString(cfg.geminiApiKey) },
		{ u"geminiModel"_q, QString::fromStdString(cfg.geminiModel) },
		{ u"openAiBase"_q, QString::fromStdString(cfg.openAiBase) },
		{ u"openAiKey"_q, QString::fromStdString(cfg.openAiKey) },
		{ u"openAiModel"_q, QString::fromStdString(cfg.openAiModel) },
		{ u"localModelLang"_q, QString::fromStdString(cfg.localModelLang) },
	};
	QFile f(ConfigPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

void ApplyFromImport(const Ext::ImportedSettings &imported) {
	auto cfg = Load();
	auto changed = false;
	if (imported.transcribeProvider
		&& *imported.transcribeProvider >= 0
		&& *imported.transcribeProvider <= 5) {
		cfg.selected = static_cast<Voice::Provider>(*imported.transcribeProvider);
		changed = true;
	}
	if (!imported.cfAccountId.empty()) { cfg.cfAccountId = imported.cfAccountId; changed = true; }
	if (!imported.cfApiToken.empty()) { cfg.cfApiToken = imported.cfApiToken; changed = true; }
	if (!imported.geminiApiKey.empty()) { cfg.geminiApiKey = imported.geminiApiKey; changed = true; }
	if (!imported.geminiModel.empty()) { cfg.geminiModel = imported.geminiModel; changed = true; }
	if (!imported.openAiBase.empty()) { cfg.openAiBase = imported.openAiBase; changed = true; }
	if (!imported.openAiKey.empty()) { cfg.openAiKey = imported.openAiKey; changed = true; }
	if (!imported.openAiSttModel.empty()) { cfg.openAiModel = imported.openAiSttModel; changed = true; }
	if (changed) {
		Save(cfg);
	}
}

bool HasConfiguredProvider() {
	return Voice::ShouldUseExternalAi(Load());
}

void TranscribeAudio(
		const QByteArray &bytes,
		const QString &mimeType,
		Fn<void(std::optional<QString> text, QString error)> done) {
	const auto cfg = Load();
	const auto vec = std::vector<uint8_t>(
		reinterpret_cast<const uint8_t*>(bytes.constData()),
		reinterpret_cast<const uint8_t*>(bytes.constData()) + bytes.size());
	const auto spec = Voice::BuildRequestSpec(cfg, vec, mimeType.toStdString());
	if (!spec) {
		done(std::nullopt, tr::lng_authorgram_service_invalid(tr::now));
		return;
	}
	QNetworkRequest req(QUrl(QString::fromStdString(spec->url)));
	req.setTransferTimeout(kVoiceTimeoutMs);
	req.setHeader(QNetworkRequest::ContentTypeHeader, QString::fromStdString(spec->contentType));
	for (const auto &[k, v] : spec->headers) {
		req.setRawHeader(QByteArray::fromStdString(k), QByteArray::fromStdString(v));
	}
	const auto body = QByteArray::fromStdString(spec->body);
	const auto reply = Manager().post(req, body);
	const auto provider = spec->effectiveProvider;
	QObject::connect(reply, &QNetworkReply::finished, reply, [reply, provider, done = std::move(done)] {
		const auto status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
		const auto respBody = reply->read(2 * 1024 * 1024);
		const auto netErr = reply->error();
		reply->deleteLater();
		if (netErr != QNetworkReply::NoError || status < 200 || status >= 300) {
			done(std::nullopt, tr::lng_authorgram_service_http_error(tr::now, lt_code, QString::number(status)));
			return;
		}
		if (const auto parsed = Voice::ParseTranscriptResponse(
				provider,
				std::string(respBody.constData(), size_t(respBody.size())))) {
			done(QString::fromUtf8(parsed->data(), int(parsed->size())), QString());
		} else {
			done(std::nullopt, tr::lng_authorgram_service_response_error(tr::now));
		}
	});
}

void ShowVoiceConfigBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	const auto cfg = Load();
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_ag_voice_title());
		const auto group = std::make_shared<Ui::RadiobuttonGroup>(int(cfg.selected));
		const auto addRadio = [&](int v, QString label) {
			box->addRow(object_ptr<Ui::Radiobutton>(
				box, group, v, label, st::settingsSendType), st::settingsSendTypePadding);
		};
		addRadio(0, u"Auto (Cloudflare → Gemini → OpenAI → Telegram)"_q);
		addRadio(1, u"Telegram Premium"_q);
		addRadio(5, u"Telegram Local AI (On-Device)"_q);
		addRadio(2, u"Cloudflare Workers AI (Whisper)"_q);
		addRadio(3, u"Google Gemini"_q);
		addRadio(4, u"OpenAI-compatible STT"_q);

		const auto localModelLang = std::make_shared<QString>(
			QString::fromStdString(cfg.localModelLang));
		const auto localModelLabel = [=](const QString &code) {
			if (code.isEmpty()) {
				return u"Local AI Model: Auto (Detect language)"_q;
			}
			const auto name = Speech::LanguageName(code);
			return u"Local AI Model: %1 (%2)"_q.arg(
				name.isEmpty() ? code : name,
				code);
		};
		const auto localModelBtn = box->addRow(
			object_ptr<Ui::RoundButton>(
				box,
				rpl::single(localModelLabel(*localModelLang)),
				st::defaultBoxButton),
			QMargins(0, 6, 0, 4));
		localModelBtn->setTextTransform(Ui::RoundButtonTextTransform::NoTransform);
		localModelBtn->setClickedCallback([=] {
			controller->show(Box([=](not_null<Ui::GenericBox*> pickBox) {
				pickBox->setTitle(u"Telegram Local AI Model"_q);
				const auto langGroup = std::make_shared<Ui::RadiobuttonGroup>(0);
				auto options = std::vector<QString>{ QString() };
				const auto &catalog = Core::App().speechCatalog();
				for (const auto &row : catalog.list().rows) {
					if (!row.base.isEmpty() && !ranges::contains(options, row.base)) {
						options.push_back(row.base);
					}
				}
				if (options.size() == 1) {
					for (const auto &fb : {
							u"en"_q, u"ru"_q, u"uk"_q, u"de"_q, u"fr"_q,
							u"es"_q, u"pl"_q, u"it"_q, u"pt"_q, u"zh"_q }) {
						options.push_back(fb);
					}
				}
				for (int i = 0; i < int(options.size()); ++i) {
					const auto &code = options[i];
					if (code == *localModelLang) {
						langGroup->setValue(i);
					}
					QString text = code.isEmpty()
						? u"Auto (Detect language)"_q
						: u"%1 (%2)"_q.arg(
							Speech::LanguageName(code).isEmpty()
								? code
								: Speech::LanguageName(code),
							code);
					if (!code.isEmpty()) {
						if (const auto model = catalog.model(code)) {
							if (catalog.store().downloaded(model->key)) {
								text += u" · downloaded"_q;
							}
						}
					}
					pickBox->addRow(object_ptr<Ui::Radiobutton>(
						pickBox,
						langGroup,
						i,
						text,
						st::settingsSendType), st::settingsSendTypePadding);
				}
				pickBox->addButton(tr::lng_settings_save(), [=] {
					const auto idx = std::clamp(
						langGroup->current(),
						0,
						int(options.size()) - 1);
					*localModelLang = options[idx];
					localModelBtn->setText(rpl::single(localModelLabel(*localModelLang)));
					pickBox->closeBox();
				});
				pickBox->addButton(tr::lng_cancel(), [=] { pickBox->closeBox(); });
			}));
		});
		Ui::AddSkip(box->verticalLayout(), 8);

		const auto cfId = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"Cloudflare Account ID"_q),
			QString::fromStdString(cfg.cfAccountId)));
		const auto cfTok = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"Cloudflare API Token"_q),
			QString::fromStdString(cfg.cfApiToken)));
		const auto gemKey = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"Gemini API Key"_q),
			QString::fromStdString(cfg.geminiApiKey)));
		const auto gemModel = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"Gemini Model (gemini-2.5-flash)"_q),
			QString::fromStdString(cfg.geminiModel)));
		const auto oaiBase = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"OpenAI Base URL"_q),
			QString::fromStdString(cfg.openAiBase)));
		const auto oaiKey = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"OpenAI API Key"_q),
			QString::fromStdString(cfg.openAiKey)));
		const auto oaiModel = box->addRow(object_ptr<Ui::InputField>(
			box, st::defaultInputField, rpl::single(u"OpenAI Model"_q),
			QString::fromStdString(cfg.openAiModel)));

		box->addButton(tr::lng_settings_save(), [=] {
			Voice::VoiceConfig updated;
			updated.selected = static_cast<Voice::Provider>(group->current());
			updated.cfAccountId = cfId->getLastText().trimmed().toStdString();
			updated.cfApiToken = cfTok->getLastText().trimmed().toStdString();
			updated.geminiApiKey = gemKey->getLastText().trimmed().toStdString();
			updated.geminiModel = gemModel->getLastText().trimmed().toStdString();
			updated.openAiBase = oaiBase->getLastText().trimmed().toStdString();
			updated.openAiKey = oaiKey->getLastText().trimmed().toStdString();
			updated.openAiModel = oaiModel->getLastText().trimmed().toStdString();
			updated.localModelLang = localModelLang->trimmed().toStdString();
			if (!localModelLang->isEmpty()) {
				const auto pinned = localModelLang->trimmed();
				auto enabled = Speech::EnabledLanguages();
				if (!ranges::contains(enabled, pinned)) {
					enabled.push_back(pinned);
					Speech::SetEnabledLanguages(enabled);
				}
				Speech::SetRememberedLanguage(pinned);
			}
			Save(updated);
			controller->session().data().requestVoiceMessagesResize();
			controller->showToast(tr::lng_settings_save(tr::now));
			box->closeBox();
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::VoiceStore
