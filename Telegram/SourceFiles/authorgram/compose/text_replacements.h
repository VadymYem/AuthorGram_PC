#pragma once

#include "authorgram/schema/gen/config/text_replacements.h"

#include <optional>

namespace AuthorGram::Compose {

[[nodiscard]] std::optional<TextReplacements> ReadTextReplacements(
	const QByteArray &raw);
[[nodiscard]] QByteArray WriteTextReplacements(const TextReplacements &value);
[[nodiscard]] QString FormatReplacementLines(const TextReplacements &value);
[[nodiscard]] std::optional<TextReplacements> ParseReplacementLines(
	const QString &text);

} // namespace AuthorGram::Compose
