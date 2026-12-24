#include "authorgram/ag_feed_model.h"

#include "authorgram/ag_crypto_ui.h"
#include "authorgram/ext_host.h"
#include "apiwrap.h"
#include "core/application.h"
#include "data/data_channel.h"
#include "data/data_document.h"
#include "data/data_folder.h"
#include "data/data_histories.h"
#include "data/data_media_types.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_session.h"
#include "dialogs/dialogs_indexed_list.h"
#include "dialogs/dialogs_main_list.h"
#include "dialogs/dialogs_row.h"
#include "history/history.h"
#include "history/history_item.h"
#include "history/history_item_components.h"
#include "history/view/history_view_element.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QHash>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QPointer>
#include <QtCore/QSet>

#include <algorithm>
#include <set>

namespace AuthorGram::Feed {
namespace {

constexpr auto kBatchConcurrency = 4;
constexpr auto kPerChannelLimit = 20;

[[nodiscard]] QString FeedPath(uint64 sessionId) {
	return cWorkingDir() + u"tdata/authorgram/feed_%1.json"_q.arg(
		QString::number(sessionId));
}

QHash<uint64, QSet<qint64>> &FetchedMessageIds() {
	static QHash<uint64, QSet<qint64>> map;
	return map;
}

struct HiddenFeedCache {
	bool loaded = false;
	bool hideEnabled = false;
	QSet<uint64> channels;
};

QHash<uint64, HiddenFeedCache> &HiddenCache() {
	static QHash<uint64, HiddenFeedCache> map;
	return map;
}

rpl::event_stream<uint64> &ConfigChangedStream() {
	static rpl::event_stream<uint64> stream;
	return stream;
}

void UpdateHiddenCache(uint64 sessionId, const FeedConfigData &cfg) {
	HiddenFeedCache entry;
	entry.loaded = true;
	entry.hideEnabled = cfg.hideChannelsFromChatList;
	if (cfg.hideChannelsFromChatList) {
		for (const auto id : cfg.selectedChannels) {
			if (std::find(
					cfg.excludedChannels.begin(),
					cfg.excludedChannels.end(),
					id) == cfg.excludedChannels.end()) {
				entry.channels.insert(id);
			}
		}
	}
	HiddenCache().insert(sessionId, std::move(entry));
}

[[nodiscard]] QString MediaSummaryForItem(not_null<const HistoryItem*> item) {
	const auto media = item->media();
	if (!media) {
		return QString();
	}
	if (media->photo()) {
		return tr::lng_attach_photo(tr::now);
	}
	if (const auto doc = media->document()) {
		if (AuthorGram::Ext::IsAgencFileName(doc->filename().toStdString())) {
			if (const auto ag = AuthorGram::CryptoUi::ExtractMediaMeta(item)) {
				const auto &k = ag->meta.mediaKind;
				if (k == "photo") {
					return tr::lng_attach_photo(tr::now);
				} else if (k == "round") {
					return tr::lng_in_dlg_video_message(tr::now);
				} else if (k == "video") {
					return tr::lng_in_dlg_video(tr::now);
				} else if (k == "voice") {
					return tr::lng_in_dlg_audio(tr::now);
				}
				return QString::fromUtf8(
					ag->meta.fileName.data(),
					int(ag->meta.fileName.size()));
			}
		}
		if (doc->isVideoMessage()) {
			return tr::lng_in_dlg_video_message(tr::now);
		} else if (doc->isAnimation()) {
			return u"GIF"_q;
		} else if (doc->isVideoFile()) {
			return tr::lng_in_dlg_video(tr::now);
		} else if (doc->isVoiceMessage()) {
			return tr::lng_in_dlg_audio(tr::now);
		} else if (doc->sticker()) {
			return tr::lng_in_dlg_sticker(tr::now);
		} else if (!doc->filename().isEmpty()) {
			return doc->filename();
		}
		return tr::lng_in_dlg_file(tr::now);
	}
	if (media->poll()) {
		return tr::lng_polls_create_title(tr::now);
	}
	return u"Media"_q;
}

void AppendUniqueChannel(std::vector<uint64> &dst, uint64 bare) {
	if (bare > 0 && std::find(dst.begin(), dst.end(), bare) == dst.end()) {
		dst.push_back(bare);
	}
}

void ParseCategoriesArray(
		const QJsonArray &arr,
		std::vector<FeedCategory> &out) {
	for (const auto &v : arr) {
		const auto obj = v.toObject();
		FeedCategory cat;
		cat.id = obj.value(u"id"_q).toInt();
		cat.title = obj.value(u"title"_q).toString().trimmed();
		cat.emoji = obj.value(u"emoji"_q).toString();
		cat.hidden = obj.value(u"hidden"_q).toBool(false);
		for (const auto &ch : obj.value(u"channels"_q).toArray()) {
			const auto raw = ch.isString()
				? ch.toString().toLongLong()
				: qint64(ch.toDouble());
			const auto bare = NormalizeChannelBare(raw);
			if (bare > 0) {
				AppendUniqueChannel(cat.channels, uint64(bare));
			}
		}
		if (cat.id != 0 && !cat.title.isEmpty()) {
			out.push_back(std::move(cat));
		}
	}
}

} // namespace

int64_t NormalizeChannelBare(int64_t id) {
	constexpr int64_t kChannelPrefix = -1000000000000LL;
	if (id <= kChannelPrefix) {
		return -(id - kChannelPrefix);
	}
	return (id < 0) ? -id : id;
}

FeedConfigData LoadFeedConfig(uint64 sessionId) {
	FeedConfigData out;
	QFile f(FeedPath(sessionId));
	if (!f.open(QIODevice::ReadOnly)) {
		return out;
	}
	const auto doc = QJsonDocument::fromJson(f.read(2 * 1024 * 1024));
	if (doc.isArray()) {
		for (const auto &v : doc.array()) {
			const auto bare = NormalizeChannelBare(
				v.isString() ? v.toString().toLongLong() : qint64(v.toDouble()));
			if (bare > 0) {
				AppendUniqueChannel(out.selectedChannels, uint64(bare));
			}
		}
		return out;
	}
	if (!doc.isObject()) {
		return out;
	}
	const auto obj = doc.object();
	out.includeArchived = obj.value(u"includeArchived"_q).toBool(false);
	out.keepUnsubscribedPublic = obj.value(u"keepUnsubscribedPublic"_q).toBool(false);
	out.hideChannelsFromChatList = obj.value(u"hideChannelsFromChatList"_q).toBool(false);
	out.selectedCategory = obj.value(u"selectedCategory"_q).toInt(0);
	for (const auto &v : obj.value(u"selectedChannels"_q).toArray()) {
		const auto bare = NormalizeChannelBare(
			v.isString() ? v.toString().toLongLong() : qint64(v.toDouble()));
		if (bare > 0) {
			AppendUniqueChannel(out.selectedChannels, uint64(bare));
		}
	}
	for (const auto &v : obj.value(u"excludedChannels"_q).toArray()) {
		const auto bare = NormalizeChannelBare(
			v.isString() ? v.toString().toLongLong() : qint64(v.toDouble()));
		if (bare > 0) {
			AppendUniqueChannel(out.excludedChannels, uint64(bare));
		}
	}
	const auto pubObj = obj.value(u"publicChannelUsernames"_q).toObject();
	for (auto it = pubObj.constBegin(); it != pubObj.constEnd(); ++it) {
		const auto bare = uint64(NormalizeChannelBare(it.key().toLongLong()));
		const auto username = it.value().toString().trimmed();
		if (bare > 0 && !username.isEmpty()) {
			out.publicChannelUsernames.insert(bare, username);
		}
	}
	ParseCategoriesArray(obj.value(u"categories"_q).toArray(), out.categories);
	const auto readObj = obj.value(u"lastRead"_q).toObject();
	for (auto it = readObj.constBegin(); it != readObj.constEnd(); ++it) {
		const auto bare = uint64(NormalizeChannelBare(it.key().toLongLong()));
		const auto mid = qint64(it.value().toDouble());
		if (bare > 0 && mid > 0) {
			out.lastReadMsgIds.insert(bare, mid);
		}
	}
	return out;
}

void SaveFeedConfig(uint64 sessionId, const FeedConfigData &cfg, bool notifyConfigChange) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QJsonObject root;
	root.insert(u"version"_q, 2);
	root.insert(u"includeArchived"_q, cfg.includeArchived);
	root.insert(u"keepUnsubscribedPublic"_q, cfg.keepUnsubscribedPublic);
	root.insert(u"hideChannelsFromChatList"_q, cfg.hideChannelsFromChatList);
	root.insert(u"selectedCategory"_q, cfg.selectedCategory);

