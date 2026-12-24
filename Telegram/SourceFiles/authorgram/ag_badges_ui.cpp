#include "authorgram/ag_badges_ui.h"

#include "authorgram/ag_support_ui.h"
#include "data/data_peer.h"
#include "data/data_peer_id.h"
#include "lang/lang_keys.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/rp_widget.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_layers.h"
#include "styles/style_widgets.h"

#include <QtCore/QHash>
#include <QtGui/QImage>
#include <QtGui/QPainter>

#include <algorithm>
#include <cmath>

namespace AuthorGram::Badges {
namespace {

constexpr auto kBadgeLogicalSize = 22;

[[nodiscard]] QImage TrimTransparentPadding(const QImage &src) {
	if (src.isNull()) {
		return src;
	}
	const auto rgba = src.convertToFormat(QImage::Format_ARGB32_Premultiplied);
	auto minX = rgba.width();
	auto minY = rgba.height();
	auto maxX = -1;
	auto maxY = -1;
	for (auto y = 0; y < rgba.height(); ++y) {
		const auto *row = reinterpret_cast<const QRgb*>(rgba.constScanLine(y));
		for (auto x = 0; x < rgba.width(); ++x) {
			if (qAlpha(row[x]) > 8) {
				minX = std::min(minX, x);
				minY = std::min(minY, y);
				maxX = std::max(maxX, x);
				maxY = std::max(maxY, y);
			}
		}
	}
	if (maxX < minX || maxY < minY) {
		return rgba;
	}
	return rgba.copy(minX, minY, maxX - minX + 1, maxY - minY + 1);
}

[[nodiscard]] const QImage &SourceImage(Ext::BadgeType type) {
	static const QImage empty;
	static const QImage author = TrimTransparentPadding(
		QImage(u":/gui/art/ag_badge_author.png"_q));
	static const QImage love = TrimTransparentPadding(
		QImage(u":/gui/art/ag_badge_love.png"_q));
	static const QImage support = TrimTransparentPadding(
		QImage(u":/gui/art/ag_badge_support.png"_q));
	static const QImage supportPro = TrimTransparentPadding(
		QImage(u":/gui/art/ag_badge_support_pro.png"_q));
	switch (type) {
	case Ext::BadgeType::Author: return author;
	case Ext::BadgeType::Love: return love;
	case Ext::BadgeType::Support: return support;
	case Ext::BadgeType::SupportPro: return supportPro;
	case Ext::BadgeType::None: return empty;
	}
	return empty;
}

} // namespace

int64_t BotApiPeerId(not_null<const PeerData*> peer) {
	const auto id = peer->id;
	if (peerIsUser(id)) {
		return int64_t(peerToUser(id).bare);
	}
	if (peerIsChat(id)) {
		return -int64_t(peerToChat(id).bare);
	}
	if (peerIsChannel(id)) {
		return -1000000000000LL - int64_t(peerToChannel(id).bare);
	}
	return 0;
}

Ext::BadgeType ResolvePeerBadge(not_null<const PeerData*> peer) {
	const auto botApiId = BotApiPeerId(peer);
	if (botApiId == 0) {
		return Ext::BadgeType::None;
	}
	return Ext::GetDisplayBadge(botApiId);
}

Ext::BadgeType ResolveUserBadge(int64_t userId) {
	return (userId > 0) ? Ext::GetDisplayBadge(userId) : Ext::BadgeType::None;
}

QString BadgeTierName(Ext::BadgeType type) {
	switch (type) {
	case Ext::BadgeType::Author: return tr::lng_authorgram_badge_author(tr::now);
	case Ext::BadgeType::Love: return tr::lng_authorgram_badge_love(tr::now);
	case Ext::BadgeType::SupportPro: return tr::lng_authorgram_badge_support_pro(tr::now);
	case Ext::BadgeType::Support: return tr::lng_authorgram_badge_support(tr::now);
	case Ext::BadgeType::None: return tr::lng_authorgram_badge_standard(tr::now);
	}
	return QString();
}

int BadgeLogicalSize() {
	return kBadgeLogicalSize;
}

QPixmap BadgePixmap(
		Ext::BadgeType type,
		int logicalSize,
		qreal devicePixelRatio,
		QColor authorTint) {
	if (type == Ext::BadgeType::None || logicalSize <= 0) {
		return QPixmap();
	}
	const auto dprScale = std::max<qreal>(1.0, devicePixelRatio);
	const auto dprMilli = quint64(std::clamp<int>(
		int(std::lround(dprScale * 100.0)),
		100,
		800));
	const auto tintRgba = (type == Ext::BadgeType::Author)
		? authorTint.rgba()
		: QRgb(0);
	const auto cacheKey = (quint64(int(type)) << 58)
		| (quint64(logicalSize) << 44)
		| (dprMilli << 32)
		| quint64(tintRgba);
	static auto kCache = QHash<quint64, QPixmap>();
	if (const auto it = kCache.constFind(cacheKey); it != kCache.cend()) {
		return *it;
	}
	if (kCache.size() > 96) {
		kCache.clear();
	}
	const auto &src = SourceImage(type);
	if (src.isNull()) {
		return QPixmap();
	}
	const auto targetPx = std::max(1, int(std::ceil(logicalSize * dprScale)));
	auto scaled = src.scaled(
		targetPx,
		targetPx,
		Qt::KeepAspectRatio,
		Qt::SmoothTransformation);
	if (type == Ext::BadgeType::Author) {
		auto tinted = QImage(scaled.size(), QImage::Format_ARGB32_Premultiplied);
		tinted.fill(Qt::transparent);
		QPainter qp(&tinted);
		qp.drawImage(0, 0, scaled);
		qp.setCompositionMode(QPainter::CompositionMode_SourceIn);
		qp.fillRect(tinted.rect(), authorTint);
		qp.end();
		scaled = std::move(tinted);
	}
	auto pm = QPixmap::fromImage(scaled);
	pm.setDevicePixelRatio(qreal(targetPx) / qreal(logicalSize));
	kCache.insert(cacheKey, pm);
	return pm;
}

void PaintBadgeAt(
		Painter &p,
		Ext::BadgeType type,
		int x,
		int y,
		int logicalSize,
		QColor authorTint) {
	if (type == Ext::BadgeType::None || logicalSize <= 0) {
		return;
	}
	const auto dprScale = p.device()
		? std::max<qreal>(1.0, p.device()->devicePixelRatioF())
		: qreal(1.0);
	const auto pm = BadgePixmap(type, logicalSize, dprScale, authorTint);
	if (pm.isNull()) {
		return;
	}
	p.drawPixmap(QRect(x, y, logicalSize, logicalSize), pm);
}

int PaintPeerBadge(
		Painter &p,
		not_null<const PeerData*> peer,
		QRect rectForName,
		int nameWidth,
		int outerWidth,
		QColor authorTint) {
	Q_UNUSED(outerWidth);
	const auto type = ResolvePeerBadge(peer);
	if (type == Ext::BadgeType::None) {
		return 0;
	}
	const auto size = std::min(
		kBadgeLogicalSize,
		std::max(21, rectForName.height()));
	if (size <= 0 || rectForName.width() < size) {
		return 0;
	}
	const auto x = rectForName.x() + std::min(nameWidth + 5, rectForName.width() - size);
	const auto y = rectForName.y() + (rectForName.height() - size) / 2;
	PaintBadgeAt(p, type, x, y, size, authorTint);
	return size + 5;
}

void ShowBadgeInfoBox(
		Window::SessionController *controller,
		Ext::BadgeType type,
		const QString &peerName) {
	if (!controller || type == Ext::BadgeType::None) {
		return;
	}
	const auto title = BadgeTierName(type);
	const auto body = [&] {
		switch (type) {
		case Ext::BadgeType::Author:
			return tr::lng_authorgram_badge_author_desc(tr::now, lt_name, peerName);
		case Ext::BadgeType::Love:
			return tr::lng_authorgram_badge_love_desc(tr::now, lt_name, peerName);
		case Ext::BadgeType::SupportPro:
			return tr::lng_authorgram_badge_support_pro_desc(tr::now, lt_name, peerName);
		case Ext::BadgeType::Support:
			return tr::lng_authorgram_badge_support_desc(tr::now, lt_name, peerName);
		case Ext::BadgeType::None:
			return QString();
		}
		return QString();
	}();
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(st::boxWidth);
		box->setTitle(u"AuthorGram · "_q + title);

		const auto header = box->addRow(
			object_ptr<Ui::RpWidget>(box),
			st::boxRowPadding);
		header->resize(header->width(), 48);
		header->paintRequest(
		) | rpl::on_next([=] {
			Painter p(header);
			PaintBadgeAt(
				p,
				type,
				0,
				4,
				40,
				st::windowActiveTextFg->c);
			p.setPen(st::windowBoldFg);
			p.setFont(st::semiboldFont);
			p.drawText(
				QRect(52, 4, std::max(0, header->width() - 52), 40),
				Qt::AlignVCenter | Qt::TextSingleLine,
				title);
		}, header->lifetime());

		const auto label = box->addRow(
			object_ptr<Ui::FlatLabel>(
				box,
				rpl::single(body),
				st::boxLabel),
			st::boxRowPadding);
		label->setSelectable(true);

		const auto details = box->addRow(
			object_ptr<Ui::FlatLabel>(
				box,
				tr::lng_authorgram_support_details(),
				st::boxDividerLabel),
			QMargins(
				st::boxRowPadding.left(),
				st::defaultVerticalListSkip,
				st::boxRowPadding.right(),
				st::defaultVerticalListSkip));
		details->setSelectable(true);

		box->addButton(tr::lng_authorgram_badge_details_button(), [=] {
			box->closeBox();
			ShowSupportAuthorGramBox(controller);
		});
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Badges
