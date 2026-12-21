#pragma once

#include "authorgram/hooks/gen/messages.h"

namespace AuthorGram::Messages {

template <typename Options>
[[nodiscard]] Options ModerateDefaults() {
	return Options{
		.reportSpam = Hooks::Messages::ModerateReportSpam(),
		.deleteAll = Hooks::Messages::ModerateDeleteAll(),
		.banUser = Hooks::Messages::ModerateBan(),
	};
}

[[nodiscard]] inline bool RevokeChatByDefault(bool privateChat) {
	return privateChat && Hooks::Messages::RevokePrivateChatDeletion();
}

} // namespace AuthorGram::Messages
