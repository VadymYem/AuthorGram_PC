#include "authorgram/ag_bookmarks_ui.h"

#include "authorgram/ag_crypto_ui.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "authorgram/hooks/menu/actions.h"
#include "settings.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/menu/menu.h"
#include "ui/widgets/menu/menu_action.h"
#include "ui/widgets/popup_menu.h"
#include "window/section_widget.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

#include <algorithm>
#include <vector>

namespace AuthorGram::Bookmarks {
namespace {

constexpr auto kMaxBookmarks = 500;

struct BookmarkEntry {
	uint64 peerId = 0;
	qint64 msgId = 0;
	qint64 date = 0;
	QString peerTitle;
	QString preview;
};

[[nodiscard]] QString FilePath(not_null<const Main::Session*> session) {
	return cWorkingDir() + u"tdata/authorgram/bookmarks_%1.json"_q.arg(
		QString::number(session->userId().bare));
}

[[nodiscard]] std::vector<BookmarkEntry> LoadEntries(
		not_null<const Main::Session*> session) {
	auto out = std::vector<BookmarkEntry>();
	QFile f(FilePath(session));
	if (!f.open(QIODevice::ReadOnly)) {
		return out;
	}
	const auto arr = QJsonDocument::fromJson(f.read(2 * 1024 * 1024)).array();
	for (const auto &v : arr) {
		const auto obj = v.toObject();
		const auto pid = obj.value(u"peerId"_q).toString().toULongLong();
		const auto mid = obj.value(u"msgId"_q).toString().toLongLong();
		if (!pid || mid <= 0) {
			continue;
		}
		out.push_back({
			.peerId = pid,
			.msgId = mid,
			.date = obj.value(u"date"_q).toInteger(),
			.peerTitle = obj.value(u"peerTitle"_q).toString(),
			.preview = obj.value(u"preview"_q).toString(),
		});
	}
	return out;
}

void SaveEntries(
		not_null<const Main::Session*> session,
		const std::vector<BookmarkEntry> &entries) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QJsonArray arr;
	for (const auto &e : entries) {
		arr.push_back(QJsonObject{
			{ u"peerId"_q, QString::number(e.peerId) },
			{ u"msgId"_q, QString::number(e.msgId) },
			{ u"date"_q, e.date },
			{ u"peerTitle"_q, e.peerTitle },
			{ u"preview"_q, e.preview },
		});
	}
	QFile f(FilePath(session));
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(arr).toJson(QJsonDocument::Compact));
	}
}

} // namespace

bool IsBookmarked(not_null<HistoryItem*> item) {
	if (!item->isRegular() || item->id.bare <= 0) {
		return false;
	}
	const auto session = &item->history()->session();
	const auto pid = item->history()->peer->id.value;
	const auto mid = item->id.bare;
	const auto list = LoadEntries(session);
	return std::any_of(list.begin(), list.end(), [&](const BookmarkEntry &e) {
		return e.peerId == pid && e.msgId == mid;
	});
}

void Toggle(
		Window::SessionController *controller,
		not_null<HistoryItem*> item) {
	if (!controller || !item->isRegular() || item->id.bare <= 0) {
		return;
	}
	const auto session = &item->history()->session();
	const auto pid = item->history()->peer->id.value;
	const auto mid = item->id.bare;
	auto list = LoadEntries(session);
	const auto it = std::find_if(list.begin(), list.end(), [&](const BookmarkEntry &e) {
		return e.peerId == pid && e.msgId == mid;
	});
	if (it != list.end()) {
		list.erase(it);
		SaveEntries(session, list);
		controller->showToast(tr::lng_authorgram_bookmark_removed(tr::now));
		return;
	}
	auto preview = AuthorGram::CryptoUi::DecryptPreviewText(
		item,
		item->originalText()).text.simplified().left(160);
	if (preview.isEmpty() && item->media()) {
		preview = u"[Media]"_q;
	}
	list.insert(list.begin(), BookmarkEntry{
		.peerId = pid,
		.msgId = mid,
		.date = qint64(item->date()),
		.peerTitle = item->history()->peer->name(),
		.preview = preview,
	});
	if (int(list.size()) > kMaxBookmarks) {
		list.resize(kMaxBookmarks);
	}
	SaveEntries(session, list);
	controller->showToast(tr::lng_authorgram_bookmark_added(tr::now));
}

void InsertMessageAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller
		|| !item->isRegular() || item->isService() || item->id.bare <= 0) {
		return;
	}
	const auto marked = IsBookmarked(item);
	const auto id = item->fullId();
	auto widget = base::make_unique_q<Ui::Menu::Action>(
		menu->menu(),
		menu->menu()->st(),
		marked
			? tr::lng_authorgram_bookmark_remove(tr::now)
			: tr::lng_authorgram_bookmark_add(tr::now),
		crl::guard(controller, [=] {
			if (const auto resolved = controller->session().data().message(id)) {
				Toggle(controller, resolved);
			}
		}),
		&st::menuIconSavedMessages,
		&st::menuIconSavedMessages);
	menu->addAction(std::move(widget));
}

void ShowBookmarksBox(
		Window::SessionController *controller,
		PeerData *filterPeer) {
	if (!controller) {
		return;
	}
	const auto session = &controller->session();
	const auto entries = LoadEntries(session);
	const auto filterPid = filterPeer ? filterPeer->id.value : uint64(0);
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_bookmarks_title());
		auto shown = 0;
		for (const auto &entry : entries) {
			if (filterPid && entry.peerId != filterPid) {
				continue;
			}
			++shown;
			const auto pid = entry.peerId;
			const auto mid = MsgId(entry.msgId);
			auto previewText = entry.preview;
			if (AuthorGram::CryptoUi::IsEncryptedPayloadText(previewText)) {
				if (const auto msg = session->data().message(
						PeerId(PeerIdHelper(pid)),
						mid)) {
					previewText = AuthorGram::CryptoUi::DecryptPreviewText(
						msg,
						TextWithEntities{ previewText }).text;
				}
			}
			const auto stamp = QDateTime::fromSecsSinceEpoch(entry.date)
				.toString(u"dd MMM yyyy, HH:mm"_q);
			const auto label = u"%1 · %2\n%3"_q.arg(
				entry.peerTitle,
				stamp,
				previewText);
			const auto btn = box->addRow(object_ptr<Ui::SettingsButton>(
				box,
				rpl::single(label),
				st::settingsButtonNoIcon));
			btn->setClickedCallback([=] {
				const auto peer = session->data().peer(PeerId(PeerIdHelper(pid)));
				box->closeBox();
				controller->showPeerHistory(
					peer,
					Window::SectionShow::Way::Forward,
					mid);
			});
		}
		if (shown == 0) {
			box->addRow(object_ptr<Ui::FlatLabel>(
				box,
				tr::lng_authorgram_bookmarks_empty(),
				st::boxLabel));
		}
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Bookmarks
