#include "authorgram/ag_glass_ui.h"
#include "authorgram/hooks/interface/modern_glass.h"

#include "authorgram/ag_support_ui.h"
#include "authorgram/ext_host.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"
#include "ui/chat/chat_theme.h"
#include "ui/effects/animations.h"
#include "ui/image/image_prepare.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/style/style_core_palette.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"

#include "styles/style_chat.h"
#include "styles/style_dialogs.h"
#include "styles/style_info.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"
#include "styles/style_window.h"

#include <rpl/event_stream.h>

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtGui/QBrush>
#include <QtGui/QPainterPath>
#include <QtGui/QPen>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

#include <algorithm>

namespace AuthorGram::Interface {
namespace {

struct BlurCache {
	QString key;
	QSize fill;
	int32 paletteChecksum = 0;
	int intensity = 0;
	QImage blurred;
};

ModernGlassConfig gConfig;
bool gConfigLoaded = false;
int64_t gActiveUserId = 0;
BlurCache gBlurCache;

[[nodiscard]] QString ConfigPath() {
	return cWorkingDir() + u"tdata/authorgram/glass_ui.json"_q;
}

rpl::event_stream<> &ChangesStream() {
	static rpl::event_stream<> stream;
	return stream;
}

[[nodiscard]] const ModernGlassConfig &EnsureLoaded() {
	if (!gConfigLoaded) {
		gConfig = LoadModernGlassConfig();
		gConfigLoaded = true;
	}
	return gConfig;
}

[[nodiscard]] bool IsDarkColor(const QColor &c) {
	return c.lightnessF() < 0.5;
}

void RepaintAllWindows() {
	for (const auto widget : QApplication::topLevelWidgets()) {
		if (widget && widget->isVisible()) {
			widget->update();
		}
	}
}

[[nodiscard]] QImage GetBlurredBackdrop(
		Ui::ChatTheme *theme,
		QSize fill,
		int intensity) {
	if (!theme || fill.width() <= 0 || fill.height() <= 0 || anim::Disabled()) {
		return QImage();
	}
	const auto &bg = theme->background();
	if (bg.colorForFill) {
		return QImage();
	}
	const auto checksum = style::palette::Checksum();
	if (!gBlurCache.blurred.isNull()
		&& gBlurCache.key == bg.key
		&& gBlurCache.fill == fill
		&& gBlurCache.paletteChecksum == checksum
		&& gBlurCache.intensity == intensity) {
		return gBlurCache.blurred;
	}
	const auto &state = theme->backgroundState(fill);
	const auto &src = state.now.pixmap;
	if (src.isNull()) {
		return QImage();
	}
	const auto scale = 4;
	const auto smallSize = QSize(
		std::max(16, fill.width() / scale),
		std::max(16, fill.height() / scale));
	auto image = src.toImage().convertToFormat(QImage::Format_ARGB32_Premultiplied);
	auto scaled = image.scaled(
		smallSize,
		Qt::IgnoreAspectRatio,
		Qt::SmoothTransformation);
	const auto radius = std::clamp(intensity / 4, 6, 24);
	gBlurCache.blurred = Images::BlurLargeImage(std::move(scaled), radius);
	gBlurCache.key = bg.key;
	gBlurCache.fill = fill;
	gBlurCache.paletteChecksum = checksum;
	gBlurCache.intensity = intensity;
	return gBlurCache.blurred;
}

[[nodiscard]] QColor GlassBorderColor(bool dark, int outlineStyle) {
	if (outlineStyle == 0) {
		return QColor(Qt::transparent);
	}
	if (outlineStyle == 2) {
		return dark ? QColor(255, 255, 255, 24) : QColor(0, 0, 0, 18);
	}
	return dark ? QColor(255, 255, 255, 42) : QColor(255, 255, 255, 130);
}

[[nodiscard]] QColor GlassTintColor(const QColor &base, int intensity) {
	auto tint = base;
	const auto alpha = std::clamp(224 - (intensity * 52) / 100, 158, 224);
	tint.setAlpha(alpha);
	return tint;
}

} // namespace

ModernGlassConfig LoadModernGlassConfig() {
	ModernGlassConfig out;
	QFile f(ConfigPath());
	if (!f.open(QIODevice::ReadOnly)) {
		return out;
	}
	const auto obj = QJsonDocument::fromJson(f.read(8192)).object();
	out.enabled = obj.value(u"enabled"_q).toBool(false);
	out.blurIntensity = std::clamp(obj.value(u"blurIntensity"_q).toInt(65), 20, 100);
	out.outlineStyle = std::clamp(obj.value(u"outlineStyle"_q).toInt(1), 0, 2);
	return out;
}

void SaveModernGlassConfig(const ModernGlassConfig &cfg) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	ModernGlassConfig normalized;
	normalized.enabled = cfg.enabled;
	normalized.blurIntensity = std::clamp(cfg.blurIntensity, 20, 100);
	normalized.outlineStyle = std::clamp(cfg.outlineStyle, 0, 2);
	const auto obj = QJsonObject{
		{ u"enabled"_q, normalized.enabled },
		{ u"blurIntensity"_q, normalized.blurIntensity },
		{ u"outlineStyle"_q, normalized.outlineStyle },
	};
	QFile f(ConfigPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
	gConfig = normalized;
	gConfigLoaded = true;
	gBlurCache.blurred = QImage();
	ChangesStream().fire({});
	RepaintAllWindows();
}

bool IsModernGlassAllowed(int64_t userId) {
	return AuthorGram::Ext::CanUseCapability(
		userId,
		AuthorGram::Ext::Capability::ModernGlass);
}

rpl::producer<> ModernGlassChanges() {
	return ChangesStream().events();
}

bool ModernGlassEnabled(not_null<Main::Session*> session) {
	if (!EnsureLoaded().enabled) {
		return false;
	}
	return IsModernGlassAllowed(int64_t(session->userId().bare));
}

bool ModernGlassEnabled() {
	if (!EnsureLoaded().enabled || gActiveUserId <= 0) {
		return false;
	}
	return IsModernGlassAllowed(gActiveUserId);
}

void SetModernGlassActiveSession(Main::Session *session) {
	gActiveUserId = session ? int64_t(session->userId().bare) : 0;
	gBlurCache.blurred = QImage();
}

bool PaintGlassTopBar(
		Painter &p,
		not_null<QWidget*> widget,
		Window::SessionController *controller) {
	if (!controller || !ModernGlassEnabled(&controller->session())) {
		return false;
	}
	const auto &cfg = EnsureLoaded();
	const auto rect = QRect(0, 0, widget->width(), st::topBarHeight);
	const auto win = widget->window();
	const auto contentH = win
		? std::max(rect.height(), win->height())
		: std::max(rect.height(), 720);
	const auto fill = QSize(widget->width(), contentH);
	const auto blurred = GetBlurredBackdrop(
		controller->currentChatTheme(),
		fill,
		cfg.blurIntensity);

	p.save();
	if (!blurred.isNull()) {
		const auto srcH = std::max(
			1,
			(rect.height() * blurred.height()) / std::max(1, fill.height()));
		p.drawImage(
			rect,
			blurred,
			QRect(0, 0, blurred.width(), std::min(srcH, blurred.height())));
	}
	const auto baseBg = st::topBarBg->c;
	const auto dark = IsDarkColor(baseBg);
	p.fillRect(rect, GlassTintColor(baseBg, cfg.blurIntensity));

	if (cfg.outlineStyle != 0) {
		p.fillRect(
			QRect(0, rect.height() - 1, rect.width(), 1),
			GlassBorderColor(dark, cfg.outlineStyle));
	}
	p.restore();
	return true;
}

bool PaintGlassComposeBar(
		Painter &p,
		not_null<QWidget*> widget,
		QRect rect,
		Window::SessionController *controller) {
	if (!controller || !ModernGlassEnabled(&controller->session())) {
		return false;
	}
	const auto &cfg = EnsureLoaded();
	const auto fill = QSize(widget->width(), std::max(widget->height(), 1));
	const auto blurred = GetBlurredBackdrop(
		controller->currentChatTheme(),
		fill,
		cfg.blurIntensity);

	p.save();
	auto hq = PainterHighQualityEnabler(p);
	const auto pillRect = rect.marginsRemoved(QMargins(8, 3, 8, 3));
	const auto radius = std::min(18., pillRect.height() / 2.);
	QPainterPath clipPath;
	clipPath.addRoundedRect(QRectF(pillRect), radius, radius);
	p.setClipPath(clipPath);

	if (!blurred.isNull()) {
		const auto sy = std::clamp(
			(pillRect.y() * blurred.height()) / std::max(1, fill.height()),
			0,
			std::max(0, blurred.height() - 1));
		const auto sh = std::clamp(
			(pillRect.height() * blurred.height()) / std::max(1, fill.height()),
			1,
			std::max(1, blurred.height() - sy));
		p.drawImage(pillRect, blurred, QRect(0, sy, blurred.width(), sh));
	}
	const auto baseBg = st::historyComposeAreaBg->c;
	const auto dark = IsDarkColor(baseBg);
	p.fillPath(clipPath, GlassTintColor(baseBg, cfg.blurIntensity));
	p.setClipping(false);

	if (cfg.outlineStyle != 0) {
		const auto borderColor = GlassBorderColor(dark, cfg.outlineStyle);
		p.setPen(QPen(borderColor, 1.0));
		p.setBrush(Qt::NoBrush);
		p.drawRoundedRect(QRectF(pillRect).adjusted(0.5, 0.5, -0.5, -0.5), radius, radius);
	}
	p.restore();
	return true;
}

bool PaintGlassDialogRow(
		Painter &p,
		QRect geometry,
		bool active,
		bool selected,
		const QBrush &defaultBg) {
	if (!ModernGlassEnabled()) {
		return false;
	}
	const auto &cfg = EnsureLoaded();
	if (!active && !selected) {
		p.fillRect(geometry, defaultBg);
		return true;
	}
	p.save();
	p.fillRect(geometry, st::dialogsBg);
	auto hq = PainterHighQualityEnabler(p);
	const auto pill = geometry.marginsRemoved(QMargins(6, 2, 6, 2));
	const auto radius = 12.;
	auto fill = defaultBg.color();
	const auto dark = IsDarkColor(st::dialogsBg->c);
	if (active) {
		fill.setAlpha(std::clamp(235 - (cfg.blurIntensity * 25) / 100, 195, 240));
	} else {
		fill.setAlpha(dark ? 155 : 180);
	}
	p.setPen(Qt::NoPen);
	p.setBrush(fill);
	p.drawRoundedRect(QRectF(pill), radius, radius);
	if (cfg.outlineStyle != 0) {
		auto edge = GlassBorderColor(dark, cfg.outlineStyle);
		if (!active) {
			edge.setAlpha(edge.alpha() / 2);
		}
		p.setPen(QPen(edge, 1.0));
		p.setBrush(Qt::NoBrush);
		p.drawRoundedRect(QRectF(pill).adjusted(0.5, 0.5, -0.5, -0.5), radius, radius);
	}
	p.restore();
	return true;
}

void ShowModernGlassBox(Window::SessionController *controller) {
	if (!controller) {
		return;
	}
	const auto uid = int64_t(controller->session().userId().bare);
	if (!IsModernGlassAllowed(uid)) {
		AuthorGram::ShowSupportAuthorGramBox(controller);
		return;
	}
	const auto initial = LoadModernGlassConfig();
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_glass_title());
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_glass_about(),
			st::boxLabel));
		Ui::AddSkip(box->verticalLayout(), 8);

		const auto enableCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_glass_enable(tr::now),
			initial.enabled,
			st::defaultBoxCheckbox));
		Ui::AddSkip(box->verticalLayout(), 10);

		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_glass_intensity());
		const auto initPreset = (initial.blurIntensity <= 45)
			? 35
			: (initial.blurIntensity >= 80)
			? 90
			: 65;
		const auto intensityGroup = std::make_shared<Ui::RadiobuttonGroup>(initPreset);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, intensityGroup, 35,
			tr::lng_authorgram_glass_soft(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, intensityGroup, 65,
			tr::lng_authorgram_glass_balanced(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, intensityGroup, 90,
			tr::lng_authorgram_glass_deep(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
		Ui::AddSkip(box->verticalLayout(), 8);

		Ui::AddSubsectionTitle(
			box->verticalLayout(),
			tr::lng_authorgram_glass_outline());
		const auto outlineGroup = std::make_shared<Ui::RadiobuttonGroup>(
			initial.outlineStyle);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, outlineGroup, 1,
			tr::lng_authorgram_glass_outline_glare(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, outlineGroup, 2,
			tr::lng_authorgram_glass_outline_solid(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, outlineGroup, 0,
			tr::lng_authorgram_glass_outline_hidden(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);

		box->addButton(tr::lng_settings_save(), [=] {
			SaveModernGlassConfig({
				.enabled = enableCheck->checked(),
				.blurIntensity = intensityGroup->current(),
				.outlineStyle = outlineGroup->current(),
			});
			controller->showToast(tr::lng_settings_save(tr::now));
			box->closeBox();
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Interface