	QJsonArray selArr;
	for (const auto id : cfg.selectedChannels) {
		selArr.push_back(QString::number(id));
	}
	root.insert(u"selectedChannels"_q, selArr);

	QJsonArray excArr;
	for (const auto id : cfg.excludedChannels) {
		excArr.push_back(QString::number(id));
	}
	root.insert(u"excludedChannels"_q, excArr);

	QJsonObject pubObj;
	for (auto it = cfg.publicChannelUsernames.constBegin();
		it != cfg.publicChannelUsernames.constEnd();
		++it) {
		if (!it.value().trimmed().isEmpty()) {
			pubObj.insert(QString::number(it.key()), it.value().trimmed());
		}
	}
	root.insert(u"publicChannelUsernames"_q, pubObj);

	QJsonArray catsArr;
	for (const auto &cat : cfg.categories) {
		QJsonObject c;
		c.insert(u"id"_q, cat.id);
		c.insert(u"title"_q, cat.title);
		c.insert(u"emoji"_q, cat.emoji);
		c.insert(u"hidden"_q, cat.hidden);
		QJsonArray chs;
		for (const auto ch : cat.channels) {
			chs.push_back(QString::number(ch));
		}
		c.insert(u"channels"_q, chs);
		catsArr.push_back(c);
	}
	root.insert(u"categories"_q, catsArr);

