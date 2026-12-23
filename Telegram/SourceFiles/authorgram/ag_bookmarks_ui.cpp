#include "authorgram/ag_bookmarks_ui.h"

#include "authorgram/ag_crypto_ui.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"
#include "ui/boxes/confirm_box.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/text/text_utilities.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/menu/menu.h"
#include "ui/widgets/menu/menu_action.h"
#include "ui/widgets/popup_menu.h"
#include "ui/wrap/vertical_layout.h"
#include "window/section_widget.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QHash>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

#include <algorithm>
#include <memory>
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

struct SessionCache {
	bool loaded = false;
	std::vector<BookmarkEntry> entries;
};

QHash<uint64, SessionCache> &Caches() {
	static QHash<uint64, SessionCache> map;
	return map;
}

[[nodiscard]] QString FilePath(not_null<const Main::Session*> session) {
	return cWorkingDir() + u"tdata/authorgram/bookmarks_%1.json"_q.arg(
		QString::number(session->userId().bare));
}

[[nodiscard]] const std::vector<BookmarkEntry> &LoadEntries(
		not_null<const Main::Session*> session) {
	auto &cache = Caches()[session->userId().bare];
	if (cache.loaded) {
		return cache.entries;
	}
	cache.loaded = true;
	cache.entries.clear();
	QFile f(FilePath(session));
	if (!f.open(QIODevice::ReadOnly)) {
		return cache.entries;
	}
	const auto arr = QJsonDocument::fromJson(f.read(2 * 1024 * 1024)).array();
	for (const auto &v : arr) {
		const auto obj = v.toObject();
		const auto pid = obj.value(u"peerId"_q).toString().toULongLong();
		const auto mid = obj.value(u"msgId"_q).toString().toLongLong();
		if (!pid || mid <= 0) {
			continue;
		}
		cache.entries.push_back({
			.peerId = pid,
			.msgId = mid,
			.date = obj.value(u"date"_q).toInteger(),
			.peerTitle = obj.value(u"peerTitle"_q).toString(),
			.preview = obj.value(u"preview"_q).toString(),
		});
	}
	return cache.entries;
}

void SaveEntries(
		not_null<const Main::Session*> session,
		std::vector<BookmarkEntry> entries) {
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
	auto &cache = Caches()[session->userId().bare];
	cache.loaded = true;
	cache.entries = std::move(entries);
}

