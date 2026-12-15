#pragma once

#include "base/assertion.h"
#include "base/basic_types.h"
#include "ui/text/text_entity.h"

namespace AuthorGram::Hooks::Network {

[[nodiscard]] TextWithEntities ProxyNote(const QString &host, uint32 port);

} // namespace AuthorGram::Hooks::Network
