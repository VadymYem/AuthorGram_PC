#pragma once

#include "authorgram/ext_host.h"
#include "base/basic_types.h"

#include <QtCore/QRect>
#include <QtCore/QString>
#include <QtGui/QColor>
#include <QtGui/QPixmap>

class Painter;
class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::Badges {

[[nodiscard]] int64_t BotApiPeerId(not_null<const PeerData*> peer);
[[nodiscard]] Ext::BadgeType ResolvePeerBadge(not_null<const PeerData*> peer);
[[nodiscard]] Ext::BadgeType ResolveUserBadge(int64_t userId);
[[nodiscard]] QString BadgeTierName(Ext::BadgeType type);
[[nodiscard]] int BadgeLogicalSize();

[[nodiscard]] QPixmap BadgePixmap(
	Ext::BadgeType type,
	int logicalSize,
	qreal devicePixelRatio,
	QColor authorTint);

int PaintPeerBadge(
	Painter &p,
	not_null<const PeerData*> peer,
	QRect rectForName,
	int nameWidth,
	int outerWidth,
	QColor authorTint);

void PaintBadgeAt(
	Painter &p,
	Ext::BadgeType type,
	int x,
	int y,
	int logicalSize,
	QColor authorTint);

void ShowBadgeInfoBox(
	Window::SessionController *controller,
	Ext::BadgeType type,
	const QString &peerName);

} // namespace AuthorGram::Badges
