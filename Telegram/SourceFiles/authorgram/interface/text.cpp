#include "authorgram/hooks/interface/text.h"

#include "authorgram/interface/options.h"

namespace AuthorGram::Interface {
namespace {

bool &HalfwidthEnabled() {
	static auto enabled = false;
	return enabled;
}

} // namespace

QString UiText(QString value) {
	return HalfwidthEnabled()
		? HalfwidthPunctuation(std::move(value))
		: value;
}

void StartUiText() {
	HalfwidthEnabled() = ForDevice().Get(kHalfwidthUiPunctuation);
}

} // namespace AuthorGram::Interface
