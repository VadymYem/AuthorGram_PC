// Generated from proto/authorgram/settings/v1/snapshot.proto by tools/authorgram/codegen; do not edit.
#include "authorgram/hooks/gen/snapshot.h"

#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/snapshot.h"

namespace AuthorGram::Hooks::Snapshot {

QByteArray Settings() {
	return ForDevice().Get(AuthorGram::Snapshot::kSettings);
}

rpl::producer<QByteArray> SettingsValue() {
	return ForDevice().Value(AuthorGram::Snapshot::kSettings);
}

} // namespace AuthorGram::Hooks::Snapshot
