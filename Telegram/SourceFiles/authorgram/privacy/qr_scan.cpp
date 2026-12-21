#include "authorgram/privacy/qr_scan.h"
#include "authorgram/hooks/privacy/qr.h"
#include "authorgram/privacy/login_token.h"
#include "authorgram/privacy/qr_decode.h"
#include "apiwrap.h"
#include "base/call_delayed.h"
#include "core/application.h"
#include "core/click_handler_types.h"
#include "core/file_utilities.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "main/session/session_show.h"
#include "mtproto/mtproto_response.h"
#include "qr/qr_generate.h"
#include "ui/boxes/confirm_box.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "window/main_window.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"

#include <QtCore/QUrl>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtGui/QScreen>

namespace AuthorGram::Privacy {
namespace {

constexpr auto kScreenDelay = crl::time(300);

[[nodiscard]] QStringList Decode(const QImage &image) {
	if (image.isNull()) {
		return QStringList();
	}
	const auto gray = image.convertToFormat(QImage::Format_Grayscale8);
	return DecodeQrCodes({
		.pixels = gray.constBits(),
		.width = gray.width(),
		.height = gray.height(),
		.stride = int(gray.bytesPerLine()),
	});
}

[[nodiscard]] QStringList DecodeScreens() {
	auto result = QStringList();
	for (const auto screen : QGuiApplication::screens()) {
		result += Decode(screen->grabWindow(0).toImage());
	}
	result.removeDuplicates();
	return result;
}

void AcceptLogin(
		not_null<Window::SessionController*> controller,
		const QByteArray &token) {
	controller->session().api().request(MTPauth_AcceptLoginToken(
		MTP_bytes(token)
	)).done(crl::guard(controller, [=](const MTPAuthorization &result) {
		const auto &data = result.data();
		controller->showToast(tr::lng_authorgram_qr_login_done(
			tr::now,
			lt_device,
			qs(data.vapp_name()) + u", "_q + qs(data.vdevice_model())));
	})).fail(crl::guard(controller, [=](const MTP::Error &error) {
		if (error.type().startsWith(u"AUTH_TOKEN_"_q)) {
			controller->showToast(tr::lng_authorgram_qr_login_expired(tr::now));
		} else {
			MTP::ShowErrorFallback(controller->uiShow(), error);
		}
	})).send();
}

void ConfirmLogin(
		not_null<Window::SessionController*> controller,
		const QByteArray &token) {
	controller->show(Ui::MakeConfirmBox({
		.text = tr::lng_authorgram_qr_login_sure(),
		.confirmed = [=](Fn<void()> &&close) {
			close();
			AcceptLogin(controller, token);
		},
		.confirmText = tr::lng_authorgram_qr_login_confirm(),
		.confirmStyle = &st::attentionBoxButton,
	}));
}

void ShowCodes(
		not_null<Window::SessionController*> controller,
		const QStringList &codes) {
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_qr_result());
		for (const auto &code : codes) {
			const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
				box,
				code,
				st::boxLabel));
			label->setSelectable(true);
			label->setBreakEverywhere(true);
			const auto url = QUrl(code, QUrl::StrictMode);
			const auto scheme = url.scheme();
			if (!url.isValid()
				|| (scheme != u"tg"_q
					&& scheme != u"https"_q
					&& scheme != u"http"_q)) {
				continue;
			}
			const auto open = box->addRow(object_ptr<Ui::LinkButton>(
				box,
				tr::lng_open_link(tr::now)));
			open->setClickedCallback([=] {
				box->closeBox();
				HiddenUrlClickHandler::Open(
					code,
					QVariant::fromValue(ClickHandlerContext{
						.sessionWindow = base::make_weak(controller),
					}));
			});
		}
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

