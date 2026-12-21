#include "authorgram/hooks/links/preview.h"

#include "authorgram/links/model.h"

namespace AuthorGram::Hooks::Links {

QString PreviewLink(const QString &link) {
	return ForDevice().Get(AuthorGram::Links::kPreviewLinkRules)
		? AuthorGram::Links::RewritePreviewLink(
			ForDevice().Get(AuthorGram::Links::kRules),
			link)
		: link;
}

} // namespace AuthorGram::Hooks::Links