	QJsonObject readObj;
	for (auto it = cfg.lastReadMsgIds.constBegin();
		it != cfg.lastReadMsgIds.constEnd();
		++it) {
		readObj.insert(QString::number(it.key()), qint64(it.value()));
	}
	root.insert(u"lastRead"_q, readObj);

	QFile f(FeedPath(sessionId));
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
	}
	UpdateHiddenCache(sessionId, cfg);
	if (notifyConfigChange) {
		ConfigChangedStream().fire_copy(sessionId);
	}
}

bool IsChannelHiddenInChatList(uint64 sessionId, PeerId peerId) {
	if (!peerIsChannel(peerId)) {
		return false;
	}
	auto &cache = HiddenCache()[sessionId];
	if (!cache.loaded) {
		UpdateHiddenCache(sessionId, LoadFeedConfig(sessionId));
	}
	if (!cache.hideEnabled) {
		return false;
	}
	const auto bare = uint64(peerToChannel(peerId).bare);
	return cache.channels.contains(bare);
}

rpl::producer<> FeedConfigChanges(uint64 sessionId) {
	return ConfigChangedStream().events() | rpl::filter(
		[sessionId](uint64 changed) { return changed == sessionId; }
	) | rpl::to_empty;
}

void ApplyImportedChannels(
		Main::Session *session,
		const std::vector<int64_t> &channels) {
	if (!session || channels.empty()) {
		return;
	}
	auto cfg = LoadFeedConfig(session->userId().bare);
	for (const auto raw : channels) {
		const auto bare = NormalizeChannelBare(raw);
		if (bare > 0) {
			AppendUniqueChannel(cfg.selectedChannels, uint64(bare));
		}
	}
	SaveFeedConfig(session->userId().bare, cfg);
}

void ApplyImportedFeedConfig(
		Main::Session *session,
		bool includeArchived,
		const std::vector<int64_t> &channels,
		const QString &categoriesJson) {
	if (!session) {
		return;
	}
	auto cfg = LoadFeedConfig(session->userId().bare);
	cfg.includeArchived = includeArchived;
	for (const auto raw : channels) {
		const auto bare = NormalizeChannelBare(raw);
		if (bare > 0) {
			AppendUniqueChannel(cfg.selectedChannels, uint64(bare));
		}
	}
	if (!categoriesJson.isEmpty()) {
		const auto doc = QJsonDocument::fromJson(categoriesJson.toUtf8());
		if (doc.isArray()) {
			std::vector<FeedCategory> parsed;
			ParseCategoriesArray(doc.array(), parsed);
			if (!parsed.empty()) {
				cfg.categories = std::move(parsed);
				for (const auto &cat : cfg.categories) {
					for (const auto ch : cat.channels) {
						AppendUniqueChannel(cfg.selectedChannels, ch);
					}
				}
			}
		}
	}
	SaveFeedConfig(session->userId().bare, cfg);
}

