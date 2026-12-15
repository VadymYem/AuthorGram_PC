// Generated from proto/authorgram/settings/v1/links.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/links.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/links.h"

namespace AuthorGram::Hooks::Links {

QByteArray Rules() {
	return ForDevice().Get(AuthorGram::Links::kRules);
}

rpl::producer<QByteArray> RulesValue() {
	return ForDevice().Value(AuthorGram::Links::kRules);
}

bool PreviewLinkRules() {
	return ForDevice().Get(AuthorGram::Links::kPreviewLinkRules);
}

rpl::producer<bool> PreviewLinkRulesValue() {
	return ForDevice().Value(AuthorGram::Links::kPreviewLinkRules);
}

bool StripTrackingParameters() {
	return ForDevice().Get(AuthorGram::Links::kStripTrackingParameters);
}

rpl::producer<bool> StripTrackingParametersValue() {
	return ForDevice().Value(AuthorGram::Links::kStripTrackingParameters);
}

} // namespace AuthorGram::Hooks::Links
