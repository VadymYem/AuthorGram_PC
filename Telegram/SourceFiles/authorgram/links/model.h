#pragma once

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/config/links.h"
#include "authorgram/schema/gen/settings/links.h"

#include <QtCore/QUrl>

#include <optional>

namespace AuthorGram::Links {

[[nodiscard]] QString StripTrackingUrl(const QString &url);

struct Result {
	QUrl url;
	QString error;
	bool changed = false;
};

[[nodiscard]] bool Validate(const QByteArray &raw);
[[nodiscard]] std::optional<LinkRules> ReadRules(const QByteArray &raw);
[[nodiscard]] QByteArray WriteRules(const LinkRules &rules);
[[nodiscard]] LinkRule NewRule();
[[nodiscard]] Result Rewrite(const LinkRules &rules, const QString &original);
[[nodiscard]] Result Rewrite(const QByteArray &raw, const QString &original);
[[nodiscard]] QString RewritePreviewLink(
	const QByteArray &raw,
	const QString &link);

} // namespace AuthorGram::Links