std::vector<AvailableChannelEntry> EnumerateAvailableChannels(
		not_null<Main::Session*> session,
		bool includeArchived) {
	auto result = std::vector<AvailableChannelEntry>();
	auto seen = std::set<uint64>();
	const auto scanList = [&](not_null<Dialogs::IndexedList*> list, bool archived) {
		for (const auto &row : list->all()) {
			const auto history = row->history();
			if (!history) {
				continue;
			}
			const auto channel = history->peer->asChannel();
			if (!channel || channel->isMegagroup()) {
				continue;
			}
			const auto bare = uint64(peerToChannel(channel->id).bare);
			if (seen.contains(bare)) {
				continue;
			}
			seen.insert(bare);
			result.push_back({
				.bare = bare,
				.title = channel->name(),
				.username = channel->username(),
				.subscribers = channel->membersCount(),
				.archived = archived,
			});
		}
	};
	scanList(session->data().chatsList()->indexed(), false);
	if (includeArchived) {
		if (const auto folder = session->data().folderLoaded(Data::Folder::kId)) {
			scanList(folder->chatsList()->indexed(), true);
		}
	}
	const auto cfg = LoadFeedConfig(session->userId().bare);
	const auto addUnsubscribed = [&](uint64 bare, const QString &fallbackUsername) {
		if (bare == 0 || seen.contains(bare)) {
			return;
		}
		seen.insert(bare);
		const auto peerId = peerFromChannel(ChannelId(bare));
		const auto loaded = session->data().peerLoaded(peerId);
		if (const auto ch = loaded ? loaded->asChannel() : nullptr) {
			result.push_back({
				.bare = bare,
				.title = ch->name(),
				.username = ch->username().isEmpty() ? fallbackUsername : ch->username(),
				.subscribers = ch->membersCount(),
				.archived = false,
				.isPublicUnsubscribed = true,
			});
		} else if (!fallbackUsername.isEmpty()) {
			result.push_back({
				.bare = bare,
				.title = u"@%1"_q.arg(fallbackUsername),
				.username = fallbackUsername,
				.subscribers = 0,
				.archived = false,
				.isPublicUnsubscribed = true,
			});
		} else {
			result.push_back({
				.bare = bare,
				.title = u"Channel #%1"_q.arg(bare),
				.username = QString(),
				.subscribers = 0,
				.archived = false,
				.isPublicUnsubscribed = true,
			});
		}
	};
	for (auto it = cfg.publicChannelUsernames.constBegin();
		it != cfg.publicChannelUsernames.constEnd();
		++it) {
		addUnsubscribed(it.key(), it.value());
	}
	for (const auto bare : cfg.selectedChannels) {
		addUnsubscribed(bare, cfg.publicChannelUsernames.value(bare));
	}
	return result;
}

std::vector<FeedPostItem> CollectFeedPosts(
		not_null<Main::Session*> session,
		const FeedConfigData &cfg,
		int categoryId,
		int maxPosts) {
	auto targetChannels = cfg.selectedChannels;
	if (categoryId > 0) {
		targetChannels.clear();
		for (const auto &cat : cfg.categories) {
			if (cat.id == categoryId) {
				targetChannels = cat.channels;
				break;
			}
		}
	}
	auto posts = std::vector<FeedPostItem>();
	QHash<QPair<uint64, qint64>, size_t> albumIndex;

	for (const auto bare : targetChannels) {
		if (std::find(
				cfg.excludedChannels.begin(),
				cfg.excludedChannels.end(),
				bare) != cfg.excludedChannels.end()) {
			continue;
		}
		const auto peerId = peerFromChannel(ChannelId(bare));
		const auto peer = session->data().peerLoaded(peerId);
		if (!peer || !peer->isChannel()) {
			continue;
		}
		const auto readWatermark = cfg.lastReadMsgIds.value(bare, 0);
		auto candidateItems = std::vector<HistoryItem*>();
		auto seenMsgIds = QSet<qint64>();

		const auto pushItem = [&](HistoryItem *item) {
			if (!item
				|| !item->isRegular()
				|| item->isService()
				|| item->id.bare <= 0) {
				return;
			}
			const auto mid = qint64(item->id.bare);
			if (seenMsgIds.contains(mid)) {
				return;
			}
			seenMsgIds.insert(mid);
			candidateItems.push_back(item);
		};

		if (const auto history = session->data().historyLoaded(peerId)) {
			for (const auto &block : history->blocks) {
				for (const auto &view : block->messages) {
					pushItem(view->data().get());
				}
			}
			pushItem(history->lastMessage());
		}
		const auto key = (uint64(session->userId().bare) << 32) ^ bare;
		const auto cachedIds = FetchedMessageIds().value(key);
		for (const auto mid : cachedIds) {
			pushItem(session->data().message(peerId, MsgId(mid)));
		}

		for (const auto item : candidateItems) {
			const auto decrypted = AuthorGram::CryptoUi::DecryptPreviewText(
				item,
				item->originalText());
			auto snippet = decrypted.text.trimmed();
			if (snippet.size() > 600) {
				snippet = snippet.left(597) + u"..."_q;
			}
			const auto mediaSummary = MediaSummaryForItem(item);
			if (snippet.isEmpty() && mediaSummary.isEmpty()) {
				continue;
			}
			const auto gid = item->groupId() ? qint64(item->groupId().raw()) : 0;
			const auto viewsComp = item->Get<HistoryMessageViews>();
			const auto viewsCount = viewsComp ? std::max(0, viewsComp->views.count) : 0;
			if (gid != 0) {
				const auto aKey = qMakePair(bare, gid);
				if (const auto it = albumIndex.constFind(aKey);
					it != albumIndex.cend()) {
					auto &existing = posts[*it];
					existing.albumCount += 1;
					if (existing.text.isEmpty() && !snippet.isEmpty()) {
						existing.text = snippet;
					}
					existing.unread = existing.unread || (qint64(item->id.bare) > readWatermark);
					existing.msgId = std::max(existing.msgId, item->id);
					existing.date = std::max(existing.date, qint64(item->date()));
					continue;
				}
				albumIndex.insert(aKey, posts.size());
			}
			posts.push_back({
				.channelBare = bare,
				.msgId = item->id,
				.groupedId = gid,
				.albumCount = 1,
				.date = qint64(item->date()),
				.channelTitle = peer->name(),
				.text = snippet,
				.mediaLabel = mediaSummary,
				.unread = (qint64(item->id.bare) > readWatermark),
				.views = viewsCount,
			});
		}
	}
	std::sort(posts.begin(), posts.end(), [](const FeedPostItem &a, const FeedPostItem &b) {
		if (a.date != b.date) {
			return a.date > b.date;
		}
		if (a.channelBare != b.channelBare) {
			return a.channelBare > b.channelBare;
		}
		return a.msgId.bare > b.msgId.bare;
	});
	if (int(posts.size()) > maxPosts) {
		posts.resize(size_t(maxPosts));
	}
	return posts;
}

