#include "authorgram/settings/home_cover.h"

#include "authorgram/ag_badge_sync.h"
#include "authorgram/ag_badges_ui.h"
#include "authorgram/features/updates/checker.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_builder.h"
#include "ui/click_handler.h"
#include "ui/painter.h"
#include "ui/rp_widget.h"
#include "ui/ui_utility.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/main_window.h"

#include "styles/style_layers.h"
#include "styles/style_authorgram.h"
#include "styles/style_settings.h"

#include <rpl/event_stream.h>

#include <algorithm>

namespace AuthorGram {
namespace {

using Updates::Status;

[[nodiscard]] QString VersionText() {
	return Updates::FormattedAppVersion();
}

[[nodiscard]] TextWithEntities StatusText(const Updates::UpdateState &state) {
	const auto check = [](QString text) {
		return TextWithEntities{ text + u" \u00B7 "_q }.append(
			tr::link(tr::lng_authorgram_update_check_now(tr::now)));
	};
	switch (state.status) {
	case Status::Checking:
		return { tr::lng_authorgram_update_checking(tr::now) };
	case Status::Downloading:
		return { u"Downloading update... %1%"_q.arg(state.progress) };
	case Status::Installing:
		return { u"Installing update..."_q };
	case Status::UpToDate:
		return { tr::lng_authorgram_cover_up_to_date(tr::now) };
	case Status::Failed:
		return check(tr::lng_authorgram_cover_failed(tr::now));
	case Status::Managed:
		return { tr::lng_authorgram_cover_package(tr::now) };
	case Status::Available: {
		if (!state.update) {
			break;
		}
		const auto &update = *state.update;
		return TextWithEntities{ tr::lng_authorgram_cover_available(
			tr::now,
			lt_version,
			update.version) + u" \u00B7 "_q }.append(tr::link(
				u"Update now"_q));
	}
	case Status::Unknown:
		break;
	}
	return tr::link(tr::lng_authorgram_update_check_now(tr::now));
}

} // namespace

object_ptr<Ui::RpWidget> CreateAppCover(
		QWidget *parent,
		Main::Session *session) {
	auto result = object_ptr<Ui::RpWidget>(parent);
	const auto cover = result.data();
	cover->paintRequest() | rpl::on_next([=] {
		auto p = Painter(cover);
		auto hq = PainterHighQualityEnabler(p);
		const auto side = std::max(8, st::authorgramHomeCoverPadding.left() / 2);
		const auto cardRect = cover->rect().marginsRemoved(
			QMargins(side, 4, side, 4));
		p.setPen(QPen(st::shadowFg, st::lineWidth));
		p.setBrush(st::windowBgOver);
		p.drawRoundedRect(cardRect, 14, 14);
	}, cover->lifetime());
	const auto logo = Ui::CreateChild<Ui::RpWidget>(cover);
	logo->resize(st::authorgramHomeCoverLogo, st::authorgramHomeCoverLogo);
	logo->paintRequest() | rpl::on_next([=] {
		auto p = QPainter(logo);
		auto hq = PainterHighQualityEnabler(p);
		p.drawImage(logo->rect(), Window::LogoNoMargin());
	}, logo->lifetime());
	const auto title = Ui::CreateChild<Ui::FlatLabel>(
		cover,
		tr::lng_authorgram_settings(),
		st::settingsCoverName);
	const auto version = Ui::CreateChild<Ui::FlatLabel>(
		cover,
		VersionText(),
		st::settingsCoverStatus);
	const auto relayout = cover->lifetime().make_state<rpl::event_stream<>>();
	const auto badgeRow = session
		? Ui::CreateChild<Ui::RpWidget>(cover)
		: nullptr;
	if (badgeRow) {
		const auto refreshBadge = [=] {
			const auto uid = int64_t(session->userId().bare);
			const auto type = AuthorGram::Badges::ResolveUserBadge(uid);
			if (type == AuthorGram::Ext::BadgeType::None) {
				badgeRow->resize(0, 0);
				badgeRow->hide();
			} else {
				const auto tier = AuthorGram::Badges::BadgeTierName(type);
				const auto tw = st::semiboldFont->width(tier);
				badgeRow->resize(22 + 8 + tw + 24, 32);
				badgeRow->show();
				badgeRow->update();
			}
			relayout->fire({});
		};
		badgeRow->paintRequest() | rpl::on_next([=] {
			const auto uid = int64_t(session->userId().bare);
			const auto type = AuthorGram::Badges::ResolveUserBadge(uid);
			if (type == AuthorGram::Ext::BadgeType::None) {
				return;
			}
			auto p = Painter(badgeRow);
			auto hq = PainterHighQualityEnabler(p);
			p.setPen(QPen(st::shadowFg, st::lineWidth));
			p.setBrush(st::windowBg);
			p.drawRoundedRect(badgeRow->rect(), 16, 16);
			AuthorGram::Badges::PaintBadgeAt(
				p,
				type,
				10,
				(badgeRow->height() - 22) / 2,
				22,
				st::windowActiveTextFg->c);
			p.setFont(st::semiboldFont);
			p.setPen(st::windowFg);
			p.drawText(
				QRect(38, 0, badgeRow->width() - 46, badgeRow->height()),
				Qt::AlignVCenter | Qt::AlignLeft,
				AuthorGram::Badges::BadgeTierName(type));
		}, badgeRow->lifetime());
		refreshBadge();
		AuthorGram::Badges::Updates(
		) | rpl::on_next(refreshBadge, badgeRow->lifetime());
	}
	const auto status = Ui::CreateChild<Ui::FlatLabel>(
		cover,
		st::settingsCoverStatus);
	Updates::StateValue(
	) | rpl::on_next([=](const Updates::UpdateState &state) {
		status->setMarkedText(StatusText(state));
		if (state.status == Status::Unknown
			|| state.status == Status::Failed) {
			status->setLink(1, std::make_shared<LambdaClickHandler>([] {
				Updates::CheckForUpdatesNow(nullptr);
			}));
		} else if (state.status == Status::Available && state.update) {
			status->setLink(1, std::make_shared<LambdaClickHandler>([] {
				Updates::ShowAvailableUpdateDialog();
			}));
		}
		relayout->fire({});
	}, status->lifetime());

	const auto &padding = st::authorgramHomeCoverPadding;
	const auto topPad = std::max(16, padding.top());
	const auto bottomPad = std::max(16, padding.bottom());
	rpl::combine(
		cover->widthValue(),
		status->naturalWidthValue(),
		relayout->events_starting_with({})
	) | rpl::on_next([=](int width, int, rpl::empty_value) {
		if (width <= 0) {
			return;
		}
		const auto available = std::max(
			60,
			width - padding.left() - padding.right());
		const auto place = [&](not_null<Ui::RpWidget*> widget, int top) {
			widget->moveToLeft((width - widget->width()) / 2, top, width);
			return top + widget->height();
		};
		const auto fit = [&](not_null<Ui::FlatLabel*> label, int top) {
			label->resizeToNaturalWidth(available);
			return place(label, top);
		};
		auto top = place(logo, topPad) + st::authorgramHomeCoverLogoSkip;
		top = fit(title, top) + st::authorgramHomeCoverLineSkip;
		top = fit(version, top) + st::authorgramHomeCoverLineSkip;
		if (badgeRow && !badgeRow->isHidden()) {
			top = place(badgeRow, top) + st::authorgramHomeCoverLineSkip;
		}
		top = fit(status, top);
		cover->resize(width, top + bottomPad);
	}, cover->lifetime());
	return result;
}

void AddHomeCover(::Settings::Builder::SectionBuilder &builder) {
	const auto session = builder.session();
	builder.add([=](const ::Settings::Builder::WidgetContext &context) {
		return ::Settings::Builder::SectionBuilder::WidgetToAdd{
			.widget = CreateAppCover(context.container, session),
		};
	});
}

} // namespace AuthorGram