void Handle(
		not_null<Window::SessionController*> controller,
		const QStringList &codes) {
	if (codes.isEmpty()) {
		controller->showToast(tr::lng_authorgram_qr_none(tr::now));
		return;
	}
	for (const auto &code : codes) {
		if (const auto token = ParseLoginToken(code)) {
			ConfirmLogin(controller, *token);
			return;
		}
	}
	ShowCodes(controller, codes);
}

void ChooseImage(not_null<Window::SessionController*> controller) {
	FileDialog::GetOpenPath(
		Core::App().getFileDialogParent(),
		tr::lng_authorgram_qr_from_file(tr::now),
		u"Images (*.png *.jpg *.jpeg *.bmp *.webp *.gif)"_q,
		crl::guard(controller, [=](FileDialog::OpenResult &&result) {
			const auto image = !result.remoteContent.isEmpty()
				? QImage::fromData(result.remoteContent)
				: result.paths.isEmpty()
				? QImage()
				: QImage(result.paths.front());
			Handle(controller, Decode(image));
		}));
}

} // namespace

void ShowQrScanner(gsl::not_null<Window::SessionController*> controller) {
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_qr_scan());
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_qr_scan_about(),
			st::boxLabel));
		const auto add = [&](rpl::producer<QString> text, Fn<void()> handler) {
			const auto button = box->addRow(object_ptr<Ui::SettingsButton>(
				box,
				std::move(text),
				st::settingsButtonNoIcon));
			button->setClickedCallback(std::move(handler));
		};
		add(tr::lng_authorgram_qr_from_screen(), [=] {
			box->closeBox();
			base::call_delayed(kScreenDelay, controller, [=] {
				Handle(controller, DecodeScreens());
			});
		});
		add(tr::lng_authorgram_qr_from_clipboard(), [=] {
			box->closeBox();
			Handle(controller, Decode(QGuiApplication::clipboard()->image()));
		});
		add(tr::lng_authorgram_qr_from_file(), [=] {
			box->closeBox();
			ChooseImage(controller);
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

void ScanQrImage(
		gsl::not_null<Window::SessionController*> controller,
		const QImage &image) {
	Handle(controller, Decode(image));
}

void ScanQrFromMedia(
		Window::SessionController *controller,
		const QImage &image) {
	if (controller) {
		Handle(controller, Decode(image));
	}
}

void ShowQrGenerator(
		gsl::not_null<Window::SessionController*> controller,
		const QString &initialText,
		bool allowPalettes) {
	const auto advQr = allowPalettes;
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(u"Create QR code"_q);
		const auto field = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			rpl::single(u"Text or link"_q),
			initialText));
		box->setFocusCallback([=] { field->setFocusFast(); });

		struct Palette {
			QString name;
			QColor fg;
			QColor bg;
		};
		const auto palettes = std::vector<Palette>{
			{ u"Classic"_q, Qt::black, Qt::white },
			{ u"Telegram"_q, QColor(0x1E, 0x70, 0xB8), QColor(0xF5, 0xFA, 0xFF) },
			{ u"Emerald"_q, QColor(0x0E, 0x6B, 0x4E), QColor(0xF2, 0xFB, 0xF7) },
			{ u"Sunset"_q, QColor(0xA6, 0x3A, 0x24), QColor(0xFF, 0xF7, 0xF4) },
			{ u"Royal"_q, QColor(0x52, 0x2B, 0x8A), QColor(0xF8, 0xF5, 0xFF) },
		};
		const auto paletteIdx = std::make_shared<int>(0);
		const auto currentImage = std::make_shared<QImage>();

		const auto preview = box->addRow(
			object_ptr<Ui::RpWidget>(box),
			QMargins(0, 10, 0, 10));
		preview->resize(260, 260);

		const auto rebuild = [=] {
			const auto text = field->getLastText().trimmed();
			if (text.isEmpty()) {
				*currentImage = QImage();
				preview->update();
				return;
			}
			const auto data = Qr::Encode(text, Qr::Redundancy::Quartile);
			const auto &pal = palettes[advQr ? *paletteIdx : 0];
			const auto qrImg = Qr::Generate(
				data,
				4 * style::DevicePixelRatio(),
				pal.fg,
				pal.bg);
			const auto pad = 16;
			auto canvas = QImage(
				qrImg.width() + pad * 2,
				qrImg.height() + pad * 2,
				QImage::Format_ARGB32_Premultiplied);
			canvas.fill(pal.bg);
			QPainter qp(&canvas);
			qp.setRenderHint(QPainter::Antialiasing, true);
			qp.setRenderHint(QPainter::SmoothPixmapTransform, true);
			qp.drawImage(pad, pad, qrImg);
			const auto &appLogo = Window::Logo();
			if (!appLogo.isNull()) {
				const auto logoSize = std::max(28, qrImg.width() * 20 / 100);
				const auto badgePad = std::max(4, logoSize / 7);
				const auto badgeSize = logoSize + badgePad * 2;
				const auto bx = (canvas.width() - badgeSize) / 2;
				const auto by = (canvas.height() - badgeSize) / 2;
				qp.setPen(Qt::NoPen);
				qp.setBrush(pal.bg);
				qp.drawEllipse(bx, by, badgeSize, badgeSize);
				const auto lx = (canvas.width() - logoSize) / 2;
				const auto ly = (canvas.height() - logoSize) / 2;
				qp.drawImage(
					QRect(lx, ly, logoSize, logoSize),
					appLogo);
			}
			*currentImage = std::move(canvas);
			preview->update();
		};

		preview->paintRequest() | rpl::on_next([=] {
			auto p = Painter(preview);
			auto hq = PainterHighQualityEnabler(p);
			const auto side = std::min(preview->width(), 240);
			const auto target = QRect(
				(preview->width() - side) / 2,
				(preview->height() - side) / 2,
				side,
				side);
			p.setPen(Qt::NoPen);
			p.setBrush(st::windowBgOver);
			p.drawRoundedRect(target, 12, 12);
			if (!currentImage->isNull()) {
				const auto scaled = currentImage->scaled(
					target.size() * style::DevicePixelRatio(),
					Qt::KeepAspectRatio,
					Qt::SmoothTransformation);
				p.drawImage(
					QRect(
						target.x() + (target.width() - scaled.width() / style::DevicePixelRatio()) / 2,
						target.y() + (target.height() - scaled.height() / style::DevicePixelRatio()) / 2,
						scaled.width() / style::DevicePixelRatio(),
						scaled.height() / style::DevicePixelRatio()),
					scaled);
			}
		}, preview->lifetime());

		if (advQr) {
			const auto palText = std::make_shared<rpl::variable<QString>>(
				u"QR Palette: Classic"_q);
			const auto palBtn = box->addRow(object_ptr<Ui::SettingsButton>(
				box,
				palText->value(),
				st::settingsButtonNoIcon));
			palBtn->setClickedCallback([=] {
				*paletteIdx = (*paletteIdx + 1) % int(palettes.size());
				*palText = u"QR Palette: "_q + palettes[*paletteIdx].name;
				rebuild();
			});
		}

		field->changes() | rpl::on_next(rebuild, preview->lifetime());
		rebuild();

		box->addButton(tr::lng_mediaview_copy(), [=] {
			if (!currentImage->isNull()) {
				QGuiApplication::clipboard()->setImage(*currentImage);
				controller->showToast(u"QR code copied"_q);
			}
		});
		box->addButton(tr::lng_mediaview_save_as(), [=] {
			if (currentImage->isNull()) {
				return;
			}
			FileDialog::GetWritePath(
				Core::App().getFileDialogParent(),
				tr::lng_save_file(tr::now),
				u"PNG Image (*.png)"_q,
				u"authorgram-qr.png"_q,
				crl::guard(controller, [img = *currentImage, controller](QString &&path) {
					if (!path.isEmpty() && img.save(path, "PNG")) {
						controller->showToast(u"QR code saved"_q);
					}
				}));
		});
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Privacy
