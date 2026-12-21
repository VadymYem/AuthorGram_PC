#include "authorgram/hooks/filters/view.h"

#include "authorgram/ext_host.h"
#include "authorgram/filters/hidden_messages.h"
#include "authorgram/filters/model.h"
#include "authorgram/filters/reveal.h"

#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_groups.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "history/history.h"
#include "history/history_item.h"
#include "history/history_item_components.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"

#include <QtCore/QCache>

#include <algorithm>
#include <array>

namespace AuthorGram::Filters {
namespace {

struct Cached {
	FullMsgId id;
	QByteArray config;
	QByteArray shared;
	TextWithEntities source;
	QString searchable;
	QString author;
	QString peer;
	QString topic;
	bool blocked = false;
	bool outgoing = false;
	Result result;
};

QCache<quintptr, Cached> &Results() {
	static auto result = QCache<quintptr, Cached>(4096);
	return result;
}

[[nodiscard]] const std::vector<FilterRule> &SharedRules(
		const QByteArray &raw) {
	static auto cachedRaw = QByteArray();
	static auto cachedRules = std::vector<FilterRule>();
	if (raw != cachedRaw) {
		cachedRaw = raw;
		cachedRules = ReadRuleList(raw).value_or(std::vector<FilterRule>());
	}
	return cachedRules;
}

QString Searchable(not_null<HistoryItem*> item) {
	auto result = QString();
	const auto append = [&](const QString &text) {
		if (result.size() <= 16384) {
			result += text.left(16385 - result.size());
		}
	};
	const auto add = [&](not_null<HistoryItem*> part) {
		const auto &original = part->originalText();
		append(original.text);
		for (const auto &entity : original.entities) {
			if (entity.type() == EntityType::CustomUrl) {
				append(u"\n"_q + entity.data());
			}
		}
		if (const auto markup = part->Get<HistoryMessageReplyMarkup>()) {
			for (const auto &row : markup->data.rows) {
				for (const auto &button : row) {
					append(u"\n"_q + button.text + u" "_q
						+ QString::fromUtf8(button.data));
				}
			}
		}
	};
	if (const auto group = item->history()->owner().groups().find(item)) {
		for (const auto &part : group->items) {
			append(u"\n"_q);
			add(part);
		}
	} else {
		add(item);
	}
	return result;
}

[[nodiscard]] const std::optional<FilterRules> &CachedRules(
		const QByteArray &raw) {
	static auto cachedRaw = QByteArray();
	static auto cachedConfig = std::optional<FilterRules>();
	if (!raw.isSharedWith(cachedRaw)) {
		if (raw != cachedRaw) {
			cachedConfig = raw.isEmpty() ? std::nullopt : ReadRules(raw);
		}
		cachedRaw = raw;
	}
	return cachedConfig;
}

[[nodiscard]] bool FiltersAllowed(not_null<const Main::Session*> session) {
	return AuthorGram::Ext::CanUseCapability(
		qint64(session->userId().bare),
		AuthorGram::Ext::Capability::AdvancedFilters);
}

[[nodiscard]] Result Project(
		HistoryItem *item,
		const TextWithEntities &source) {
	if (!item
		|| item->isService()
		|| item->authorgramOriginalShown()
		|| Revealed(item->history())
		|| !FiltersAllowed(&item->history()->session())) {
		return { .text = source };
	}
	const auto raw = ForAccount(&item->history()->session()).Get(kRules);
	if (raw.isEmpty()) {
		return { .text = source };
	}
	const auto shared = ForDevice().Get(kSubscribedRules);
	const auto key = reinterpret_cast<quintptr>(item);
	const auto peer = item->history()->peer;
	const auto topicRoot = item->topicRootId();
	const auto outgoing = item->out();
	if (const auto cached = Results().object(key);
		cached && cached->id == item->fullId()
		&& cached->config == raw
		&& cached->shared == shared
		&& cached->outgoing == outgoing
		&& cached->source.text == source.text
		&& cached->source.entities == source.entities) {
		return cached->result;
	}
	const auto &config = CachedRules(raw);
	const auto forwarded = item->Get<HistoryMessageForwarded>();
	const auto sources = std::array<PeerData*, 3>{
		item->from().get(),
		forwarded ? forwarded->originalSender : nullptr,
		item->viaBot(),
	};
	const auto hiddenAuthors = config
		? config->hiddenAuthors
		: std::vector<QString>();
	auto author = QString();
	auto blocked = false;
	for (const auto source : sources) {
		if (!source) {
			continue;
		}
		blocked = blocked || source->isBlocked();
		const auto id = QString::number(SerializePeerId(source->id));
		if (std::find(hiddenAuthors.begin(), hiddenAuthors.end(), id)
			!= hiddenAuthors.end()) {
			author = id;
		}
	}
	const auto peerId = QString::number(SerializePeerId(peer->id));
	const auto topic = (topicRoot && peer->isForum())
		? (peerId + u':' + QString::number(topicRoot.bare))
		: QString();
	const auto searchable = Searchable(item);
	const auto result = Apply(raw, source, author, peerId, blocked,
		outgoing, searchable, SharedRules(shared), topic);
	Results().insert(key, new Cached{
		.id = item->fullId(),
		.config = raw,
		.shared = shared,
		.source = source,
		.searchable = searchable,
		.author = author,
		.peer = peerId,
		.topic = topic,
		.blocked = blocked,
		.outgoing = outgoing,
		.result = result,
	});
	if (!result.error.isEmpty()) {
		LOG(("AuthorGram filter: %1 (message %2).")
			.arg(result.error, QString::number(item->id.bare)));
	}
	return result;
}

[[nodiscard]] bool HiddenLocally(not_null<HistoryItem*> item) {
	if (!FiltersAllowed(&item->history()->session())) {
		return false;
	}
	const auto raw = ForAccount(&item->history()->session()).Get(
		kHiddenMessages);
	if (raw.isEmpty()) {
		return false;
	}
	static auto cachedRaw = QString();
	static auto cachedSet = QSet<QString>();
	if (!raw.isSharedWith(cachedRaw)) {
		if (raw != cachedRaw) {
			cachedSet = HiddenMessageSet(raw);
		}
		cachedRaw = raw;
	}
	return cachedSet.contains(HiddenMessageToken(
		SerializePeerId(item->history()->peer->id),
		item->id.bare));
}

[[nodiscard]] TextWithEntities HiddenLocallyText() {
	return { tr::lng_authorgram_message_hidden_locally(tr::now) };
}

[[nodiscard]] TextWithEntities DisplayText(const Result &result) {
	return result.hidden
		? TextWithEntities{ tr::lng_authorgram_filter_hidden(tr::now) }
		: result.text;
}

} // namespace
} // namespace AuthorGram::Filters

