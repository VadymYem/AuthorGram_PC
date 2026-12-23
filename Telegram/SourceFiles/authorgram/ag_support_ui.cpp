#include "authorgram/ag_support_ui.h"

#include "authorgram/ag_badges_ui.h"
#include "authorgram/ext_host.h"
#include "core/file_utilities.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings/settings_common.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/rp_widget.h"
#include "ui/text/text_utilities.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"

#include <QtCore/QRect>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtGui/QPainterPath>

#include <algorithm>
#include <array>

namespace AuthorGram {
namespace {

struct CapabilityRow {
	tr::phrase<> label;
	bool freeTier = false;
	bool supportTier = false;
	bool supportProTier = false;
};

struct CryptoWallet {
	const char *network = nullptr;
	const char *address = nullptr;
};

constexpr auto kWallets = std::array<CryptoWallet, 5>{{
	{ "USDT · TON / TON", "UQAF4Y20285wR89pguiWrI8hmWHYx1hTrVUhghEcfWRq4ks6" },
	{ "USDT · TRX / TRX", "TRp5sEtvVULfnZU26pxxc979s8v9nZGj1W" },
	{ "USDT · ETH / ETH", "0x129D3d671fAcF1bb90611b5193f169Ff248045dA" },
	{ "BTC", "bc1qjle0pg0yv0dcdx39ltk9trt7semwpzy2zlhj68" },
	{ "SOL", "DV4zuPMU86WGU7hGQkHQAQsLrp5rweRWHwQFZowTVHCw" },
}};

void AddHeroCard(
		not_null<Ui::GenericBox*> box,
		Ext::BadgeType myBadge) {
	const auto card = box->addRow(
		object_ptr<Ui::RpWidget>(box),
		QMargins(
			st::boxRowPadding.left(),
			st::defaultVerticalListSkip,
			st::boxRowPadding.right(),
			st::defaultVerticalListSkip));
	const auto displayBadge = (myBadge != Ext::BadgeType::None)
		? myBadge
		: Ext::BadgeType::Support;
	const auto header = Ui::Text::Bold(tr::lng_authorgram_support_hero_title(tr::now))
		.append(u"\n"_q)
		.append(tr::lng_authorgram_support_hero_subtitle(tr::now));
	const auto meta = tr::lng_authorgram_support_status_line(
		tr::now,
		lt_value,
		Badges::BadgeTierName(myBadge))
		+ u"\n"_q
		+ tr::lng_authorgram_support_details(tr::now);

	const auto titleLabel = Ui::CreateChild<Ui::FlatLabel>(
		card,
		rpl::single(header),
		st::boxLabel);
	titleLabel->setSelectable(true);
	const auto metaLabel = Ui::CreateChild<Ui::FlatLabel>(
		card,
		rpl::single(meta),
		st::boxDividerLabel);
	metaLabel->setSelectable(true);

	card->paintRequest() | rpl::on_next([=] {
		Painter p(card);
		auto hq = PainterHighQualityEnabler(p);
		auto path = QPainterPath();
		path.addRoundedRect(
			QRectF(card->rect()).adjusted(0.5, 0.5, -0.5, -0.5),
			st::roundRadiusLarge,
			st::roundRadiusLarge);
		p.fillPath(path, st::boxDividerBg);
		p.setPen(QPen(st::shadowFg->c, 1));
		p.drawPath(path);
		Badges::PaintBadgeAt(
			p,
			displayBadge,
			14,
			16,
			40,
			st::windowActiveTextFg->c);
	}, card->lifetime());

	card->widthValue() | rpl::on_next([=](int w) {
		if (w <= 0) {
			return;
		}
		constexpr auto kPad = 14;
		constexpr auto kTextLeft = 66;
		const auto avail = std::max(100, w - kTextLeft - kPad);
		titleLabel->resizeToWidth(avail);
		metaLabel->resizeToWidth(avail);
		titleLabel->moveToLeft(kTextLeft, kPad, w);
		metaLabel->moveToLeft(
			kTextLeft,
			kPad + titleLabel->height() + 6,
			w);
		const auto contentBottom = kPad
			+ titleLabel->height()
			+ 6
			+ metaLabel->height()
			+ kPad;
		card->resize(w, std::max(76, contentBottom));
	}, card->lifetime());
}

void AddTierCard(
		not_null<Ui::GenericBox*> box,
		Ext::BadgeType badge,
		const QString &title,
		const QString &price,
		const QString &details,
		const QString &url) {
	const auto card = box->addRow(
		object_ptr<Ui::RpWidget>(box),
		QMargins(
			st::boxRowPadding.left(),
			4,
			st::boxRowPadding.right(),
			6));
	const auto badgeTint = st::windowActiveTextFg->c;
	auto headline = Ui::Text::Bold(title + u" · "_q + price)
		.append(u"\n"_q)
		.append(details);
	const auto text = Ui::CreateChild<Ui::FlatLabel>(
		card,
		rpl::single(headline),
		st::boxLabel);
	text->setSelectable(true);

	const auto cta = Ui::CreateChild<Ui::RoundButton>(
		card,
		tr::lng_authorgram_support_cta(),
		st::defaultActiveButton);
	cta->setTextTransform(Ui::RoundButtonTextTransform::ToUpper);
	cta->setClickedCallback([=] { File::OpenUrl(url); });

	card->paintRequest() | rpl::on_next([=] {
		Painter p(card);
		auto hq = PainterHighQualityEnabler(p);
		auto path = QPainterPath();
		path.addRoundedRect(
			QRectF(card->rect()).adjusted(0.5, 0.5, -0.5, -0.5),
			st::roundRadiusLarge,
			st::roundRadiusLarge);
		p.fillPath(path, st::boxDividerBg);
		p.setPen(QPen(st::shadowFg->c, 1));
		p.drawPath(path);
		Badges::PaintBadgeAt(p, badge, 12, 14, 34, badgeTint);
	}, card->lifetime());

	card->widthValue() | rpl::on_next([=](int w) {
		if (w <= 0) {
			return;
		}
		constexpr auto kPad = 12;
		constexpr auto kTextLeft = 56;
		const auto avail = std::max(100, w - kTextLeft - kPad);
		text->resizeToWidth(avail);
		text->moveToLeft(kTextLeft, kPad, w);
		cta->setFullWidth(avail);
		cta->moveToLeft(kTextLeft, kPad + text->height() + 8, w);
		const auto totalHeight = kPad
			+ text->height()
			+ 8
			+ cta->height()
			+ kPad;
		card->resize(w, std::max(64, totalHeight));
	}, card->lifetime());
}

void AddBenefitsTable(not_null<Ui::GenericBox*> box) {
	static const auto kRows = std::array<CapabilityRow, 9>{{
		{ tr::lng_authorgram_support_cap_basic_qr, true, true, true },
		{ tr::lng_authorgram_support_cap_channel_feed, true, true, true },
		{ tr::lng_authorgram_support_cap_adv_audio, false, true, true },
		{ tr::lng_authorgram_support_cap_adv_qr, false, true, true },
		{ tr::lng_authorgram_support_cap_virustotal, false, true, true },
		{ tr::lng_authorgram_support_cap_encryption, false, true, true },
		{ tr::lng_authorgram_support_cap_adv_filters, false, false, true },
		{ tr::lng_authorgram_support_cap_privacy_pro, false, false, true },
		{ tr::lng_authorgram_support_cap_modern_glass, false, false, true },
	}};

	const auto table = box->addRow(
		object_ptr<Ui::RpWidget>(box),
		QMargins(
			st::boxRowPadding.left(),
			4,
			st::boxRowPadding.right(),
			6));
	constexpr auto kHeaderHeight = 32;
	constexpr auto kRowHeight = 28;
	const auto totalHeight = kHeaderHeight + int(kRows.size()) * kRowHeight + 36;
	table->resize(table->width(), totalHeight);

	const auto colFree = tr::lng_authorgram_support_col_free(tr::now);
	const auto colSup = tr::lng_authorgram_support_col_support(tr::now);
	const auto colPro = tr::lng_authorgram_support_col_pro(tr::now);
	const auto specialNote = tr::lng_authorgram_support_all_tiers_note(tr::now);

	table->paintRequest() | rpl::on_next([=] {
		Painter p(table);
		auto hq = PainterHighQualityEnabler(p);
		const auto w = table->width();
		if (w <= 0) {
			return;
		}
		auto border = QPainterPath();
		border.addRoundedRect(
			QRectF(0.5, 0.5, w - 1.0, table->height() - 1.0),
			st::roundRadiusLarge,
			st::roundRadiusLarge);
		p.fillPath(border, st::boxDividerBg);
		p.setPen(QPen(st::shadowFg->c, 1));
		p.drawPath(border);

		constexpr auto kColWidth = 52;
		const auto col3X = w - kColWidth - 8;
		const auto col2X = col3X - kColWidth;
		const auto col1X = col2X - kColWidth;
		const auto labelWidth = std::max(60, col1X - 16);

		p.setFont(st::semiboldFont);
		p.setPen(st::windowSubTextFg);
		const auto colFlags = Qt::AlignCenter | Qt::TextSingleLine;
		p.drawText(QRect(col1X, 4, kColWidth, kHeaderHeight - 4), colFlags, colFree);
		p.drawText(QRect(col2X, 4, kColWidth, kHeaderHeight - 4), colFlags, colSup);
		p.drawText(QRect(col3X, 4, kColWidth, kHeaderHeight - 4), colFlags, colPro);

		p.setPen(QPen(st::shadowFg->c, 1));
		p.drawLine(8, kHeaderHeight, w - 8, kHeaderHeight);

		const auto checkMark = u"✓"_q;
		const auto dashMark = u"—"_q;
		for (auto i = 0; i < int(kRows.size()); ++i) {
			const auto y = kHeaderHeight + i * kRowHeight;
			const auto &row = kRows[i];
			p.setFont(st::normalFont);
			p.setPen(st::windowFg);
			const auto text = p.fontMetrics().elidedText(
				row.label(tr::now),
				Qt::ElideRight,
				labelWidth);
			p.drawText(
				QRect(12, y, labelWidth, kRowHeight),
				Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
				text);

			auto drawCell = [&](int x, bool enabled) {
				p.setFont(enabled ? st::semiboldFont : st::normalFont);
				p.setPen(enabled ? st::windowActiveTextFg : st::windowSubTextFg);
				p.drawText(
					QRect(x, y, kColWidth, kRowHeight),
					colFlags,
					enabled ? checkMark : dashMark);
			};
			drawCell(col1X, row.freeTier);
			drawCell(col2X, row.supportTier);
			drawCell(col3X, row.supportProTier);

			p.setPen(QPen(st::shadowFg->c, 1));
			p.drawLine(12, y + kRowHeight - 1, w - 12, y + kRowHeight - 1);
		}

		const auto footerY = kHeaderHeight + int(kRows.size()) * kRowHeight + 8;
		Badges::PaintBadgeAt(p, Ext::BadgeType::Author, 12, footerY + 1, 18, st::windowActiveTextFg->c);
		Badges::PaintBadgeAt(p, Ext::BadgeType::Love, 34, footerY + 1, 18, st::windowActiveTextFg->c);
		p.setFont(st::normalFont);
		p.setPen(st::windowSubTextFg);
		const auto footerText = p.fontMetrics().elidedText(
			specialNote,
			Qt::ElideRight,
			std::max(60, w - 70));
		p.drawText(
			QRect(58, footerY, std::max(60, w - 70), 20),
			Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
			footerText);
	}, table->lifetime());
}

void AddLinkRow(
		not_null<Ui::GenericBox*> box,
		const style::icon &icon,
		const QString &title,
		const QString &url) {
	const auto button = Settings::AddButtonWithIcon(
		box->verticalLayout(),
		rpl::single(title),
		st::settingsButton,
		{ &icon, Settings::IconType::Simple });
	button->setClickedCallback([=] {
		File::OpenUrl(url);
	});
}

void AddWalletRow(
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller,
		const CryptoWallet &wallet) {
	const auto net = QString::fromUtf8(wallet.network);
	const auto addr = QString::fromUtf8(wallet.address);
	const auto shortAddr = (addr.size() > 20)
		? (addr.left(10) + u"…"_q + addr.right(6))
		: addr;
	const auto button = Settings::AddButtonWithLabel(
		box->verticalLayout(),
		rpl::single(net),
		rpl::single(shortAddr),
		st::settingsButton,
		{ &st::menuIconCopy, Settings::IconType::Simple });
	button->setClickedCallback(crl::guard(controller, [=] {
		QGuiApplication::clipboard()->setText(addr);
		controller->showToast(tr::lng_authorgram_support_wallet_copied(
			tr::now,
			lt_value,
			net));
	}));
}

} // namespace

void ShowSupportAuthorGramBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	const auto uid = qint64(controller->session().userId().bare);
	const auto myBadge = Badges::ResolveUserBadge(uid);
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(st::boxWideWidth);
		box->setTitle(tr::lng_authorgram_support_title());

