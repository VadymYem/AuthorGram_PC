#include "authorgram/ag_lyrics_ui.h"

#include "authorgram/adapters/qtnetwork/manager.h"
#include "base/weak_ptr.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_session.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/menu/menu.h"
#include "ui/widgets/menu/menu_action.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QUrlQuery>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

namespace AuthorGram::Lyrics {

void InsertMessageAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller) {
		return;
	}
	const auto media = item->media();
	const auto doc = media ? media->document() : nullptr;
	if (!doc || !doc->isSong()) {
		return;
	}
	const auto id = item->fullId();
	auto widget = base::make_unique_q<Ui::Menu::Action>(
		menu->menu(),
		menu->menu()->st(),
		tr::lng_authorgram_lyrics_action(tr::now),
		crl::guard(controller, [=] {
			if (const auto resolved = controller->session().data().message(id)) {
				ShowLyricsForItem(controller, resolved);
			}
		}),
		&st::menuIconTranslate,
		&st::menuIconTranslate);
	menu->addAction(std::move(widget));
}

void ShowLyricsForItem(
		Window::SessionController *controller,
		HistoryItem *item) {
	if (!controller || !item) {
		return;
	}
	const auto media = item->media();
	const auto doc = media ? media->document() : nullptr;
	const auto song = doc ? doc->song() : nullptr;
	if (!doc || !song) {
		return;
	}
	const auto title = song->title.trimmed();
	const auto artist = song->performer.trimmed();
	if (title.isEmpty()) {
		controller->showToast(tr::lng_authorgram_lyrics_empty(tr::now));
		return;
	}
	QUrl url(u"https://lrclib.net/api/search"_q);
	QUrlQuery query;
	query.addQueryItem(u"track_name"_q, title);
	if (!artist.isEmpty()) {
		query.addQueryItem(u"artist_name"_q, artist);
	}
	url.setQuery(query);
	QNetworkRequest req(url);
	req.setTransferTimeout(15000);
	req.setRawHeader("User-Agent", "AuthorGramDesktop/1.0");
	controller->showToast(tr::lng_authorgram_lyrics_loading(tr::now));
	const auto weak = base::make_weak(controller);
	const auto reply = AuthorGram::Adapters::SharedNetwork().get(req);
	QObject::connect(reply, &QNetworkReply::finished, reply, [=] {
		const auto status = reply->attribute(
			QNetworkRequest::HttpStatusCodeAttribute).toInt();
		const auto netErr = reply->error();
		const auto data = reply->read(1024 * 1024);
		reply->deleteLater();
		const auto ctrl = weak.get();
		if (!ctrl) {
			return;
		}
		if (netErr != QNetworkReply::NoError || status < 200 || status >= 300) {
			ctrl->showToast(tr::lng_authorgram_lyrics_empty(tr::now));
			return;
		}
		const auto arr = QJsonDocument::fromJson(data).array();
		QString lyricsText;
		for (const auto &v : arr) {
			const auto obj = v.toObject();
			const auto plain = obj.value(u"plainLyrics"_q).toString().trimmed();
			const auto synced = obj.value(u"syncedLyrics"_q).toString().trimmed();
			if (!plain.isEmpty()) {
				lyricsText = plain;
				break;
			}
			if (!synced.isEmpty()) {
				lyricsText = synced;
				break;
			}
		}
		if (lyricsText.isEmpty()) {
			ctrl->showToast(tr::lng_authorgram_lyrics_empty(tr::now));
			return;
		}
		const auto header = artist.isEmpty() ? title : (artist + u" — "_q + title);
		ctrl->show(Box([=](not_null<Ui::GenericBox*> box) {
			box->setTitle(header);
			const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
				box,
				rpl::single(lyricsText),
				st::boxLabel));
			label->setSelectable(true);
			box->addButton(tr::lng_close(), [=] { box->closeBox(); });
		}));
	});
}

} // namespace AuthorGram::Lyrics