namespace AuthorGram::Hooks::Filters {

bool Hidden(HistoryItem *item) {
	return item && (AuthorGram::Filters::HiddenLocally(item)
		|| AuthorGram::Filters::Project(
			item,
			item->translatedTextWithLocalEntities()).hidden);
}

TextWithEntities DisplayText(
		HistoryItem *item,
		const TextWithEntities &source) {
	using namespace AuthorGram::Filters;
	if (item && HiddenLocally(item)) {
		return HiddenLocallyText();
	}
	return AuthorGram::Filters::DisplayText(Project(item, source));
}

TextWithEntities ReplyText(
		HistoryItem *quoted,
		const TextWithEntities &text) {
	if (quoted && AuthorGram::Filters::HiddenLocally(quoted)) {
		return AuthorGram::Filters::HiddenLocallyText();
	}
	return Hidden(quoted)
		? TextWithEntities{ tr::lng_authorgram_filter_hidden(tr::now) }
		: text;
}

bool HiddenPeer(PeerData *peer) {
	if (!peer || !peer->isBlocked() || !AuthorGram::Filters::FiltersAllowed(&peer->session())) {
		return false;
	}
	const auto raw = ForAccount(&peer->session()).Get(
		AuthorGram::Filters::kRules);
	const auto &config = AuthorGram::Filters::CachedRules(raw);
	return config && config->enabled && config->hideBlocked;
}

} // namespace AuthorGram::Hooks::Filters
