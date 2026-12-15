#pragma once

#include <QtCore/QStringList>

namespace Main {
class Session;
} // namespace Main

namespace AuthorGram {

[[nodiscard]] QStringList TranslationContext(
	not_null<Main::Session*> session,
	uint64 peerId,
	int64 msgId);

} // namespace AuthorGram