void RemoveOne(
		not_null<const Main::Session*> session,
		uint64 peerId,
		qint64 msgId) {
	auto list = LoadEntries(session);
	const auto oldSize = list.size();
	list.erase(
		std::remove_if(list.begin(), list.end(), [&](const BookmarkEntry &e) {
			return e.peerId == peerId && e.msgId == msgId;
		}),
		list.end());
	if (list.size() != oldSize) {
		SaveEntries(session, std::move(list));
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
	const auto &list = LoadEntries(session);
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
		SaveEntries(session, std::move(list));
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
	SaveEntries(session, std::move(list));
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
	const auto filterPid = filterPeer ? filterPeer->id.value : uint64(0);
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(st::boxWideWidth);
		box->setTitle(tr::lng_authorgram_bookmarks_title());
		const auto searchField = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			tr::lng_dlg_filter()));
		Ui::AddSkip(box->verticalLayout(), 6);
		const auto listWrap = box->addRow(object_ptr<Ui::VerticalLayout>(box));

		const auto rebuildRef = std::make_shared<Fn<void()>>();
		*rebuildRef = [=] {
			while (listWrap->count() > 0) {
				delete listWrap->widgetAt(0);
			}
			const auto &entries = LoadEntries(session);
			const auto query = searchField->getLastText().trimmed().toLower();
			auto shown = 0;
			for (const auto &entry : entries) {
				if (filterPid && entry.peerId != filterPid) {
					continue;
				}
				auto previewText = entry.preview;
				if (AuthorGram::CryptoUi::IsEncryptedPayloadText(previewText)) {
					if (const auto msg = session->data().message(
							PeerId(PeerIdHelper(entry.peerId)),
							MsgId(entry.msgId))) {
						previewText = AuthorGram::CryptoUi::DecryptPreviewText(
							msg,
							TextWithEntities{ previewText }).text;
					}
				}
				if (!query.isEmpty()
					&& !entry.peerTitle.toLower().contains(query)
					&& !previewText.toLower().contains(query)) {
					continue;
				}
				++shown;
				const auto pid = entry.peerId;
				const auto mid = MsgId(entry.msgId);
				const auto stamp = QDateTime::fromSecsSinceEpoch(entry.date)
					.toString(u"dd MMM yyyy, HH:mm"_q);

				const auto card = listWrap->add(
					object_ptr<Ui::RpWidget>(listWrap),
					QMargins(0, 0, 0, 8));
				card->paintRequest() | rpl::on_next([=] {
					auto p = Painter(card);
					auto hq = PainterHighQualityEnabler(p);
					const auto r = card->rect().marginsRemoved(QMargins(1, 1, 1, 1));
					p.setPen(QPen(st::shadowFg->c, st::lineWidth));
					p.setBrush(st::windowBgOver);
					p.drawRoundedRect(r, 10, 10);
				}, card->lifetime());

				const auto titleLabel = Ui::CreateChild<Ui::FlatLabel>(
					card,
					rpl::single(Ui::Text::Bold(entry.peerTitle).append(
						u" · %1"_q.arg(stamp))),
					st::boxLabel);
				const auto bodyLabel = Ui::CreateChild<Ui::FlatLabel>(
					card,
					rpl::single(previewText),
					st::boxDividerLabel);
				const auto openBtn = Ui::CreateChild<Ui::LinkButton>(
					card,
					tr::lng_authorgram_feed_open_post(tr::now));
				const auto removeBtn = Ui::CreateChild<Ui::LinkButton>(
					card,
					tr::lng_authorgram_bookmarks_delete(tr::now));
				openBtn->setClickedCallback([=] {
					const auto peer = session->data().peer(PeerId(PeerIdHelper(pid)));
					box->closeBox();
					controller->showPeerHistory(
						peer,
						Window::SectionShow::Way::Forward,
						mid);
				});
				removeBtn->setClickedCallback([=] {
					RemoveOne(session, pid, mid.bare);
					controller->showToast(tr::lng_authorgram_bookmark_removed(tr::now));
					if (*rebuildRef) {
						(*rebuildRef)();
					}
				});
				card->widthValue() | rpl::on_next([=](int w) {
					if (w <= 0) {
						return;
					}
					constexpr auto kPad = 10;
					const auto avail = std::max(100, w - kPad * 2);
					titleLabel->resizeToWidth(avail);
					bodyLabel->resizeToWidth(avail);
					titleLabel->moveToLeft(kPad, kPad, w);
					bodyLabel->moveToLeft(kPad, kPad + titleLabel->height() + 4, w);
					const auto actY = kPad + titleLabel->height() + 4 + bodyLabel->height() + 6;
					openBtn->moveToLeft(kPad, actY, w);
					removeBtn->moveToRight(kPad, actY, w);
					card->resize(w, actY + std::max(openBtn->height(), removeBtn->height()) + kPad);
				}, card->lifetime());
				card->show();
			}
			if (shown == 0) {
				listWrap->add(object_ptr<Ui::FlatLabel>(
					listWrap,
					tr::lng_authorgram_bookmarks_empty(),
					st::boxLabel));
			}
			listWrap->resizeToWidth(listWrap->width());
		};

		(*rebuildRef)();
		searchField->changes() | rpl::on_next([=] {
			if (*rebuildRef) {
				(*rebuildRef)();
			}
		}, searchField->lifetime());

		box->addLeftButton(tr::lng_authorgram_bookmarks_clear_all(), [=] {
			if (LoadEntries(session).empty()) {
				return;
			}
			controller->show(Ui::MakeConfirmBox({
				.text = tr::lng_authorgram_bookmarks_clear_confirm(),
				.confirmed = [=](Fn<void()> &&close) {
					close();
					auto remaining = std::vector<BookmarkEntry>();
					if (filterPid) {
						for (const auto &e : LoadEntries(session)) {
							if (e.peerId != filterPid) {
								remaining.push_back(e);
							}
						}
					}
					SaveEntries(session, std::move(remaining));
					if (*rebuildRef) {
						(*rebuildRef)();
					}
				},
				.confirmText = tr::lng_authorgram_bookmarks_clear_all(),
				.confirmStyle = &st::attentionBoxButton,
			}));
		});
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Bookmarks
