#include "authorgram/hooks/links/open.h"

#include "authorgram/ag_virustotal_ui.h"
#include "authorgram/ext_host.h"
#include "authorgram/links/model.h"
#include "core/application.h"
#include "core/click_handler_types.h"
#include "core/file_utilities.h"
#include "lang/lang_keys.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "ui/boxes/confirm_box.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/labels.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

#include "styles/style_layers.h"

namespace AuthorGram::Links {
namespace {

[[nodiscard]] int64_t ActiveUserId(const ClickHandlerContext &click) {
	if (const auto s = click.sessionWindow.get()) {
		return int64_t(s->session().userId().bare);
	}
	if (!Core::App().domain().started()) {
		return 0;
	}
	auto &active = Core::App().domain().active();
	return active.sessionExists()
		? int64_t(active.session().userId().bare)
		: 0;
}

} // namespace

bool HandleExternalLink(const QString &url, const QVariant &context) {
	const auto parsed = QUrl(url, QUrl::StrictMode);
	if (parsed.scheme() != u"http"_q && parsed.scheme() != u"https"_q) {
		return false;
	}
	const auto raw = ForDevice().Get(kRules);
	const auto result = Rewrite(raw, url);
	const auto rules = ReadRules(raw);
	const auto click = context.value<ClickHandlerContext>();
	const auto uid = ActiveUserId(click);
	auto workingUrl = result.changed
		? result.url.toString(QUrl::FullyEncoded)
		: url;
	auto cleanedByPrivacyPro = false;
	auto phishingSuspicious = false;
	auto phishingReason = QString();
	if (result.error.isEmpty()
		&& uid != 0
		&& AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::PrivacyPro)) {
		const auto cleaned = AuthorGram::Ext::CleanTrackingUrl(
			uid,
			workingUrl.toStdString());
		if (!cleaned.empty()) {
			const auto cleanQ = QString::fromStdString(cleaned);
			if (cleanQ != workingUrl) {
				workingUrl = cleanQ;
				cleanedByPrivacyPro = true;
			}
		}
		if (AuthorGram::PrivacyPrefs::PhishingGuardEnabled()) {
			std::string reason;
			if (AuthorGram::Ext::IsSuspiciousPhishingUrl(
					uid,
					workingUrl.toStdString(),
					&reason)) {
				phishingSuspicious = true;
				phishingReason = QString::fromStdString(reason);
			}
		}
	}
	const auto confirmRequired = result.changed
		|| (rules && rules->confirmAll)
		|| phishingSuspicious;
	if (result.error.isEmpty() && !confirmRequired) {
		if (cleanedByPrivacyPro) {
			File::OpenUrl(workingUrl);
			return true;
		}
		return false;
	}
	const auto active = Core::App().activeWindow();
	const auto window = active ? active : Core::App().activePrimaryWindow();
	if (!click.show && !window) {
		LOG(("AuthorGram link: confirmation requires an application window; reopen the link from AuthorGram."));
		return true;
	}
	const auto show = [&](object_ptr<Ui::BoxContent> box) {
		if (click.show) {
			click.show->showBox(std::move(box));
		} else if (window) {
			window->show(std::move(box));
			window->activate();
		}
	};
	if (!result.error.isEmpty()) {
		LOG(("AuthorGram link: %1.").arg(result.error));
		show(Ui::MakeInformBox(result.error));
		return true;
	}
	const auto destination = workingUrl;
	const auto promptText = phishingSuspicious
		? tr::lng_authorgram_phishing_warning(tr::now)
		: result.changed
		? tr::lng_authorgram_link_changed(tr::now)
		: tr::lng_open_this_link(tr::now);
	const auto detailText = phishingSuspicious && !phishingReason.isEmpty()
		? (phishingReason + u"\n\n"_q + destination)
		: (result.changed || cleanedByPrivacyPro)
		? (url + u"\n↓\n"_q + destination)
		: destination;
	show(Box([=](not_null<Ui::GenericBox*> box) {
		Ui::ConfirmBox(box, {
			.text = promptText,
			.confirmed = [=](Fn<void()> close) {
				close();
				File::OpenUrl(destination);
			},
			.confirmText = tr::lng_open_link(),
		});
		const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			rpl::single(detailText),
			st::boxLabel));
		label->setSelectable(true);
	}));
	return true;
}

} // namespace AuthorGram::Links
