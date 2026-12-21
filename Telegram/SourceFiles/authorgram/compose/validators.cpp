#include "authorgram/compose/options.h"
#include "authorgram/schema/gen/config/quick_replies.h"

namespace AuthorGram::Compose {

bool ValidQuickReplies(const QByteArray &value) {
	return ParseQuickReplies(value).has_value();
}

} // namespace AuthorGram::Compose
