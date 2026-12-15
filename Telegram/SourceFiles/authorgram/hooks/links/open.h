#pragma once

class QString;
class QVariant;

namespace AuthorGram::Links {

[[nodiscard]] bool HandleExternalLink(
	const QString &url,
	const QVariant &context);

} // namespace AuthorGram::Links
