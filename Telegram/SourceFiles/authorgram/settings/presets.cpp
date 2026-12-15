#include "authorgram/settings/presets.h"

#include "authorgram/ext_host.h"
#include "authorgram/features/presets/model/catalog.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "authorgram/settings/exchange_preview.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

#include <string>

namespace AuthorGram::Presets {
namespace {

constexpr auto kMaxResourceBytes = 256 * 1024;

[[nodiscard]] QByteArray ReadResource(const QString &name) {
	auto file = QFile(u":/authorgram/presets/"_q + name);
	return file.open(QIODevice::ReadOnly)
		? file.read(kMaxResourceBytes)
		: QByteArray();
}

[[nodiscard]] QString PresetText(const QString &id, const char *suffix) {
	return LocalizedKey(
		"lng_authorgram_preset_" + id.toStdString() + std::string(suffix));
}

[[nodiscard]] QByteArray FilterPresetForCapabilities(
		const QByteArray &raw,
		int64_t userId) {
	const auto spyAllowed = AuthorGram::Ext::CanUseSpy(userId);
	const auto filtersAllowed = AuthorGram::Ext::CanUseCapability(
		userId,
		AuthorGram::Ext::Capability::AdvancedFilters);
	const auto privacyProAllowed = AuthorGram::Ext::CanUseCapability(
		userId,
		AuthorGram::Ext::Capability::PrivacyPro);
	if (spyAllowed && filtersAllowed && privacyProAllowed) {
		return raw;
	}
	const auto doc = QJsonDocument::fromJson(raw);
	if (!doc.isObject()) {
		return raw;
	}
	auto root = doc.object();
	const auto strip = [&](QJsonObject obj) {
		auto out = QJsonObject();
		for (auto i = obj.begin(); i != obj.end(); ++i) {
			const auto &k = i.key();
			if (!spyAllowed
				&& (k.startsWith(u"authorgram.ghost"_q)
					|| k.startsWith(u"authorgram.history"_q)
					|| k == u"authorgram.deletedMark"_q
					|| k == u"authorgram.fadeDeletedMessages"_q
					|| k == u"authorgram.highlightHistoryMarks"_q
					|| k == u"authorgram.hideSponsoredMessages"_q
					|| k == u"authorgram.hideProxySponsor"_q)) {
				continue;
			}
			if (!filtersAllowed
				&& (k.startsWith(u"authorgram.filter"_q)
					|| k == u"authorgram.hiddenMessages"_q)) {
				continue;
			}
			if (!privacyProAllowed
				&& k == u"authorgram.stripTrackingParameters"_q) {
				continue;
			}
			out.insert(k, i.value());
		}
		return out;
	};
	if (root.value(u"options"_q).isObject()) {
		root.insert(u"options"_q, strip(root.value(u"options"_q).toObject()));
	}
	if (root.value(u"account"_q).isObject()) {
		root.insert(u"account"_q, strip(root.value(u"account"_q).toObject()));
	}
	return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

void Apply(
		not_null<Window::SessionController*> controller,
		const QString &id) {
	const auto raw = FilterPresetForCapabilities(
		ReadResource(id + u".json"_q),
		qint64(controller->session().userId().bare));
	const auto plan = Exchange::PlanImport(
		ForDevice(),
		AccountOptions(controller),
		RegisteredOptions(),
		raw);
	if (plan.error.isEmpty() && plan.changes.empty()) {
		controller->showToast(tr::lng_authorgram_presets_in_place(tr::now));
		return;
	}
	ShowExchangePreview(controller, plan, {
		.title = tr::lng_authorgram_presets_preview,
		.about = tr::lng_authorgram_presets_preview_about,
		.apply = tr::lng_authorgram_presets_apply,
		.done = tr::lng_authorgram_presets_applied,
	});
}

void FillPresets(
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller,
		bool welcome) {
	box->setTitle(tr::lng_authorgram_presets());
	AddSelectableText(box, welcome
		? tr::lng_authorgram_presets_welcome(tr::now)
		: tr::lng_authorgram_presets_about(tr::now));
	const auto ids = ParseCatalog(ReadResource(u"catalog.json"_q));
	if (!ids) {
		AddSelectableText(box, tr::lng_authorgram_presets_unavailable(tr::now));
	}
	const auto spyAllowed = AuthorGram::Ext::CanUseSpy(
		qint64(controller->session().userId().bare));
	for (const auto &id : ids.value_or(std::vector<QString>())) {
		if (!spyAllowed && id == u"history"_q) {
			continue;
		}
		const auto button = box->addRow(
			object_ptr<Ui::SettingsButton>(
				box,
				rpl::single(PresetText(id, "")),
				st::settingsButtonNoIcon),
			style::margins());
		button->setClickedCallback(crl::guard(controller, [=] {
			Apply(controller, id);
		}));
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			PresetText(id, "_about"),
			st::boxDividerLabel));
	}
	box->addButton(
		welcome ? tr::lng_authorgram_presets_skip() : tr::lng_close(),
		[=] { box->closeBox(); });
}

} // namespace

void ShowPresets(not_null<Window::SessionController*> controller) {
	controller->show(Box(FillPresets, controller, false));
}

void OfferPresetsOnce(not_null<Window::SessionController*> controller) {
	auto &device = ForDevice();
	if (device.Get(Interface::kPresetsOffered)
		|| !device.Set(Interface::kPresetsOffered, true)) {
		return;
	}
	controller->show(Box(FillPresets, controller, true));
}

} // namespace AuthorGram::Presets
