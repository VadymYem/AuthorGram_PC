#include "authorgram/features/send_translation/model/languages.h"

#include "authorgram/schema/gen/settings/services.h"

namespace AuthorGram::ServicesSchema {
namespace {

[[nodiscard]] QString Key(uint64 peer) {
	return QString::number(peer);
}

} // namespace

SendTranslations ReadSendTranslations(const QByteArray &raw) {
	return raw.isEmpty()
		? SendTranslations()
		: ParseSendTranslations(raw).value_or(SendTranslations());
}

QString SendLanguage(const SendTranslations &config, uint64 peer) {
	const auto i = config.languages.find(Key(peer));
	return (i != end(config.languages)) ? i->second : QString();
}

std::optional<SendTranslations> WithSendLanguage(
		SendTranslations config,
		uint64 peer,
		const QString &language) {
	const auto key = Key(peer);
	const auto full = !config.languages.contains(key)
		&& config.languages.size() >= kMaxSendTranslations;
	if (!peer || (!language.isEmpty() && full)) {
		return std::nullopt;
	} else if (language.isEmpty()) {
		config.languages.erase(key);
	} else {
		config.languages[key] = language;
	}
	return ParseSendTranslations(SerializeSendTranslations(config))
		? std::make_optional(std::move(config))
		: std::nullopt;
}

} // namespace AuthorGram::ServicesSchema

namespace AuthorGram::ServiceSettings {

bool ValidSendTranslationsBytes(const QByteArray &value) {
	return value.isEmpty()
		|| ServicesSchema::ParseSendTranslations(value).has_value();
}

} // namespace AuthorGram::ServiceSettings