		AddHeroCard(box, myBadge);

		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_support_tiers_heading());
		AddTierCard(
			box,
			Ext::BadgeType::Support,
			tr::lng_authorgram_support_tier_regular(tr::now),
			u"5 \u20AC"_q,
			tr::lng_authorgram_support_tier_regular_desc(tr::now),
			u"https://authorche.top/donate?utm_source=authorgram"_q);
		AddTierCard(
			box,
			Ext::BadgeType::SupportPro,
			tr::lng_authorgram_support_tier_pro(tr::now),
			u"10 \u20AC"_q,
			tr::lng_authorgram_support_tier_pro_desc(tr::now),
			u"https://authorche.top/donate?utm_source=authorgram"_q);

		Ui::AddSkip(box->verticalLayout(), 4);
		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_support_benefits_heading());
		AddBenefitsTable(box);

		Ui::AddSkip(box->verticalLayout(), 4);
		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_support_crypto_heading());
		for (const auto &wallet : kWallets) {
			AddWalletRow(box, controller, wallet);
		}

		Ui::AddSkip(box->verticalLayout(), 4);
		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_support_links_heading());
		AddLinkRow(
			box,
			st::menuIconInfo,
			tr::lng_authorgram_support_open_site(tr::now),
			u"https://authorche.top/authorgram"_q);
		AddLinkRow(
			box,
			st::menuIconGroups,
			tr::lng_authorgram_support_community_chat(tr::now),
			u"https://t.me/+5roTM21GdIsxZDhi"_q);
		AddLinkRow(
			box,
			st::menuIconInfo,
			tr::lng_authorgram_support_contact_author(tr::now),
			u"https://t.me/author_che"_q);
		AddLinkRow(
			box,
			st::menuIconReport,
			tr::lng_authorgram_support_report_bug(tr::now),
			u"https://authorche.top/cu"_q);

		box->addButton(tr::lng_authorgram_support_open_portal(), [=] {
			File::OpenUrl(u"https://authorche.top/authorgram"_q);
		});
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram
