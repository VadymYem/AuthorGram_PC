#include "authorgram/hooks/online.h"

#include "authorgram/core/options.h"
#include "authorgram/features/online/status.h"
#include "authorgram/schema/gen/settings/interface.h"
#include "base/unixtime.h"
#include "core/click_handler_types.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "dialogs/dialogs_entry.h"
#include "history/history.h"
#include "main/main_session.h"
#include "ui/painter.h"
#include "ui/rp_widget.h"
#include "ui/ui_utility.h"

#include <QtCore/QTimer>
#include "styles/style_chat.h"
#include "styles/style_authorgram.h"

namespace AuthorGram::Hooks::Online {
namespace {

[[nodiscard]] bool Enabled(const AuthorGram::Option<bool> &option) {
	return ForDevice().Get(option);
}

[[nodiscard]] bool Detailed() {
	return Enabled(AuthorGram::Interface::kOnlineStatusDetailed);
}

[[nodiscard]] UserData *StatusUser(PeerData *peer) {
	const auto user = peer ? peer->asUser() : nullptr;
	return (user && !user->isBot() && !user->isSelf() && !user->isServiceUser())
		? user
		: nullptr;
}

} // namespace

QString RowPrefix(gsl::not_null<const Dialogs::Entry*> entry) {
	if (!Enabled(AuthorGram::Interface::kOnlineStatusInChats)) {
		return QString();
	}
	const auto history = entry->asHistory();
	const auto user = history ? StatusUser(history->peer) : nullptr;
	if (!user) {
		return QString();
	}
	const auto now = base::unixtime::now();
	const auto text = Detailed()
		? AuthorGram::Online::ExactText(user->lastseen(), now, false)
		: AuthorGram::Online::CompactText(user->lastseen(), now);
	return text.isEmpty() ? QString() : (text + u" \u00B7 "_q);
}

std::optional<QString> StatusText(
		const Data::LastseenStatus &status,
		TimeId now) {
	if (!Enabled(AuthorGram::Interface::kOnlineStatusInHeader)) {
		return std::nullopt;
	}
	const auto till = status.onlineTill();
	if (till <= 0 || till > now) {
		return std::nullopt;
	}
	return AuthorGram::Online::LastSeenLine(status, now, Detailed());
}

QString LinkTooltip(
		gsl::not_null<Main::Session*> session,
		const std::shared_ptr<ClickHandler> &link) {
	const auto fallback = link ? link->tooltip() : QString();
	if (!link
		|| !fallback.isEmpty()
		|| !Detailed()
		|| !Enabled(AuthorGram::Interface::kOnlineStatusOnSenders)) {
		return fallback;
	}
	const auto value = link->property(kPeerLinkPeerIdProperty);
	if (!value.isValid()) {
		return fallback;
	}
	const auto peer = session->data().peerLoaded(
		PeerId(PeerIdHelper(BareId(value.toULongLong()))));
	const auto user = StatusUser(peer);
	return user
		? AuthorGram::Online::LastSeenLine(
			user->lastseen(),
			base::unixtime::now(),
			true)
		: fallback;
}

bool ShowPrivateAvatar(PeerData *peer) {
	return Enabled(AuthorGram::Interface::kOnlineStatusOnSenders) && StatusUser(peer);
}

void BindAvatar(
		gsl::not_null<Ui::RpWidget*> widget,
		gsl::not_null<PeerData*> peer,
		Fn<void()> visibilityChanged) {
	if (!StatusUser(peer)) {
		return;
	}
	const auto badge = Ui::CreateChild<Ui::RpWidget>(widget);
	badge->setAttribute(Qt::WA_TransparentForMouseEvents);
	widget->sizeValue() | rpl::on_next([=](QSize size) {
		badge->setGeometry(QRect(QPoint(), size));
	}, badge->lifetime());
	badge->paintRequest() | rpl::on_next([=] {
		const auto user = StatusUser(peer);
		if (!user || !Enabled(AuthorGram::Interface::kOnlineStatusOnSenders)
			|| !user->lastseen().isOnline(base::unixtime::now())) {
			return;
		}
		auto painter = QPainter(badge);
		auto quality = PainterHighQualityEnabler(painter);
		const auto size = st::authorgramSenderOnlineSize;
		auto pen = st::windowBg->p;
		pen.setWidthF(st::authorgramSenderOnlineStroke);
		painter.setPen(pen);
		painter.setBrush(st::dialogsOnlineBadgeFg->b);
		painter.drawEllipse(badge->width() - size - 1,
			badge->height() - size - 1, size, size);
	}, badge->lifetime());
	const auto isOnline = [=] {
		const auto u = StatusUser(peer);
		return u && Enabled(AuthorGram::Interface::kOnlineStatusOnSenders)
			&& u->lastseen().isOnline(base::unixtime::now());
	};
	const auto lastOnline = std::make_shared<bool>(isOnline());
	const auto timer = new QTimer(badge);
	timer->setInterval(1000);
	QObject::connect(timer, &QTimer::timeout, badge, [=] {
		const auto current = isOnline();
		if (current != *lastOnline) {
			*lastOnline = current;
			if (badge->isVisible()) {
				badge->update();
			}
		}
	});
	ForDevice().Value(
		AuthorGram::Interface::kOnlineStatusOnSenders
	) | rpl::on_next([=](bool enabled) {
		if (enabled) {
			timer->start();
		} else {
			timer->stop();
		}
		badge->update();
	}, badge->lifetime());
	ForDevice().Value(AuthorGram::Interface::kOnlineStatusOnSenders)
	| rpl::skip(1) | rpl::on_next(std::move(visibilityChanged), badge->lifetime());
	badge->show();
}

void PaintSender(
		QPainter &p,
		gsl::not_null<PeerData*> from,
		int top,
		int outerWidth) {
	if (!Enabled(AuthorGram::Interface::kOnlineStatusOnSenders)) {
		return;
	}
	const auto user = StatusUser(from);
	if (!user || !user->lastseen().isOnline(base::unixtime::now())) {
		return;
	}
	const auto size = st::authorgramSenderOnlineSize;
	const auto left = st::historyPhotoLeft + st::msgPhotoSize - size;
	const auto y = top + st::msgPhotoSize - size;
	auto hq = PainterHighQualityEnabler(p);
	auto pen = st::windowBg->p;
	pen.setWidthF(st::authorgramSenderOnlineStroke);
	p.setPen(pen);
	p.setBrush(st::dialogsOnlineBadgeFg->b);
	p.drawEllipse(style::rtlrect(left, y, size, size, outerWidth));
}

} // namespace AuthorGram::Hooks::Online
