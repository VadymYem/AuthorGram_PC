#pragma once

#include "base/basic_types.h"

#include "data/data_peer_id.h"

#include <rpl/producer.h>

#include <QtCore/QMap>
#include <QtCore/QObject>
#include <QtCore/QString>

#include <cstdint>
#include <vector>

class PeerData;

namespace Main {
class Session;
} // namespace Main

namespace AuthorGram::Feed {

struct FeedCategory {
	int id = 0;
	QString title;
	QString emoji;
	std::vector<uint64> channels;
	bool hidden = false;
};

struct FeedConfigData {
	bool includeArchived = false;
	bool keepUnsubscribedPublic = false;
	bool hideChannelsFromChatList = false;
	int selectedCategory = 0;
	std::vector<uint64> selectedChannels;
	std::vector<uint64> excludedChannels;
	QMap<uint64, QString> publicChannelUsernames;
	std::vector<FeedCategory> categories;
	QMap<uint64, qint64> lastReadMsgIds;
};

struct FeedPostItem {
	uint64 channelBare = 0;
	MsgId msgId = 0;
	qint64 groupedId = 0;
	int albumCount = 1;
	qint64 date = 0;
	QString channelTitle;
	QString text;
	QString mediaLabel;
	bool unread = false;
	int views = 0;
};

struct AvailableChannelEntry {
	uint64 bare = 0;
	QString title;
	QString username;
	int subscribers = 0;
	bool archived = false;
	bool isPublicUnsubscribed = false;
};

[[nodiscard]] int64_t NormalizeChannelBare(int64_t id);
[[nodiscard]] FeedConfigData LoadFeedConfig(uint64 sessionId);
void SaveFeedConfig(uint64 sessionId, const FeedConfigData &cfg, bool notifyConfigChange = true);
[[nodiscard]] bool IsChannelHiddenInChatList(uint64 sessionId, PeerId peerId);
[[nodiscard]] rpl::producer<> FeedConfigChanges(uint64 sessionId);

void ApplyImportedChannels(
	Main::Session *session,
	const std::vector<int64_t> &channels);

void ApplyImportedFeedConfig(
	Main::Session *session,
	bool includeArchived,
	const std::vector<int64_t> &channels,
	const QString &categoriesJson);

[[nodiscard]] std::vector<AvailableChannelEntry> EnumerateAvailableChannels(
	not_null<Main::Session*> session,
	bool includeArchived);

[[nodiscard]] std::vector<FeedPostItem> CollectFeedPosts(
	not_null<Main::Session*> session,
	const FeedConfigData &cfg,
	int categoryId,
	int maxPosts = 100);

void MarkPostRead(
	not_null<Main::Session*> session,
	uint64 channelBare,
	MsgId msgId);

void MarkAllFeedRead(
	not_null<Main::Session*> session,
	const std::vector<FeedPostItem> &posts);

class FeedBackfillController final : public QObject {
public:
	explicit FeedBackfillController(
		not_null<Main::Session*> session,
		QObject *parent = nullptr);
	~FeedBackfillController() override;

	void syncChannels(
		const std::vector<uint64> &channelIds,
		bool loadOlder);

	[[nodiscard]] bool syncing() const;
	[[nodiscard]] rpl::producer<bool> syncingValue() const;
	[[nodiscard]] rpl::producer<> postsUpdated() const;

private:
	void pumpQueue();
	void cancelActive();

	not_null<Main::Session*> _session;
	std::vector<uint64> _pendingChannels;
	QMap<int, uint64> _activeRequests;
	bool _loadOlder = false;
	rpl::variable<bool> _syncing = false;
	rpl::event_stream<> _updated;
};

} // namespace AuthorGram::Feed
