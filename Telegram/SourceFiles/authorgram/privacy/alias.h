#pragma once

#include "base/basic_types.h"
#include "authorgram/core/options.h"
#include "authorgram/hooks/privacy/alias.h"
#include "authorgram/privacy/alias_rules.h"

namespace AuthorGram::Privacy {

using PeerAliases = base::flat_map<PeerId, QString>;

[[nodiscard]] std::optional<PeerAliases> ParseAliases(const QByteArray &raw);
[[nodiscard]] QByteArray SerializeAliases(const PeerAliases &aliases);
[[nodiscard]] QString SetAlias(
	not_null<PeerData*> peer,
	const QString &value,
	const QString &expected);

inline const auto kAliases = Option<QByteArray>{
	"authorgram.peerAliases", Scope::Account, QByteArray(),
	Category::Privacy, "lng_authorgram_peer_alias", 0,
	[](const QByteArray &raw) { return ParseAliases(raw).has_value(); } };

inline void RegisterAliasOptions(Registry &registry) {
	Expects(registry.Add(kAliases));
}

} // namespace AuthorGram::Privacy
