// Generated from proto/authorgram/settings/v1/snapshot.proto by tools/authorgram/codegen; do not edit.
#pragma once

#include <QtCore/QByteArray>
#include <rpl/producer.h>

namespace AuthorGram::Hooks::Snapshot {

[[nodiscard]] QByteArray Settings();
[[nodiscard]] rpl::producer<QByteArray> SettingsValue();

} // namespace AuthorGram::Hooks::Snapshot
