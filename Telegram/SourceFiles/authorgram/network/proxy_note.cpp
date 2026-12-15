#include "authorgram/hooks/network/proxy_note.h"

#include "authorgram/core/options.h"
#include "authorgram/network/proxy_notes.h"
#include "authorgram/schema/gen/settings/services.h"

namespace AuthorGram {

TextWithEntities Hooks::Network::ProxyNote(const QString &host, uint32 port) {
	const auto notes = AuthorGram::Network::ParseProxyNotes(
		ForDevice().Get(AuthorGram::ServiceSettings::kProxyNotes));
	if (!notes) {
		return {};
	}
	const auto i = notes->find(AuthorGram::Network::ProxyNoteKey(host, port));
	return (i != notes->end())
		? TextWithEntities{ u" \u00B7 "_q + i->second }
		: TextWithEntities();
}

} // namespace AuthorGram
