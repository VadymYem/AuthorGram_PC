#include "authorgram/ag_feed_ui.h"

#include "authorgram/ag_badges_ui.h"
#include "authorgram/ag_feed_model.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_file_origin.h"
#include "data/data_media_types.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "data/data_photo.h"
#include "data/data_photo_media.h"
#include "data/data_session.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/effects/ripple_animation.h"
#include "ui/image/image.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/text/text_utilities.h"
#include "ui/userpic_view.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_peer_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_dialogs.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <QtCore/QDateTime>
#include <QtCore/QPointer>
#include <QtCore/QSet>
#include <QtGui/QPainterPath>

#include <algorithm>
#include <set>

namespace AuthorGram::Feed {
namespace {

void ShowFeedChannelsBoxImpl(
		Window::SessionController *controller,
		Fn<void()> onSaved) {
	if (!controller) {
		return;
	}
	const auto session = &controller->session();
	auto initial = LoadFeedConfig(session->userId().bare);
	const auto selectedSet = std::make_shared<std::set<uint64>>(
		initial.selectedChannels.begin(),
		initial.selectedChannels.end());
	const auto includeArchived = std::make_shared<bool>(initial.includeArchived);

	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(st::boxWideWidth);
		box->setTitle(tr::lng_authorgram_feed_channels());
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_feed_channels_about(),
			st::boxLabel));
		Ui::AddSkip(box->verticalLayout(), 6);