void MarkPostRead(
		not_null<Main::Session*> session,
		uint64 channelBare,
		MsgId msgId) {
	if (channelBare == 0 || msgId.bare <= 0) {
		return;
	}
	auto cfg = LoadFeedConfig(session->userId().bare);
	const auto prev = cfg.lastReadMsgIds.value(channelBare, 0);
	if (qint64(msgId.bare) > prev) {
		cfg.lastReadMsgIds.insert(channelBare, qint64(msgId.bare));
		SaveFeedConfig(session->userId().bare, cfg, false);
	}
}

void MarkAllFeedRead(
		not_null<Main::Session*> session,
		const std::vector<FeedPostItem> &posts) {
	auto cfg = LoadFeedConfig(session->userId().bare);
	bool changed = false;
	for (const auto &post : posts) {
		const auto prev = cfg.lastReadMsgIds.value(post.channelBare, 0);
		if (qint64(post.msgId.bare) > prev) {
			cfg.lastReadMsgIds.insert(post.channelBare, qint64(post.msgId.bare));
			changed = true;
		}
	}
	if (changed) {
		SaveFeedConfig(session->userId().bare, cfg, false);
	}
}

FeedBackfillController::FeedBackfillController(
	not_null<Main::Session*> session,
	QObject *parent)
: QObject(parent)
, _session(session) {
}

FeedBackfillController::~FeedBackfillController() {
	cancelActive();
}

void FeedBackfillController::cancelActive() {
	_pendingChannels.clear();
	for (auto it = _activeRequests.constBegin();
		it != _activeRequests.constEnd();
		++it) {
		_session->api().request(it.key()).cancel();
	}
	_activeRequests.clear();
	_syncing = false;
}

bool FeedBackfillController::syncing() const {
	return _syncing.current();
}

rpl::producer<bool> FeedBackfillController::syncingValue() const {
	return _syncing.value();
}

rpl::producer<> FeedBackfillController::postsUpdated() const {
	return _updated.events();
}

void FeedBackfillController::syncChannels(
		const std::vector<uint64> &channelIds,
		bool loadOlder) {
	cancelActive();
	_loadOlder = loadOlder;
	_pendingChannels = channelIds;
	if (_pendingChannels.empty()) {
		return;
	}
	_syncing = true;
	pumpQueue();
}

