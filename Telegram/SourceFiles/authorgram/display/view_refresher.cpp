#include "authorgram/hooks/display/view_refresher.h"

#include "authorgram/core/options.h"
#include "data/data_changes.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "main/main_session.h"

#include <QtCore/QSet>
#include <vector>

namespace AuthorGram {

void ViewRefresher::Attach(not_null<Main::Session*> session) {
	ForDevice().changes(
	) | rpl::filter([](std::string_view key) {
		return RegisteredOptions().HasFlag(key, Flag::RefreshMessageView);
	}
	) | rpl::on_next([session](std::string_view) {
		Refresh(session->data());
	}, session->lifetime());
	ForAccount(session).changes(
	) | rpl::filter([](std::string_view key) {
		return RegisteredOptions().HasFlag(key, Flag::RefreshMessageView);
	}
	) | rpl::on_next([session](std::string_view) {
		Refresh(session->data());
	}, session->lifetime());
}

void ViewRefresher::Refresh(Data::Session &data) {
	auto ids = std::vector<FullMsgId>();
	for (const auto &peer : data._messages) {
		for (const auto &message : peer.second) {
			if (message.second->mainView()) {
				ids.push_back(message.second->fullId());
			} else {
				data.requestItemTextRefresh(message.second.get());
			}
		}
	}
	auto updatedHistories = QSet<History*>();
	for (const auto id : ids) {
		if (const auto item = data.message(id); item && item->mainView()) {
			data.requestItemTextRefresh(item);
			data.requestItemViewRefresh(item);
			if (const auto refreshed = data.message(id);
				refreshed && refreshed->mainView()) {
				data.requestItemResize(refreshed);
				data.session().changes().messageUpdated(
					refreshed,
					Data::MessageUpdate::Flag::Edited);
				const auto history = refreshed->history();
				if (!updatedHistories.contains(history)) {
					updatedHistories.insert(history);
					history->updateChatListEntry();
				}
			}
		}
	}
}

} // namespace AuthorGram
