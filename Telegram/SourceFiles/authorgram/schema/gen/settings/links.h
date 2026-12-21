// Generated from proto/authorgram/settings/v1/links.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Links {

[[nodiscard]] bool Validate(const QByteArray &value);

inline const auto kRules = Option<QByteArray>{
	"authorgram.linkRules",
	Scope::Device,
	QByteArray(),
	Category::Rules,
	"lng_authorgram_link_rules",
	0,
	&Validate };
inline constexpr auto kPreviewLinkRules = Option<bool>{
	"authorgram.previewLinkRules",
	Scope::Device,
	false,
	Category::Rules,
	"lng_authorgram_link_previews",
	0 };
inline constexpr auto kStripTrackingParameters = Option<bool>{
	"authorgram.stripTrackingParameters",
	Scope::Device,
	false,
	Category::Rules,
	"lng_authorgram_strip_tracking_parameters",
	0 };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kRules));
	Expects(registry.Add(kPreviewLinkRules));
	Expects(registry.Add(kStripTrackingParameters));
}

} // namespace AuthorGram::Links