void FeedBackfillController::pumpQueue() {
	const auto guard = QPointer<FeedBackfillController>(this);
	const auto cfg = LoadFeedConfig(_session->userId().bare);
	while (int(_activeRequests.size()) < kBatchConcurrency && !_pendingChannels.empty()) {
		const auto bare = _pendingChannels.front();
		_pendingChannels.erase(_pendingChannels.begin());

		const auto peerId = peerFromChannel(ChannelId(bare));
		const auto peer = _session->data().peerLoaded(peerId);
		if (!peer || !peer->isChannel()) {
			const auto username = cfg.publicChannelUsernames.value(bare).trimmed();
			if (username.isEmpty()) {
				continue;
			}
			const auto resolveReq = _session->api().request(MTPcontacts_ResolveUsername(
				MTP_flags(0),
				MTP_string(username),
				MTP_string()
			)).done([guard, bare](
					const MTPcontacts_ResolvedPeer &result,
					mtpRequestId rid) {
				const auto self = guard.data();
				if (!self) {
					return;
				}
				self->_activeRequests.remove(int(rid));
				const auto &data = result.c_contacts_resolvedPeer();
				self->_session->data().processUsers(data.vusers());
				self->_session->data().processChats(data.vchats());
				if (const auto resolved = self->_session->data().peerLoaded(
						peerFromChannel(ChannelId(bare)))) {
					if (resolved->isChannel()) {
						self->_pendingChannels.insert(self->_pendingChannels.begin(), bare);
					}
				}
				self->pumpQueue();
			}).fail([guard](const MTP::Error &, mtpRequestId rid) {
				const auto self = guard.data();
				if (!self) {
					return;
				}
				self->_activeRequests.remove(int(rid));
				self->pumpQueue();
			}).send();
			_activeRequests.insert(int(resolveReq), bare);
			continue;
		}
		MsgId offsetId = 0;
		if (_loadOlder) {
			const auto key = (uint64(_session->userId().bare) << 32) ^ bare;
			const auto existing = FetchedMessageIds().value(key);
			qint64 minId = 0;
			for (const auto mid : existing) {
				if (minId == 0 || mid < minId) {
					minId = mid;
				}
			}
			offsetId = MsgId(minId);
		}
		const auto reqId = _session->api().request(MTPmessages_GetHistory(
			peer->input(),
			MTP_int(offsetId),
			MTP_int(0),
			MTP_int(0),
			MTP_int(kPerChannelLimit),
			MTP_int(0),
			MTP_int(0),
			MTP_long(0)
		)).done([guard, bare](
				const MTPmessages_Messages &result,
				mtpRequestId rid) {
			const auto self = guard.data();
			if (!self) {
				return;
			}
			self->_activeRequests.remove(int(rid));
			const QVector<MTPMessage> emptyList;
			const QVector<MTPMessage> *histList = &emptyList;
			auto &owner = self->_session->data();
			switch (result.type()) {
			case mtpc_messages_messages: {
				const auto &d = result.c_messages_messages();
				owner.processUsers(d.vusers());
				owner.processChats(d.vchats());
				histList = &d.vmessages().v;
			} break;
			case mtpc_messages_messagesSlice: {
				const auto &d = result.c_messages_messagesSlice();
				owner.processUsers(d.vusers());
				owner.processChats(d.vchats());
				histList = &d.vmessages().v;
			} break;
			case mtpc_messages_channelMessages: {
				const auto &d = result.c_messages_channelMessages();
				owner.processUsers(d.vusers());
				owner.processChats(d.vchats());
				histList = &d.vmessages().v;
			} break;
			default: break;
			}
			const auto key = (uint64(self->_session->userId().bare) << 32) ^ bare;
			auto &cacheSet = FetchedMessageIds()[key];
			for (const auto &msg : *histList) {
				if (const auto item = owner.addNewMessage(
						msg,
						MessageFlags(),
						NewMessageType::Existing)) {
					if (item->id.bare > 0) {
						cacheSet.insert(qint64(item->id.bare));
					}
				}
			}
			self->_updated.fire({});
			self->pumpQueue();
		}).fail([guard](const MTP::Error &, mtpRequestId rid) {
			const auto self = guard.data();
			if (!self) {
				return;
			}
			self->_activeRequests.remove(int(rid));
			self->pumpQueue();
		}).send();
		_activeRequests.insert(int(reqId), bare);
	}
	if (_activeRequests.isEmpty() && _pendingChannels.empty()) {
		_syncing = false;
		_updated.fire({});
	}
}

} // namespace AuthorGram::Feed
