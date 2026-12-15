// Generated from proto/authorgram/settings/v1/snapshot.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include "authorgram/core/options.h"

namespace AuthorGram::Snapshot {

[[nodiscard]] bool Validate(const QByteArray &value);

inline const auto kSettings = Option<QByteArray>{
	"authorgram.snapshot",
	Scope::Device,
	QByteArray(),
	Category::Menu,
	"lng_authorgram_snapshot",
	0,
	&Validate };

inline void RegisterOptions(Registry &registry) {
	Expects(registry.Add(kSettings));
}

} // namespace AuthorGram::Snapshot