		const auto searchField = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			tr::lng_dlg_filter()));
		Ui::AddSkip(box->verticalLayout(), 4);

		const auto archivedCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_feed_include_archived(tr::now),
			*includeArchived,
			st::defaultBoxCheckbox));
		Ui::AddSkip(box->verticalLayout(), 6);

		const auto listWrap = box->addRow(object_ptr<Ui::VerticalLayout>(box));
		const auto rebuildList = [=] {
			while (listWrap->count() > 0) {
				delete listWrap->widgetAt(0);
			}
			const auto query = searchField->getLastText().trimmed().toLower();
			const auto all = EnumerateAvailableChannels(session, *includeArchived);
			int shown = 0;
			for (const auto &entry : all) {
				if (!query.isEmpty()
					&& !entry.title.toLower().contains(query)
					&& !entry.username.toLower().contains(query)) {
					continue;
				}
				auto label = entry.title;
				if (entry.archived) {
					label += u" · "_q + tr::lng_archived_name(tr::now);
				}
				const auto cb = listWrap->add(object_ptr<Ui::Checkbox>(
					listWrap,
					label,
					selectedSet->contains(entry.bare),
					st::defaultBoxCheckbox));
				const auto bare = entry.bare;
				cb->checkedChanges(
				) | rpl::skip(1) | rpl::on_next([=](bool checked) {
					if (checked) {
						selectedSet->insert(bare);
					} else {
						selectedSet->erase(bare);
					}
				}, cb->lifetime());
				++shown;
			}
			if (shown == 0) {
				listWrap->add(object_ptr<Ui::FlatLabel>(
					listWrap,
					tr::lng_authorgram_feed_no_channels(),
					st::boxLabel));
			}
			listWrap->resizeToWidth(listWrap->width());
		};

		rebuildList();
		searchField->changes() | rpl::on_next([=] {
			rebuildList();
		}, searchField->lifetime());
		archivedCheck->checkedChanges(
		) | rpl::skip(1) | rpl::on_next([=](bool checked) {
			*includeArchived = checked;
			rebuildList();
		}, archivedCheck->lifetime());

		box->addButton(tr::lng_settings_save(), [=] {
			auto cfg = LoadFeedConfig(session->userId().bare);
			cfg.includeArchived = *includeArchived;
			cfg.selectedChannels.assign(selectedSet->begin(), selectedSet->end());
			SaveFeedConfig(session->userId().bare, cfg);
			controller->showToast(tr::lng_settings_save(tr::now));
			box->closeBox();
			if (onSaved) {
				onSaved();
			} else {
				ShowFeedBox(controller);
			}
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

[[nodiscard]] std::vector<uint64> ActiveChannelsForCategory(
		const FeedConfigData &cfg,
		int categoryId) {
	if (categoryId > 0) {
		for (const auto &cat : cfg.categories) {
			if (cat.id == categoryId) {
				return cat.channels;
			}
		}
	}
	return cfg.selectedChannels;
}

void AddFeedPostCard(
		not_null<Ui::VerticalLayout*> parent,
		Window::SessionController *controller,
		not_null<Main::Session*> session,
		const FeedPostItem &post,
		Fn<void()> onBeforeOpen) {
	const auto peer = session->data().peerLoaded(
		peerFromChannel(ChannelId(post.channelBare)));
	if (!peer) {
		return;
	}
	const auto card = parent->add(
		object_ptr<Ui::RpWidget>(parent),
		QMargins(0, 0, 0, 10));
	const auto userpicView = std::make_shared<Ui::PeerUserpicView>();
	const auto stamp = QDateTime::fromSecsSinceEpoch(post.date)
		.toString(u"dd MMM · HH:mm"_q);

	card->paintRequest() | rpl::on_next([=] {
		auto p = Painter(card);
		auto hq = PainterHighQualityEnabler(p);
		const auto rect = card->rect().marginsRemoved(QMargins(1, 1, 1, 1));
		p.setPen(QPen(st::shadowFg, st::lineWidth));
		p.setBrush(st::windowBgOver);
		p.drawRoundedRect(rect, 12, 12);

		const auto pad = 12;
		const auto avatarSize = 36;
		peer->paintUserpic(p, *userpicView, pad, pad, avatarSize);

		const auto textLeft = pad + avatarSize + 10;
		const auto rightPad = pad + (post.unread ? 16 : 0);
		const auto titleMaxW = std::max(60, card->width() - textLeft - rightPad);

		p.setFont(st::semiboldFont);
		p.setPen(st::windowFg);
		const auto badgeW = AuthorGram::Badges::PaintPeerBadge(
			p,
			peer,
			QRect(textLeft, pad, titleMaxW, st::semiboldFont->height),
			std::min(titleMaxW - 26, st::semiboldFont->width(post.channelTitle)),
			card->width(),
			st::windowActiveTextFg->c);
		const auto drawnTitle = st::semiboldFont->elided(
			post.channelTitle,
			std::max(40, titleMaxW - badgeW));
		p.drawText(
			textLeft,
			pad + st::semiboldFont->ascent,
			drawnTitle);

		p.setFont(st::normalFont);
		p.setPen(st::windowSubTextFg);
		p.drawText(
			textLeft,
			pad + st::semiboldFont->height + 2 + st::normalFont->ascent,
			stamp);

		if (post.unread) {
			p.setPen(Qt::NoPen);
			p.setBrush(st::dialogsUnreadBgActive);
			p.drawEllipse(card->width() - pad - 8, pad + 14, 8, 8);
		}
	}, card->lifetime());

	const auto bodyWrap = Ui::CreateChild<Ui::VerticalLayout>(card);
	if (const auto item = session->data().message(peer->id, post.msgId)) {
		if (const auto media = item->media()) {
			auto previewImage = QImage();
			if (const auto photo = media->photo()) {
				const auto view = photo->createMediaView();
				view->wanted(
					Data::PhotoSize::Large,
					Data::FileOrigin(item->fullId()));
				for (const auto sz : {
						Data::PhotoSize::Large,
						Data::PhotoSize::Small,
						Data::PhotoSize::Thumbnail }) {
					if (const auto img = view->image(sz)) {
						previewImage = img->original();
						break;
					}
				}
				if (previewImage.isNull()) {
					if (const auto img = view->thumbnailInline()) {
						previewImage = img->original();
					}
				}
			} else if (const auto doc = media->document()) {
				const auto view = doc->createMediaView();
				view->thumbnailWanted(Data::FileOrigin(item->fullId()));
				if (const auto img = view->thumbnail()) {
					previewImage = img->original();
				}
			}
			if (!previewImage.isNull()) {
				const auto thumb = bodyWrap->add(
					object_ptr<Ui::RpWidget>(bodyWrap),
					QMargins(0, 0, 0, 6));
				const auto ratio = double(previewImage.height())
					/ std::max(1, previewImage.width());
				thumb->widthValue() | rpl::on_next([=](int w) {
					if (w <= 0) {
						return;
					}
					const auto targetH = std::clamp(
						int(std::lround(w * ratio)),
						80,
						240);
					thumb->resize(w, targetH);
				}, thumb->lifetime());
				thumb->paintRequest() | rpl::on_next([=] {
					auto p = Painter(thumb);
					auto hq = PainterHighQualityEnabler(p);
					const auto r = thumb->rect();
					QPainterPath path;
					path.addRoundedRect(r, 8, 8);
					p.setClipPath(path);
					const auto scaled = previewImage.scaled(
						r.size() * style::DevicePixelRatio(),
						Qt::KeepAspectRatioByExpanding,
						Qt::SmoothTransformation);
					const auto sx = std::max(0, (scaled.width() - r.width() * style::DevicePixelRatio()) / 2);
					const auto sy = std::max(0, (scaled.height() - r.height() * style::DevicePixelRatio()) / 2);
					p.drawImage(
						r,
						scaled,
						QRect(sx, sy, r.width() * style::DevicePixelRatio(), r.height() * style::DevicePixelRatio()));
				}, thumb->lifetime());
				thumb->show();
			}
		}
	}
	if (!post.mediaLabel.isEmpty()) {
		auto mediaLine = post.mediaLabel;
		if (post.albumCount > 1) {
			mediaLine += u" (%1)"_q.arg(post.albumCount);
		}
		if (post.views > 0) {
			mediaLine += u" · %1 views"_q.arg(post.views);
		}
		bodyWrap->add(
			object_ptr<Ui::FlatLabel>(
				bodyWrap,
				rpl::single(Ui::Text::Bold(mediaLine)),
				st::defaultFlatLabel),
			QMargins(0, 0, 0, 4));
	}
	if (!post.text.isEmpty()) {
		const auto body = bodyWrap->add(object_ptr<Ui::FlatLabel>(
			bodyWrap,
			rpl::single(post.text),
			st::boxLabel));
		body->setSelectable(true);
		body->show();
	}

	const auto actionsRow = bodyWrap->add(
		object_ptr<Ui::RpWidget>(bodyWrap),
		QMargins(0, 6, 0, 0));
	const auto openBtn = Ui::CreateChild<Ui::RoundButton>(
		actionsRow,
		tr::lng_authorgram_feed_open_post(),
		st::defaultBoxButton);
	openBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	openBtn->show();
	openBtn->setClickedCallback([=] {
		MarkPostRead(session, post.channelBare, post.msgId);
		if (onBeforeOpen) {
			onBeforeOpen();
		}
		controller->showPeerHistory(
			peer,
			Window::SectionShow::Way::Forward,
			post.msgId);
	});
	const auto fwdBtn = Ui::CreateChild<Ui::RoundButton>(
		actionsRow,
		tr::lng_selected_forward(),
		st::defaultBoxButton);
	fwdBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	fwdBtn->show();
	fwdBtn->setClickedCallback([=] {
		Window::ShowForwardMessagesBox(
			controller,
			MessageIdsList{ FullMsgId{ peer->id, post.msgId } });
	});
	actionsRow->widthValue() | rpl::on_next([=](int w) {
		const auto h = std::max(openBtn->height(), fwdBtn->height());
		openBtn->moveToLeft(0, 0, w);
		fwdBtn->moveToLeft(openBtn->width() + 8, 0, w);
		actionsRow->resize(w, h);
	}, actionsRow->lifetime());
	actionsRow->show();
	bodyWrap->show();

	card->widthValue() | rpl::on_next([=](int w) {
		if (w <= 0) {
			return;
		}
		const auto pad = 12;
		const auto headerH = 38;
		bodyWrap->moveToLeft(pad, pad + headerH + 8, w);
		bodyWrap->resizeToWidth(std::max(100, w - pad * 2));
		card->resize(w, pad + headerH + 8 + bodyWrap->height() + pad);
	}, card->lifetime());
}

} // namespace

void ShowFeedChannelsBox(Window::SessionController *controller) {
	ShowFeedChannelsBoxImpl(controller, nullptr);
}

void ShowFeedBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	const auto session = &controller->session();
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(560);
		box->setTitle(tr::lng_authorgram_feed_title());

		const auto backfill = new FeedBackfillController(session, box.get());
		const auto activeCat = std::make_shared<int>(
			LoadFeedConfig(session->userId().bare).selectedCategory);
		const auto lastPosts = std::make_shared<std::vector<FeedPostItem>>();

		const auto headerStatus = box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			rpl::single(QString()),
			st::boxDividerLabel));

		const auto toolbarRow = box->addRow(
			object_ptr<Ui::RpWidget>(box),
			QMargins(0, 4, 0, 6));
		const auto refreshBtn = Ui::CreateChild<Ui::RoundButton>(
			toolbarRow,
			tr::lng_authorgram_feed_refresh(),
			st::defaultBoxButton);
		refreshBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
		const auto markReadBtn = Ui::CreateChild<Ui::RoundButton>(
			toolbarRow,
			tr::lng_authorgram_feed_mark_read(),
			st::defaultBoxButton);
		markReadBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
		toolbarRow->widthValue() | rpl::on_next([=](int w) {
			const auto h = std::max(refreshBtn->height(), markReadBtn->height());
			refreshBtn->moveToLeft(0, 0, w);
			markReadBtn->moveToLeft(refreshBtn->width() + 8, 0, w);
			toolbarRow->resize(w, h);
		}, toolbarRow->lifetime());

		const auto catBar = box->addRow(
			object_ptr<Ui::RpWidget>(box),
			QMargins(0, 0, 0, 6));
		const auto postsWrap = box->addRow(object_ptr<Ui::VerticalLayout>(box));

		const auto weakBox = QPointer<Ui::GenericBox>(box.get());
		const auto rebuild = std::make_shared<Fn<void()>>();
		const auto rebuildCats = std::make_shared<Fn<void()>>();

		const auto catPills = std::make_shared<std::vector<Ui::RoundButton*>>();
		const auto layoutCats = [=](int availW) {
			if (catPills->empty()) {
				catBar->resize(std::max(0, availW), 0);
				return;
			}
			const auto maxW = std::max(240, availW);
			auto x = 0;
			auto y = 0;
			auto rowH = 0;
			for (const auto pill : *catPills) {
				if (x > 0 && x + pill->width() > maxW) {
					x = 0;
					y += rowH + 6;
					rowH = 0;
				}
				pill->moveToLeft(x, y, maxW);
				x += pill->width() + 6;
				rowH = std::max(rowH, pill->height());
			}
			catBar->resize(maxW, y + rowH);
		};
		catBar->widthValue() | rpl::on_next([=](int w) {
			layoutCats(w);
		}, catBar->lifetime());

		*rebuildCats = [=] {
			catPills->clear();
			for (const auto child : catBar->children()) {
				if (const auto w = qobject_cast<QWidget*>(child)) {
					w->deleteLater();
				}
			}
			const auto cfg = LoadFeedConfig(session->userId().bare);
			if (cfg.categories.empty()) {
				catBar->resize(catBar->width(), 0);
				catBar->hide();
				return;
			}
			catBar->show();
			auto addPill = [&](int cid, const QString &text) {
				const auto pill = Ui::CreateChild<Ui::RoundButton>(
					catBar,
					rpl::single(text),
					(*activeCat == cid) ? st::defaultActiveButton : st::defaultBoxButton);
				pill->setTextTransform(Ui::RoundButtonTextTransform::NoTransform);
				pill->setClickedCallback([=] {
					*activeCat = cid;
					auto nextCfg = LoadFeedConfig(session->userId().bare);
					nextCfg.selectedCategory = cid;
					SaveFeedConfig(session->userId().bare, nextCfg);
					(*rebuildCats)();
					(*rebuild)();
					backfill->syncChannels(
						ActiveChannelsForCategory(nextCfg, cid),
						false);
				});
				pill->show();
				catPills->push_back(pill);
			};
			addPill(0, tr::lng_filters_all(tr::now));
			for (const auto &cat : cfg.categories) {
				if (cat.hidden) {
					continue;
				}
				const auto label = cat.emoji.isEmpty()
					? cat.title
					: u"%1 %2"_q.arg(cat.emoji, cat.title);
				addPill(cat.id, label);
			}
			layoutCats(catBar->width());
		};

		*rebuild = [=] {
			while (postsWrap->count() > 0) {
				delete postsWrap->widgetAt(0);
			}
			const auto cfg = LoadFeedConfig(session->userId().bare);
			*lastPosts = CollectFeedPosts(session, cfg, *activeCat, 100);
			int unreadCount = 0;
			for (const auto &p : *lastPosts) {
				if (p.unread) {
					++unreadCount;
				}
			}
			const auto statusPrefix = backfill->syncing()
				? tr::lng_authorgram_feed_loading(tr::now) + u" · "_q
				: QString();
			headerStatus->setText(
				statusPrefix + tr::lng_authorgram_feed_status(
					tr::now,
					lt_channels,
					QString::number(cfg.selectedChannels.size()),
					lt_amount,
					QString::number(unreadCount)));

			if (cfg.selectedChannels.empty()) {
				postsWrap->add(
					object_ptr<Ui::FlatLabel>(
						postsWrap,
						tr::lng_authorgram_feed_channels_about(),
						st::boxLabel),
					QMargins(0, 6, 0, 10));
				const auto pickBtn = postsWrap->add(object_ptr<Ui::RoundButton>(
					postsWrap,
					tr::lng_authorgram_feed_select_channels(),
					st::defaultActiveButton));
				pickBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
				pickBtn->setClickedCallback([=] {
					if (weakBox) {
						weakBox->closeBox();
					}
					ShowFeedChannelsBoxImpl(controller, [=] {
						ShowFeedBox(controller);
					});
				});
			} else if (lastPosts->empty()) {
				postsWrap->add(
					object_ptr<Ui::FlatLabel>(
						postsWrap,
						backfill->syncing()
							? tr::lng_authorgram_feed_loading()
							: tr::lng_authorgram_feed_empty(),
						st::boxLabel),
					QMargins(0, 8, 0, 8));
			} else {
				for (const auto &post : *lastPosts) {
					AddFeedPostCard(
						postsWrap,
						controller,
						session,
						post,
						[=] {
							if (weakBox) {
								weakBox->closeBox();
							}
						});
				}
				const auto moreBtn = postsWrap->add(
					object_ptr<Ui::RoundButton>(
						postsWrap,
						tr::lng_authorgram_feed_load_more(),
						st::defaultBoxButton),
					QMargins(0, 4, 0, 4));
				moreBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
				moreBtn->setClickedCallback([=] {
					const auto c = LoadFeedConfig(session->userId().bare);
					backfill->syncChannels(
						ActiveChannelsForCategory(c, *activeCat),
						true);
				});
			}
			postsWrap->resizeToWidth(postsWrap->width());
		};

		refreshBtn->setClickedCallback([=] {
			const auto cfg = LoadFeedConfig(session->userId().bare);
			backfill->syncChannels(
				ActiveChannelsForCategory(cfg, *activeCat),
				false);
			(*rebuild)();
		});
		markReadBtn->setClickedCallback([=] {
			MarkAllFeedRead(session, *lastPosts);
			(*rebuild)();
		});

		backfill->postsUpdated() | rpl::on_next([=] {
			(*rebuild)();
		}, box->lifetime());
		backfill->syncingValue() | rpl::skip(1) | rpl::on_next([=](bool) {
			(*rebuild)();
		}, box->lifetime());

		(*rebuildCats)();
		(*rebuild)();
		const auto initCfg = LoadFeedConfig(session->userId().bare);
		const auto initChannels = ActiveChannelsForCategory(initCfg, *activeCat);
		if (!initChannels.empty()) {
			backfill->syncChannels(initChannels, false);
		}

		box->addLeftButton(tr::lng_authorgram_feed_channels(), [=] {
			box->closeBox();
			ShowFeedChannelsBoxImpl(controller, [=] {
				ShowFeedBox(controller);
			});
		});
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Feed
