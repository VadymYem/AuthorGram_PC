// Generated from proto/authorgram/settings/v1/links.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include <QtCore/QByteArray>
#include <rpl/producer.h>

namespace AuthorGram::Hooks::Links {

[[nodiscard]] QByteArray Rules();
[[nodiscard]] rpl::producer<QByteArray> RulesValue();
[[nodiscard]] bool PreviewLinkRules();
[[nodiscard]] rpl::producer<bool> PreviewLinkRulesValue();
[[nodiscard]] bool StripTrackingParameters();
[[nodiscard]] rpl::producer<bool> StripTrackingParametersValue();

} // namespace AuthorGram::Hooks::Links
