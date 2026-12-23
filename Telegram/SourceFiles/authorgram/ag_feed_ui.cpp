#include "authorgram/ag_feed_ui.h"
#include "authorgram/hooks/chats/feed_news.h"

#include "authorgram/ag_crypto_ui.h"
#include "authorgram/ag_feed_channels_box.h"
#include "authorgram/ag_feed_model.h"
#include "data/data_groups.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_session.h"
#include "dialogs/dialogs_news_section.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "window/window_session_controller.h"

#include "base/flat_set.h"
#include <QtCore/QPointer>

#include <algorithm>
#include <memory>

namespace AuthorGram::Feed {
namespace {

[[nodiscard]] std::vector<uint64> TargetChannelsForCategory(
		const FeedConfigData &cfg,
		int categoryId) {
	auto result = cfg.selectedChannels;
	if (categoryId > 0) {
		result.clear();
		for (const auto &cat : cfg.categories) {
			if (cat.id == categoryId) {
				result = cat.channels;
				break;
			}
		}
	}
	result.erase(
		std::remove_if(
			result.begin(),
			result.end(),
			[&](uint64 id) {
				return std::find(
					cfg.excludedChannels.begin(),
					cfg.excludedChannels.end(),
					id) != cfg.excludedChannels.end();
			}),
		result.end());
	return result;
}

} // namespace

void ShowFeedChannelsBox(Window::SessionController *controller) {
	ShowFeedChannelsBoxImpl(controller, nullptr);
}

void ShowFeedBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	controller->showSection(
		std::make_shared<Dialogs::NewsMemento>(true),
		Window::SectionShow::Way::Forward);
}

} // namespace AuthorGram::Feed

namespace AuthorGram::Hooks {

bool IsServerlessFeedChannel(
		not_null<Main::Session*> session,
		PeerId peerId,
		int categoryId) {
	if (!peerIsChannel(peerId)) {
		return false;
	}
	const auto bare = uint64(peerToChannel(peerId).bare);
	const auto cfg = Feed::LoadFeedConfig(session->userId().bare);
	const auto targets = Feed::TargetChannelsForCategory(cfg, categoryId);
	return std::find(targets.begin(), targets.end(), bare) != targets.end();
}

std::vector<FullMsgId> CollectServerlessFeedIds(
		not_null<Main::Session*> session,
		int categoryId,
		const QString &query,
		int maxPosts) {
	const auto cfg = Feed::LoadFeedConfig(session->userId().bare);
	const auto posts = Feed::CollectFeedPosts(
		session,
		cfg,
		categoryId,
		std::max(maxPosts, 1));
	const auto needle = query.trimmed().toLower();
	auto result = std::vector<FullMsgId>();
	auto seen = base::flat_set<FullMsgId>();
	result.reserve(posts.size());
	auto &owner = session->data();
	auto &groups = owner.groups();

	const auto push = [&](FullMsgId id) {
		if (id.peer && id.msg > 0 && !seen.contains(id)) {
			seen.insert(id);
			result.push_back(id);
		}
	};

	for (const auto &post : posts) {
		if (!needle.isEmpty()) {
			const auto matches = post.channelTitle.toLower().contains(needle)
				|| post.text.toLower().contains(needle);
			if (!matches) {
				continue;
			}
		}
		const auto peerId = peerFromChannel(ChannelId(post.channelBare));
		const auto fullId = FullMsgId(peerId, post.msgId);
		if (const auto item = owner.message(fullId)) {
			if (const auto group = groups.find(item)) {
				for (const auto &member : group->items) {
					push(member->fullId());
				}
				continue;
			}
		}
		push(fullId);
	}
	return result;
}

void TriggerServerlessFeedSync(
		not_null<Main::Session*> session,
		int categoryId,
		bool loadOlder,
		Fn<void(bool syncDone, bool exhausted)> onUpdate,
		rpl::lifetime &lifetime) {
	const auto cfg = Feed::LoadFeedConfig(session->userId().bare);
	const auto targets = Feed::TargetChannelsForCategory(cfg, categoryId);
	if (targets.empty()) {
		if (onUpdate) {
			onUpdate(true, true);
		}
		return;
	}
	const auto controller = std::make_shared<Feed::FeedBackfillController>(
		session);
	lifetime.add([controller] {
		// Destroying FeedBackfillController cancels active MTP requests.
	});
	const auto finished = std::make_shared<bool>(false);
	controller->postsUpdated(
	) | rpl::on_next([=] {
		if (!controller->syncing()) {
			if (*finished) {
				return;
			}
			*finished = true;
			if (onUpdate) {
				onUpdate(true, false);
			}
		} else if (onUpdate) {
			onUpdate(false, false);
		}
	}, lifetime);
	controller->syncChannels(targets, loadOlder);
}

rpl::producer<> ServerlessFeedConfigChanges(
		not_null<Main::Session*> session) {
	return Feed::FeedConfigChanges(session->userId().bare);
}

std::vector<ServerlessFeedTab> ServerlessFeedTabs(
		not_null<Main::Session*> session) {
	const auto cfg = Feed::LoadFeedConfig(session->userId().bare);
	auto tabs = std::vector<ServerlessFeedTab>();
	tabs.push_back({
		.id = 0,
		.title = tr::lng_authorgram_feed_all(tr::now),
	});
	for (const auto &cat : cfg.categories) {
		if (cat.hidden || cat.id <= 0 || cat.title.isEmpty()) {
			continue;
		}
		tabs.push_back({
			.id = cat.id,
			.title = cat.emoji.isEmpty()
				? cat.title
				: (cat.emoji + u" "_q + cat.title),
		});
	}
	return tabs;
}

void MarkServerlessFeedPostRead(
		not_null<Main::Session*> session,
		PeerId peerId,
		MsgId msgId) {
	if (!peerIsChannel(peerId) || msgId.bare <= 0) {
		return;
	}
	Feed::MarkPostRead(session, uint64(peerToChannel(peerId).bare), msgId);
}

void MarkAllServerlessFeedRead(
		not_null<Main::Session*> session,
		int categoryId) {
	const auto cfg = Feed::LoadFeedConfig(session->userId().bare);
	const auto posts = Feed::CollectFeedPosts(session, cfg, categoryId, 500);
	Feed::MarkAllFeedRead(session, posts);
}

void ShowServerlessFeedChannelsBox(
		not_null<Window::SessionController*> controller) {
	Feed::ShowFeedChannelsBoxImpl(controller, nullptr);
}

} // namespace AuthorGram::Hooks
