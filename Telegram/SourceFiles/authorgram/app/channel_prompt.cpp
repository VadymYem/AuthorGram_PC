#include "authorgram/app/channel_prompt.h"

#include "apiwrap.h"
#include "base/call_delayed.h"
#include "data/data_channel.h"
#include "data/data_session.h"
#include "lang/lang_instance.h"
#include "main/main_session.h"
#include "settings.h"
#include "ui/boxes/confirm_box.h"
#include "window/window_session_controller.h"

#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

#include <set>

namespace AuthorGram::App {
namespace {

constexpr auto kChannelUsername = "authorgram_apk";
constexpr auto kIntervalSecs = qint64(30) * 24 * 60 * 60;
constexpr auto kStartupDelayMs = 4500;

[[nodiscard]] QString StatePath() {
	return cWorkingDir() + u"tdata/authorgram/channel_prompt.json"_q;
}

[[nodiscard]] QJsonObject LoadState() {
	QFile f(StatePath());
	if (!f.open(QIODevice::ReadOnly)) {
		return {};
	}
	return QJsonDocument::fromJson(f.read(64 * 1024)).object();
}

void SaveState(const QJsonObject &obj) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QFile f(StatePath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

[[nodiscard]] bool IsIntervalElapsed(qint64 userId) {
	if (userId <= 0) {
		return false;
	}
	const auto obj = LoadState();
	const auto last = obj.value(QString::number(userId)).toInteger(0);
	const auto now = QDateTime::currentSecsSinceEpoch();
	return (now - last) >= kIntervalSecs;
}

void MarkCheckedNow(qint64 userId) {
	if (userId <= 0) {
		return;
	}
	auto obj = LoadState();
	obj.insert(QString::number(userId), QDateTime::currentSecsSinceEpoch());
	SaveState(obj);
}

[[nodiscard]] std::set<qint64> &InFlightAccounts() {
	static std::set<qint64> set;
	return set;
}

void ShowChannelSubscribePrompt(
		gsl::not_null<Window::SessionController*> controller,
		not_null<ChannelData*> channel) {
	const auto lang = Lang::GetInstance().id();
	QString body;
	QString confirm;
	QString cancel;
	QString toast;
	if (lang.startsWith(u"uk"_q)) {
		body = u"Офіційний канал AuthorGram (@authorgram_apk)\n\n"
			"Підпишіться на @authorgram_apk, щоб отримувати новини, описи "
			"оновлень та важливі оголошення. Ви можете відхилити — ми не "
			"нагадуватимемо частіше ніж раз на місяць."_q;
		confirm = u"Підписатися"_q;
		cancel = u"Пізніше"_q;
		toast = u"Ви підписалися на @authorgram_apk"_q;
	} else if (lang.startsWith(u"ru"_q)) {
		body = u"Официальный канал AuthorGram (@authorgram_apk)\n\n"
			"Подпишитесь на @authorgram_apk, чтобы получать новости, списки "
			"изменений и важные объявления. Вы можете отказаться — "
			"напоминание появляется не чаще раза в месяц."_q;
		confirm = u"Подписаться"_q;
		cancel = u"Позже"_q;
		toast = u"Вы подписались на @authorgram_apk"_q;
	} else {
		body = u"Official AuthorGram Channel (@authorgram_apk)\n\n"
			"Subscribe to @authorgram_apk for release notes, updates, and "
			"announcements. You can dismiss this — we only ask at most "
			"once a month."_q;
		confirm = u"Subscribe"_q;
		cancel = u"Not now"_q;
		toast = u"Subscribed to @authorgram_apk"_q;
	}
	const auto weak = base::make_weak(controller);
	controller->show(Ui::MakeConfirmBox({
		.text = rpl::single(body),
		.confirmed = [=](Fn<void()> close) {
			if (const auto strong = weak.get()) {
				strong->session().api().joinChannel(channel);
				strong->showToast(toast);
			}
			close();
		},
		.confirmText = rpl::single(confirm),
		.cancelText = rpl::single(cancel),
	}));
}

} // namespace

void ScheduleChannelPrompt(
		gsl::not_null<Window::SessionController*> controller) {
	const auto userId = qint64(controller->session().userId().bare);
	if (userId <= 0 || !IsIntervalElapsed(userId)) {
		return;
	}
	if (!InFlightAccounts().insert(userId).second) {
		return;
	}
	const auto weak = base::make_weak(controller);
	base::call_delayed(kStartupDelayMs, controller, [=] {
		const auto strong = weak.get();
		if (!strong) {
			InFlightAccounts().erase(userId);
			return;
		}
		if (!IsIntervalElapsed(userId)) {
			InFlightAccounts().erase(userId);
			return;
		}
		const auto session = &strong->session();
		session->api().request(MTPcontacts_ResolveUsername(
			MTP_flags(0),
			MTP_string(u""_q + kChannelUsername),
			MTP_string(QString())
		)).done([=](const MTPcontacts_ResolvedPeer &result) {
			InFlightAccounts().erase(userId);
			const auto strongCtrl = weak.get();
			if (!strongCtrl) {
				return;
			}
			const auto &data = result.data();
			session->data().processUsers(data.vusers());
			session->data().processChats(data.vchats());
			if (data.vpeer().type() != mtpc_peerChannel) {
				return;
			}
			const auto channelId = ChannelId(
				data.vpeer().c_peerChannel().vchannel_id().v);
			const auto channel = session->data().channelLoaded(channelId);
			if (!channel) {
				return;
			}
			if (channel->amIn()) {
				MarkCheckedNow(userId);
				return;
			}
			if (!IsIntervalElapsed(userId)) {
				return;
			}
			MarkCheckedNow(userId);
			ShowChannelSubscribePrompt(strongCtrl, channel);
		}).fail([=] {
			InFlightAccounts().erase(userId);
		}).send();
	});
}

} // namespace AuthorGram::App
