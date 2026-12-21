#include "authorgram/links/clipboard.h"

#include "authorgram/ext_host.h"
#include "core/application.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "authorgram/hooks/links/clipboard.h"
#include "authorgram/links/model.h"
#include "ui/text/text_entity.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/fields/input_field.h"

#include <QtCore/QMimeData>
#include <QtWidgets/QTextEdit>

namespace AuthorGram::Links {
namespace {

[[nodiscard]] int64_t ActivePrivacyProUid() {
	if (!Core::App().domain().started()) {
		return 0;
	}
	auto &active = Core::App().domain().active();
	if (!active.sessionExists()) {
		return 0;
	}
	const auto uid = int64_t(active.session().userId().bare);
	return AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::PrivacyPro)
		? uid
		: 0;
}

[[nodiscard]] QString StripUrlForPrivacyPro(int64_t uid, const QString &link) {
	const auto cleaned = AuthorGram::Ext::CleanTrackingUrl(
		uid,
		link.toStdString());
	const auto q = !cleaned.empty() ? QString::fromStdString(cleaned) : link;
	return StripTrackingUrl(q);
}

[[nodiscard]] QString CleanText(int64_t uid, const QString &text) {
	if (!text.contains(u"http"_q, Qt::CaseInsensitive)) {
		return text;
	}
	const auto parsed = TextUtilities::ParseEntities(text, TextParseLinks);
	auto result = text;
	for (const auto &entity : ranges::views::reverse(parsed.entities)) {
		if (entity.type() == EntityType::Url) {
			const auto url = text.mid(entity.offset(), entity.length());
			const auto clean = StripUrlForPrivacyPro(uid, url);
			if (clean != url) {
				result.replace(entity.offset(), entity.length(), clean);
			}
		}
	}
	return result;
}

} // namespace

QString CleanCopiedLink(const QString &link) {
	const auto uid = ActivePrivacyProUid();
	return (uid != 0 && ForDevice().Get(kStripTrackingParameters))
		? StripUrlForPrivacyPro(uid, link)
		: link;
}

void InstallCleanPaste(gsl::not_null<Ui::InputField*> field) {
	field->addMimeDataHook([=](not_null<const QMimeData*> data, Ui::InputField::MimeAction action) {
		const auto uid = ActivePrivacyProUid();
		if (uid == 0
			|| !ForDevice().Get(kStripTrackingParameters)
			|| !data->hasText()
			|| data->hasImage()
			|| data->hasHtml()
			|| data->hasFormat(TextUtilities::TagsMimeType())
			|| ranges::any_of(data->urls(), &QUrl::isLocalFile)) {
			return false;
		}
		const auto text = data->text();
		const auto cleaned = CleanText(uid, text);
		if (cleaned == text) return false;
		if (action == Ui::InputField::MimeAction::Insert) field->rawTextEdit()->insertPlainText(cleaned);
		return true;
	});
}

} // namespace AuthorGram::Links
