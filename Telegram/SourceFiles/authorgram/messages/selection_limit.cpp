#include "authorgram/messages/selection_limit.h"

#include "config.h"
#include "authorgram/core/options.h"
#include "authorgram/schema/gen/settings/messages.h"

namespace AuthorGram::Messages {
namespace {

constexpr auto kRaisedSelectionLimit = 1000;

} // namespace

void StartSelectionLimit() {
	if (ForDevice().Get(kRaiseSelectionLimit)) {
		MaxSelectedItems = kRaisedSelectionLimit;
	}
}

} // namespace AuthorGram::Messages
