#include "authorgram/ag_feed_ui.h"

#include "apiwrap.h"
#include "authorgram/ag_badges_ui.h"
#include "authorgram/ag_feed_channels_box.h"
#include "authorgram/ag_feed_model.h"
#include "data/data_channel.h"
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
#include "ui/widgets/scroll_area.h"
#include "ui/wrap/vertical_layout.h"
#include "window/section_memento.h"
#include "window/section_widget.h"
#include "window/window_peer_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_dialogs.h"
#include "styles/style_info.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"
#include "styles/style_window.h"

#include <QtCore/QDateTime>
#include <QtCore/QPointer>
#include <QtCore/QSet>
#include <QtGui/QPainterPath>

#include <algorithm>
#include <set>

namespace AuthorGram::Feed {
namespace {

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
			mediaLine += u" · "_q + tr::lng_authorgram_feed_views(
				tr::now,
				lt_amount,
				QString::number(post.views));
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

	const auto updateCardGeometry = [=](int w) {
		if (w <= 0) {
			return;
		}
		const auto pad = 12;
		const auto headerH = std::max(
			38,
			st::semiboldFont->height + 2 + st::normalFont->height + 6);
		bodyWrap->moveToLeft(pad, pad + headerH + 8, w);
		bodyWrap->resizeToWidth(std::max(100, w - pad * 2));
		card->resize(w, pad + headerH + 8 + bodyWrap->height() + pad);
	};
	card->widthValue() | rpl::on_next([=](int w) {
		updateCardGeometry(w);
	}, card->lifetime());
	bodyWrap->heightValue() | rpl::on_next([=](int) {
		updateCardGeometry(card->width());
	}, card->lifetime());
}

class FeedSectionWidget;

class FeedMemento final : public Window::SectionMemento {
public:
	object_ptr<Window::SectionWidget> createWidget(
		QWidget *parent,
		not_null<Window::SessionController*> controller,
		Window::Column column,
		const QRect &geometry) override;
};

class FeedSectionWidget final : public Window::SectionWidget {
public:
	FeedSectionWidget(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	bool hasTopBarShadow() const override {
		return true;
	}
	QRect floatPlayerAvailableRect() override {
		return _scroll ? _scroll->geometry() : rect();
	}
	bool floatPlayerHandleWheelEvent(QEvent *e) override {
		return false;
	}
	bool showInternal(
		not_null<Window::SectionMemento*> memento,
		const Window::SectionShow &params) override;
	bool sameTypeAs(not_null<Window::SectionMemento*> memento) override {
		return dynamic_cast<FeedMemento*>(memento.get()) != nullptr;
	}
	std::shared_ptr<Window::SectionMemento> createMemento() override {
		return std::make_shared<FeedMemento>();
	}

protected:
	void resizeEvent(QResizeEvent *e) override;
	void paintEvent(QPaintEvent *e) override;

private:
	void setupUi();
	void layoutTopBar(int w);
	void layoutContent(int w);
	void layoutCategories(int availW);
	void rebuildCategories();
	void rebuildPosts();
	void syncActive(bool loadMore);

	not_null<Main::Session*> _session;
	FeedBackfillController *_backfill = nullptr;
	Ui::RpWidget *_topBar = nullptr;
	Ui::IconButton *_backBtn = nullptr;
	Ui::FlatLabel *_titleLabel = nullptr;
	Ui::FlatLabel *_statusLabel = nullptr;
	Ui::RoundButton *_refreshBtn = nullptr;
	Ui::RoundButton *_markReadBtn = nullptr;
	Ui::RoundButton *_channelsBtn = nullptr;
	Ui::ScrollArea *_scroll = nullptr;
	Ui::RpWidget *_container = nullptr;
	Ui::RpWidget *_catBar = nullptr;
	Ui::VerticalLayout *_postsWrap = nullptr;
	std::vector<Ui::RoundButton*> _catPills;
	std::vector<FeedPostItem> _lastPosts;
	int _activeCat = 0;
	bool _unreadOnly = false;

};

object_ptr<Window::SectionWidget> FeedMemento::createWidget(
		QWidget *parent,
		not_null<Window::SessionController*> controller,
		Window::Column column,
		const QRect &geometry) {
	if (column == Window::Column::Third) {
		return nullptr;
	}
	auto result = object_ptr<FeedSectionWidget>(parent, controller);
	result->setGeometry(geometry);
	return result;
}

FeedSectionWidget::FeedSectionWidget(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Window::SectionWidget(parent, controller)
, _session(&controller->session())
, _backfill(new FeedBackfillController(_session, this))
, _activeCat(LoadFeedConfig(_session->userId().bare).selectedCategory) {
	setupUi();
	_backfill->postsUpdated() | rpl::on_next([=] {
		rebuildPosts();
	}, lifetime());
	_backfill->syncingValue() | rpl::skip(1) | rpl::on_next([=](bool) {
		rebuildPosts();
	}, lifetime());
	rebuildCategories();
	rebuildPosts();
	syncActive(false);
}

bool FeedSectionWidget::showInternal(
		not_null<Window::SectionMemento*> memento,
		const Window::SectionShow &params) {
	if (dynamic_cast<FeedMemento*>(memento.get())) {
		rebuildCategories();
		rebuildPosts();
		syncActive(false);
		return true;
	}
	return false;
}

void FeedSectionWidget::setupUi() {
	_topBar = Ui::CreateChild<Ui::RpWidget>(this);
	_topBar->paintRequest() | rpl::on_next([=] {
		auto p = Painter(_topBar);
		p.fillRect(_topBar->rect(), st::windowBg);
		p.fillRect(
			0,
			_topBar->height() - st::lineWidth,
			_topBar->width(),
			st::lineWidth,
			st::shadowFg);
	}, _topBar->lifetime());

	_backBtn = Ui::CreateChild<Ui::IconButton>(_topBar, st::infoTopBarBack);
	_backBtn->setClickedCallback([=] {
		controller()->showBackFromStack();
	});

	_titleLabel = Ui::CreateChild<Ui::FlatLabel>(
		_topBar,
		tr::lng_authorgram_feed_title(),
		st::boxTitle);
	_statusLabel = Ui::CreateChild<Ui::FlatLabel>(
		_topBar,
		rpl::single(QString()),
		st::boxDividerLabel);

	_refreshBtn = Ui::CreateChild<Ui::RoundButton>(
		_topBar,
		tr::lng_authorgram_feed_refresh(),
		st::defaultBoxButton);
	_refreshBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	_refreshBtn->setClickedCallback([=] {
		syncActive(false);
		rebuildPosts();
	});

	_markReadBtn = Ui::CreateChild<Ui::RoundButton>(
		_topBar,
		tr::lng_authorgram_feed_mark_read(),
		st::defaultBoxButton);
	_markReadBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	_markReadBtn->setClickedCallback([=] {
		MarkAllFeedRead(_session, _lastPosts);
		rebuildPosts();
	});

	_channelsBtn = Ui::CreateChild<Ui::RoundButton>(
		_topBar,
		tr::lng_authorgram_feed_channels(),
		st::defaultBoxButton);
	_channelsBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	_channelsBtn->setClickedCallback([=] {
		const auto weak = QPointer<FeedSectionWidget>(this);
		ShowFeedChannelsBoxImpl(controller(), [=] {
			if (weak) {
				weak->_activeCat = LoadFeedConfig(
					weak->_session->userId().bare).selectedCategory;
				weak->rebuildCategories();
				weak->rebuildPosts();
				weak->syncActive(false);
			}
		});
	});

	_scroll = Ui::CreateChild<Ui::ScrollArea>(this, st::defaultSolidScroll);
	_container = _scroll->setOwnedWidget(object_ptr<Ui::RpWidget>(_scroll));
	_catBar = Ui::CreateChild<Ui::RpWidget>(_container);
	_postsWrap = Ui::CreateChild<Ui::VerticalLayout>(_container);
}

void FeedSectionWidget::syncActive(bool loadMore) {
	const auto cfg = LoadFeedConfig(_session->userId().bare);
	const auto channels = ActiveChannelsForCategory(cfg, _activeCat);
	if (!channels.empty()) {
		_backfill->syncChannels(channels, loadMore);
	}
}

void FeedSectionWidget::layoutTopBar(int w) {
	const auto headerH = std::max(st::topBarHeight, 56);
	const auto pad = 10;
	const auto gap = 6;
	const auto buttonsW = _channelsBtn->width()
		+ _markReadBtn->width()
		+ _refreshBtn->width()
		+ gap * 2;
	const auto titleMinW = 160;
	const auto textLeft = _backBtn->width() + 4;
	const auto singleRow = (w - textLeft - pad - buttonsW - 12 >= titleMinW);
	if (singleRow) {
		_topBar->setGeometry(0, 0, w, headerH);
		_backBtn->moveToLeft(0, (headerH - _backBtn->height()) / 2, w);
		auto rightX = w - pad;
		for (const auto btn : { _channelsBtn, _markReadBtn, _refreshBtn }) {
			rightX -= btn->width();
			btn->moveToLeft(rightX, (headerH - btn->height()) / 2, w);
			rightX -= gap;
		}
		const auto textMaxW = std::max(80, rightX - textLeft - 8);
		_titleLabel->resizeToWidth(textMaxW);
		_statusLabel->resizeToWidth(textMaxW);
		const auto totalTextH = _titleLabel->height() + 2 + _statusLabel->height();
		const auto textTop = std::max(4, (headerH - totalTextH) / 2);
		_titleLabel->moveToLeft(textLeft, textTop, w);
		_statusLabel->moveToLeft(textLeft, textTop + _titleLabel->height() + 2, w);
	} else {
		const auto rowH = std::max({
			_channelsBtn->height(),
			_markReadBtn->height(),
			_refreshBtn->height(),
			32,
		});
		const auto barH = headerH + rowH + 10;
		_topBar->setGeometry(0, 0, w, barH);
		_backBtn->moveToLeft(0, (headerH - _backBtn->height()) / 2, w);
		const auto textMaxW = std::max(80, w - textLeft - pad);
		_titleLabel->resizeToWidth(textMaxW);
		_statusLabel->resizeToWidth(textMaxW);
		const auto totalTextH = _titleLabel->height() + 2 + _statusLabel->height();
		const auto textTop = std::max(4, (headerH - totalTextH) / 2);
		_titleLabel->moveToLeft(textLeft, textTop, w);
		_statusLabel->moveToLeft(textLeft, textTop + _titleLabel->height() + 2, w);
		auto x = pad;
		const auto btnY = headerH + 2;
		for (const auto btn : { _refreshBtn, _markReadBtn, _channelsBtn }) {
			btn->moveToLeft(x, btnY, w);
			x += btn->width() + gap;
		}
	}
}

void FeedSectionWidget::layoutCategories(int availW) {
	if (_catPills.empty()) {
		_catBar->resize(std::max(0, availW), 0);
		return;
	}
	const auto maxW = std::max(240, availW);
	auto x = 0;
	auto y = 0;
	auto rowH = 0;
	for (const auto pill : _catPills) {
		if (x > 0 && x + pill->width() > maxW) {
			x = 0;
			y += rowH + 6;
			rowH = 0;
		}
		pill->moveToLeft(x, y, maxW);
		x += pill->width() + 6;
		rowH = std::max(rowH, pill->height());
	}
	_catBar->resize(maxW, y + rowH);
}

void FeedSectionWidget::layoutContent(int w) {
	if (w <= 0) {
		return;
	}
	const auto sidePad = 16;
	const auto colW = std::clamp(w - sidePad * 2, 240, 720);
	const auto colLeft = std::max(sidePad, (w - colW) / 2);

	layoutCategories(colW);
	auto y = 14;
	if (!_catBar->isHidden() && _catBar->height() > 0) {
		_catBar->moveToLeft(colLeft, y, w);
		y += _catBar->height() + 12;
	}
	_postsWrap->moveToLeft(colLeft, y, w);
	_postsWrap->resizeToWidth(colW);
	y += _postsWrap->height() + 24;
	_container->resize(w, std::max(y, _scroll->height()));
}

void FeedSectionWidget::resizeEvent(QResizeEvent *e) {
	const auto w = width();
	const auto h = height();
	layoutTopBar(w);
	const auto barH = _topBar->height();
	_scroll->setGeometry(0, barH, w, std::max(0, h - barH));
	layoutContent(_scroll->width());
}

void FeedSectionWidget::paintEvent(QPaintEvent *e) {
	auto p = Painter(this);
	p.fillRect(e->rect(), st::windowBg);
}

void FeedSectionWidget::rebuildCategories() {
	_catPills.clear();
	for (const auto child : _catBar->children()) {
		if (const auto w = qobject_cast<QWidget*>(child)) {
			w->deleteLater();
		}
	}
	const auto cfg = LoadFeedConfig(_session->userId().bare);
	_catBar->show();
	auto addPill = [&](const QString &text, bool active, Fn<void()> onClick) {
		const auto pill = Ui::CreateChild<Ui::RoundButton>(
			_catBar,
			rpl::single(text),
			active ? st::defaultActiveButton : st::defaultBoxButton);
		pill->setTextTransform(Ui::RoundButtonTextTransform::NoTransform);
		pill->setClickedCallback(std::move(onClick));
		pill->show();
		_catPills.push_back(pill);
	};
	const auto addCatPill = [&](int cid, const QString &text) {
		addPill(text, _activeCat == cid, [=] {
			_activeCat = cid;
			auto nextCfg = LoadFeedConfig(_session->userId().bare);
			nextCfg.selectedCategory = cid;
			SaveFeedConfig(_session->userId().bare, nextCfg);
			rebuildCategories();
			rebuildPosts();
			syncActive(false);
		});
	};
	addPill(tr::lng_authorgram_feed_unread_only(tr::now), _unreadOnly, [=] {
		_unreadOnly = !_unreadOnly;
		rebuildCategories();
		rebuildPosts();
	});
	addCatPill(0, tr::lng_filters_all(tr::now));
	for (const auto &cat : cfg.categories) {
		if (cat.hidden) {
			continue;
		}
		const auto label = cat.emoji.isEmpty()
			? cat.title
			: u"%1 %2"_q.arg(cat.emoji, cat.title);
		addCatPill(cat.id, label);
	}
	layoutContent(_scroll->width());
}

void FeedSectionWidget::rebuildPosts() {
	while (_postsWrap->count() > 0) {
		delete _postsWrap->widgetAt(0);
	}
	const auto cfg = LoadFeedConfig(_session->userId().bare);
	_lastPosts = CollectFeedPosts(_session, cfg, _activeCat, 100);
	int unreadCount = 0;
	for (const auto &p : _lastPosts) {
		if (p.unread) {
			++unreadCount;
		}
	}
	if (_unreadOnly) {
		_lastPosts.erase(
			std::remove_if(
				_lastPosts.begin(),
				_lastPosts.end(),
				[](const FeedPostItem &p) { return !p.unread; }),
			_lastPosts.end());
	}
	const auto statusPrefix = _backfill->syncing()
		? tr::lng_authorgram_feed_loading(tr::now) + u" · "_q
		: QString();
	_statusLabel->setText(
		statusPrefix + tr::lng_authorgram_feed_status(
			tr::now,
			lt_channels,
			QString::number(cfg.selectedChannels.size()),
			lt_amount,
			QString::number(unreadCount)));

	if (cfg.selectedChannels.empty()) {
		_postsWrap->add(
			object_ptr<Ui::FlatLabel>(
				_postsWrap,
				tr::lng_authorgram_feed_channels_about(),
				st::boxLabel),
			QMargins(0, 12, 0, 12));
		const auto pickBtn = _postsWrap->add(
			object_ptr<Ui::RoundButton>(
				_postsWrap,
				tr::lng_authorgram_feed_select_channels(),
				st::defaultActiveButton),
			QMargins(0, 4, 0, 12));
		pickBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
		pickBtn->setClickedCallback([=] {
			_channelsBtn->clicked({}, Qt::LeftButton);
		});
	} else if (_lastPosts.empty()) {
		_postsWrap->add(
			object_ptr<Ui::FlatLabel>(
				_postsWrap,
				_backfill->syncing()
					? tr::lng_authorgram_feed_loading()
					: tr::lng_authorgram_feed_empty(),
				st::boxLabel),
			QMargins(0, 16, 0, 16));
	} else {
		for (const auto &post : _lastPosts) {
			AddFeedPostCard(
				_postsWrap,
				controller(),
				_session,
				post,
				nullptr);
		}
		const auto moreBtn = _postsWrap->add(
			object_ptr<Ui::RoundButton>(
				_postsWrap,
				tr::lng_authorgram_feed_load_more(),
				st::defaultBoxButton),
			QMargins(0, 8, 0, 8));
		moreBtn->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
		moreBtn->setClickedCallback([=] {
			syncActive(true);
		});
	}
	layoutContent(_scroll->width());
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
		std::make_shared<FeedMemento>(),
		Window::SectionShow::Way::Forward);
}

} // namespace AuthorGram::Feed
