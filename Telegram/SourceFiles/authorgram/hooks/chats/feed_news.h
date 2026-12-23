#pragma once

#include "base/basic_types.h"

#include <QtCore/QString>
#include <gsl/pointers>
#include <rpl/lifetime.h>
#include <rpl/producer.h>

#include <vector>

struct FullMsgId;
struct MsgId;
struct PeerId;

namespace Main {
class Session;
} // namespace Main

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Hooks {

struct ServerlessFeedTab {
	int id = 0;
	QString title;
};

[[nodiscard]] bool IsServerlessFeedChannel(
	gsl::not_null<Main::Session*> session,
	PeerId peerId,
	int categoryId);

[[nodiscard]] std::vector<FullMsgId> CollectServerlessFeedIds(
	gsl::not_null<Main::Session*> session,
	int categoryId,
	const QString &query,
	int maxPosts = 200);

void TriggerServerlessFeedSync(
	gsl::not_null<Main::Session*> session,
	int categoryId,
	bool loadOlder,
	Fn<void(bool syncDone, bool exhausted)> onUpdate,
	rpl::lifetime &lifetime);

[[nodiscard]] rpl::producer<> ServerlessFeedConfigChanges(
	gsl::not_null<Main::Session*> session);

[[nodiscard]] std::vector<ServerlessFeedTab> ServerlessFeedTabs(
	gsl::not_null<Main::Session*> session);

void MarkServerlessFeedPostRead(
	gsl::not_null<Main::Session*> session,
	PeerId peerId,
	MsgId msgId);

void MarkAllServerlessFeedRead(
	gsl::not_null<Main::Session*> session,
	int categoryId);

void ShowServerlessFeedChannelsBox(
	gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram::Hooks
