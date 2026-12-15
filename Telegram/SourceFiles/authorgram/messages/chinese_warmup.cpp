#include "authorgram/messages/chinese_warmup.h"

#include "core/application.h"
#include "authorgram/hooks/messages/reading.h"
#include "authorgram/messages/options.h"

namespace AuthorGram::Messages {
namespace {

class WarmUp final : public QObject {
public:
	explicit WarmUp(QObject *parent) : QObject(parent) {
		ForDevice().Value(
			kReadingChinese
		) | rpl::filter([](int mode) {
			return mode != 0;
		}) | rpl::on_next([](int mode) {
			WarmUpChineseConversion(mode == 2);
		}, _lifetime);
	}

private:
	rpl::lifetime _lifetime;

};

} // namespace

void StartChineseWarmUp() {
	if (ChineseConversionAvailable()) {
		new WarmUp(&Core::App());
	}
}

} // namespace AuthorGram::Messages
