#include "authorgram/network/dc_status.h"

#include "base/timer.h"
#include "base/weak_ptr.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "mtproto/connection_abstract.h"
#include "mtproto/facade.h"
#include "mtproto/mtproto_dc_options.h"
#include "mtproto/mtproto_proxy_data.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_widgets.h"

#include <QtCore/QDateTime>
#include <QtGui/QPainterPath>

#include <algorithm>
#include <array>

namespace AuthorGram::Network {
namespace {

constexpr auto kDcCount = 5;
constexpr auto kCheckTimeout = crl::time(10000);
constexpr auto kAutoRefreshInterval = crl::time(8000);

using Connection = MTP::details::AbstractConnection;
using Variants = MTP::DcOptions::Variants;
using Report = Fn<void(int index, std::optional<int> ping)>;

class Probe final : public base::has_weak_ptr {
public:
	Probe(
		not_null<MTP::Instance*> mtp,
		const MTP::ProxyData &proxy,
		Report report);

	void recheckOne(int index);

private:
	void start(int index);
	void finish(int index, std::optional<int> ping);

	const not_null<MTP::Instance*> _mtp;
	const MTP::ProxyData _proxy;
	const Report _report;
	std::array<MTP::details::ConnectionPointer, kDcCount> _connections;
	std::array<bool, kDcCount> _finished = {};
	base::Timer _timeout;

};

Probe::Probe(
	not_null<MTP::Instance*> mtp,
	const MTP::ProxyData &proxy,
	Report report)
: _mtp(mtp)
, _proxy(proxy)
, _report(std::move(report))
, _timeout([=] {
	for (auto index = 0; index != kDcCount; ++index) {
		finish(index, std::nullopt);
	}
}) {
	_timeout.callOnce(kCheckTimeout);
	for (auto index = 0; index != kDcCount; ++index) {
		start(index);
	}
}

void Probe::recheckOne(int index) {
	if (index < 0 || index >= kDcCount) {
		return;
	}
	_finished[index] = false;
	_connections[index] = nullptr;
	_timeout.callOnce(kCheckTimeout);
	start(index);
}

void Probe::start(int index) {
	const auto dcId = MTP::DcId(index + 1);
	const auto protocol = (_proxy.type == MTP::ProxyData::Type::Http)
		? Variants::Http
		: Variants::Tcp;
	const auto connect = [&](
			const QString &host,
			int port,
			const bytes::vector &secret) {
		auto &connection = _connections[index];
		connection = Connection::Create(
			_mtp,
			protocol,
			QThread::currentThread(),
			secret,
			_proxy);
		const auto raw = connection.get();
		const auto weak = base::make_weak(this);
		raw->connect(raw, &Connection::connected, [=] {
			if (const auto strong = weak.get()) {
				strong->finish(index, int(raw->pingTime()));
			}
		});
		const auto failed = [=] {
			if (const auto strong = weak.get()) {
				strong->finish(index, std::nullopt);
			}
		};
		raw->connect(raw, &Connection::disconnected, failed);
		raw->connect(raw, &Connection::error, failed);
		raw->connectToServer(host, port, secret, dcId);
	};
	if (_proxy.type == MTP::ProxyData::Type::Mtproto) {
		connect(_proxy.host, _proxy.port, _proxy.secretFromMtprotoPassword());
		return;
	}
	const auto options = _mtp->dcOptions().lookup(
		dcId,
		MTP::DcType::Regular,
		true);
	const auto &list = options.data[Variants::IPv4][protocol];
	if (list.empty()) {
		finish(index, std::nullopt);
		return;
	}
	const auto &endpoint = list.front();
	connect(
		QString::fromStdString(endpoint.ip),
		endpoint.port,
		endpoint.secret);
}

void Probe::finish(int index, std::optional<int> ping) {
	if (_finished[index]) {
		return;
	}
	_finished[index] = true;
	_connections[index] = nullptr;
	_report(index, ping);
}

[[nodiscard]] QString City(int index) {
	switch (index) {
	case 0:
	case 2: return tr::lng_authorgram_dc_miami(tr::now);
	case 1:
	case 3: return tr::lng_authorgram_dc_amsterdam(tr::now);
	}
	return tr::lng_authorgram_dc_singapore(tr::now);
}

[[nodiscard]] QString StatusText(std::optional<int> ping) {
	return ping
		? tr::lng_proxy_available(tr::now, lt_ping, QString::number(*ping))
		: tr::lng_proxy_unavailable(tr::now);
}

[[nodiscard]] QColor StatusColor(bool checking, std::optional<int> ping) {
	if (checking) {
		return QColor(140, 150, 165);
	} else if (!ping) {
		return QColor(229, 72, 77);
	} else if (*ping < 150) {
		return QColor(48, 164, 108);
	} else if (*ping < 350) {
		return QColor(245, 166, 35);
	}
	return QColor(229, 72, 77);
}

[[nodiscard]] MTP::ProxyData MeasuredProxy() {
	const auto &settings = Core::App().settings().proxy();
	const auto selected = settings.selected();
	return (settings.isEnabled()
		&& selected
		&& selected.type != MTP::ProxyData::Type::Web)
		? selected
		: MTP::ProxyData();
}

void DatacenterBox(
		not_null<Ui::GenericBox*> box,
		not_null<MTP::Instance*> mtp) {
	struct DcReading {
		bool checking = true;
		std::optional<int> ping;
	};
	struct State {
		std::array<rpl::variable<DcReading>, kDcCount> readings;
		rpl::variable<QString> lastChecked;
		std::unique_ptr<Probe> probe;
		std::unique_ptr<base::Timer> autoTimer;
	};
	const auto state = box->lifetime().make_state<State>();
	const auto proxy = MeasuredProxy();
	box->setWidth(st::boxWideWidth);
	box->setTitle(tr::lng_authorgram_dc_status());
	box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		proxy
			? tr::lng_authorgram_dc_via_proxy(
				tr::now,
				lt_proxy,
				proxy.host + u':' + QString::number(proxy.port))
			: tr::lng_authorgram_dc_via_direct(tr::now),
		st::boxDividerLabel));
	box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		state->lastChecked.value(),
		st::boxDividerLabel));
	Ui::AddSkip(box->verticalLayout(), 6);

	const auto updateTimestamp = [=] {
		state->lastChecked = tr::lng_authorgram_dc_last_checked(
			tr::now,
			lt_time,
			QDateTime::currentDateTime().toString(u"HH:mm:ss"_q));
	};

	const auto recheckOne = [=](int index) {
		if (!state->probe) {
			return;
		}
		state->readings[index] = DcReading{ .checking = true };
		state->probe->recheckOne(index);
	};

	const auto main = mtp->mainDcId();
	for (auto index = 0; index != kDcCount; ++index) {
		auto name = u"DC%1 · %2"_q.arg(index + 1).arg(City(index));
		if (main == index + 1) {
			name += u" · "_q + tr::lng_authorgram_dc_this_account(tr::now);
		}
		const auto row = box->addRow(
			object_ptr<Ui::AbstractButton>(box),
			QMargins(st::boxRowPadding.left(), 3, st::boxRowPadding.right(), 3));
		row->setClickedCallback([=] { recheckOne(index); });
		row->setCursor(style::cur_pointer);
		row->resize(row->width(), 48);
		const auto currentReading = std::make_shared<DcReading>();
		row->paintRequest() | rpl::on_next([=] {
			auto p = Painter(row);
			auto hq = PainterHighQualityEnabler(p);
			const auto w = row->width();
			const auto h = row->height();
			if (w <= 0 || h <= 0) {
				return;
			}
			auto card = QPainterPath();
			card.addRoundedRect(QRectF(0.5, 0.5, w - 1.0, h - 1.0), 10.0, 10.0);
			p.fillPath(card, (main == index + 1) ? st::windowBgOver : st::boxDividerBg);
			p.setPen(QPen(st::shadowFg->c, 1.0));
			p.drawPath(card);

			const auto dotColor = StatusColor(currentReading->checking, currentReading->ping);
			p.setPen(Qt::NoPen);
			p.setBrush(dotColor);
			p.drawEllipse(QPointF(16.0, h / 2.0), 5.0, 5.0);

			p.setFont(st::semiboldFont);
			p.setPen(st::windowFg);
			p.drawText(
				QRect(30, 6, std::max(60, w - 42), 18),
				Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
				p.fontMetrics().elidedText(name, Qt::ElideRight, std::max(60, w - 42)));

			const auto status = currentReading->checking
				? tr::lng_proxy_checking(tr::now)
				: StatusText(currentReading->ping);
			p.setFont(st::normalFont);
			p.setPen(currentReading->checking ? st::windowSubTextFg->c : dotColor);
			p.drawText(
				QRect(30, 24, std::max(60, w - 42), 18),
				Qt::AlignVCenter | Qt::AlignLeft | Qt::TextSingleLine,
				status);
		}, row->lifetime());
		state->readings[index].value() | rpl::on_next([=](const DcReading &r) {
			*currentReading = r;
			row->update();
		}, row->lifetime());
	}

	Ui::AddSkip(box->verticalLayout(), 6);
	const auto autoCheck = box->addRow(object_ptr<Ui::Checkbox>(
		box,
		tr::lng_authorgram_dc_auto_refresh(tr::now),
		false,
		st::defaultBoxCheckbox));

	const auto check = [=] {
		for (auto &reading : state->readings) {
			reading = DcReading{ .checking = true };
		}
		updateTimestamp();
		state->probe = std::make_unique<Probe>(mtp, proxy, crl::guard(box, [=](
				int index,
				std::optional<int> ping) {
			state->readings[index] = DcReading{ .checking = false, .ping = ping };
		}));
	};
	state->autoTimer = std::make_unique<base::Timer>(check);
	autoCheck->checkedChanges() | rpl::on_next([=](bool enabled) {
		if (enabled) {
			state->autoTimer->callEach(kAutoRefreshInterval);
		} else {
			state->autoTimer->cancel();
		}
	}, autoCheck->lifetime());

	check();
	box->addButton(tr::lng_authorgram_dc_recheck(), check);
	box->addButton(tr::lng_close(), [=] { box->closeBox(); });
}

} // namespace

void ShowDatacenterStatus(
		gsl::not_null<Window::SessionController*> controller) {
	const auto mtp = &controller->session().mtp();
	controller->show(Box(DatacenterBox, mtp));
}

} // namespace AuthorGram::Network
