#include "authorgram/ag_badge_sync.h"

#include "authorgram/ext_host.h"
#include "base/timer.h"
#include "core/application.h"

#include <crl/crl_on_main.h>
#include <rpl/event_stream.h>

#include <QtCore/QByteArray>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QtCore/QUrl>

#include <array>
#include <atomic>
#include <charconv>
#include <memory>
#include <vector>

namespace AuthorGram::Badges {
namespace {

constexpr auto kRefreshInterval = crl::time(5 * 60 * 1000);
constexpr auto kMaxBodyBytes = 512 * 1024;
constexpr auto kRequestTimeoutMs = 15000;

struct SyncState {
	QNetworkAccessManager manager;
	base::Timer timer;
	rpl::event_stream<> updates;
	bool started = false;
};

SyncState &State() {
	static SyncState state;
	return state;
}

[[nodiscard]] std::vector<int64_t> ParseIdList(const QByteArray &raw) {
	auto out = std::vector<int64_t>();
	if (raw.isEmpty() || raw.size() > kMaxBodyBytes) {
		return out;
	}
	const char *p = raw.constData();
	const char *end = p + raw.size();
	while (p < end && out.size() < 16384) {
		while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ',')) {
			++p;
		}
		if (p >= end) {
			break;
		}
		if (*p == '#') {
			while (p < end && *p != '\n') {
				++p;
			}
			continue;
		}
		const char *tokStart = p;
		while (p < end && *p != '\r' && *p != '\n' && *p != ' ' && *p != '\t' && *p != ',') {
			++p;
		}
		int64_t value = 0;
		const auto [ptr, ec] = std::from_chars(tokStart, p, value);
		if (ec == std::errc() && ptr == p && value != 0) {
			out.push_back(value);
		}
	}
	return out;
}

struct FetchBatch {
	std::array<std::vector<int64_t>, 5> lists;
	std::array<bool, 5> ok{};
	std::atomic<int> remaining{ 0 };
};

void FetchBatchOnce() {
	auto batch = std::make_shared<FetchBatch>();
	auto endpoints = std::array<std::optional<std::string>, 5>();
	auto count = 0;
	for (int kind = 0; kind != 5; ++kind) {
		endpoints[kind] = Ext::ResolveBadgeEndpoint(kind);
		if (endpoints[kind] && !endpoints[kind]->empty()) {
			++count;
		}
	}
	if (count == 0) {
		return;
	}
	batch->remaining.store(count);
	auto &state = State();
	for (int kind = 0; kind != 5; ++kind) {
		if (!endpoints[kind] || endpoints[kind]->empty()) {
			continue;
		}
		const auto url = QUrl(QString::fromUtf8(
			endpoints[kind]->data(),
			int(endpoints[kind]->size())));
		if (!url.isValid() || url.scheme() != u"https"_q) {
			if (batch->remaining.fetch_sub(1) == 1) {
				crl::on_main([batch] {});
			}
			continue;
		}
		auto req = QNetworkRequest(url);
		req.setTransferTimeout(kRequestTimeoutMs);
		req.setAttribute(
			QNetworkRequest::RedirectPolicyAttribute,
			QNetworkRequest::NoLessSafeRedirectPolicy);
		const auto reply = state.manager.get(req);
		QObject::connect(reply, &QNetworkReply::finished, reply, [reply, batch, kind] {
			if (reply->error() == QNetworkReply::NoError) {
				const auto status = reply->attribute(
					QNetworkRequest::HttpStatusCodeAttribute).toInt();
				if (status >= 200 && status < 300) {
					batch->lists[kind] = ParseIdList(reply->read(kMaxBodyBytes + 1));
					batch->ok[kind] = true;
				}
			}
			reply->deleteLater();
			if (batch->remaining.fetch_sub(1) == 1) {
				crl::on_main([batch] {
					if (batch->ok[0] || batch->ok[1] || batch->ok[2]
						|| batch->ok[3] || batch->ok[4]) {
						Ext::UpdateBadgesFromLists(
							batch->lists[0],
							batch->lists[1],
							batch->lists[2],
							batch->lists[3],
							batch->lists[4]);
						FireUpdates();
					}
				});
			}
		});
	}
}

} // namespace

void Start() {
	auto &state = State();
	if (state.started) {
		return;
	}
	state.started = true;
	state.timer.setCallback([] { RefreshNow(); });
	state.timer.callEach(kRefreshInterval);
	crl::on_main([] {
		FetchBatchOnce();
	});
}

void RefreshNow() {
	FetchBatchOnce();
}

rpl::producer<> Updates() {
	return State().updates.events();
}

void FireUpdates() {
	State().updates.fire({});
}

} // namespace AuthorGram::Badges
