#include "authorgram/hooks/compose/field_menu.h"

#include "authorgram/compose/format_toolbar.h"
#include "authorgram/compose/mention.h"
#include "authorgram/compose/options.h"
#include "authorgram/links/clipboard.h"
#include "authorgram/compose/text_replacements.h"
#include "authorgram/hooks/compose/text.h"
#include "authorgram/services/draft_translation.h"
#include "ui/widgets/fields/input_field.h"

namespace AuthorGram::Hooks::Compose {

void InstallFieldMenu(
		not_null<Ui::InputField*> field,
		std::shared_ptr<Main::SessionShow> show) {
	AuthorGram::Links::InstallCleanPaste(field);
	AuthorGram::Compose::InstallQuickReplies(field);
	AuthorGram::Compose::InstallFormatToolbar(field, show != nullptr);
	crl::on_main(field, [=] {
		ForDevice().Value(
			AuthorGram::Compose::kTextReplacements
		) | rpl::on_next([=](const QByteArray &raw) {
			auto replaces = Ui::InstantReplaces::Default();
			const auto rules = AuthorGram::Compose::ReadTextReplacements(raw);
			for (const auto &rule : rules ? rules->rules : std::vector<
					AuthorGram::Compose::TextReplacement>()) {
				replaces.add(rule.from, rule.to);
			}
			field->setInstantReplaces(replaces);
		}, field->lifetime());
	});
	if (show) {
		AuthorGram::InstallDraftTranslation(field, show);
		AuthorGram::Compose::InstallMention(field, std::move(show));
	}
}

} // namespace AuthorGram::Hooks::Compose
