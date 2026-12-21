#pragma once

#include "authorgram/schema/gen/config/snapshot.h"

namespace AuthorGram::Snapshot {

[[nodiscard]] SnapshotConfig Defaults();
[[nodiscard]] std::optional<SnapshotConfig> ReadStored(const QByteArray &raw);
[[nodiscard]] bool Validate(const QByteArray &raw);

} // namespace AuthorGram::Snapshot
