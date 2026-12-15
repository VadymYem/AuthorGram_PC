#pragma once

class HistoryItem;
class PeerData;
struct TextWithEntities;

namespace AuthorGram::Hooks::Filters {

[[nodiscard]] bool Hidden(HistoryItem *item);
[[nodiscard]] TextWithEntities DisplayText(
	HistoryItem *item,
	const TextWithEntities &source);
[[nodiscard]] TextWithEntities ReplyText(
	HistoryItem *quoted,
	const TextWithEntities &text);
[[nodiscard]] bool HiddenPeer(PeerData *peer);

} // namespace AuthorGram::Hooks::Filters
