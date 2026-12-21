#include "authorgram/hooks/interface/reply_colors.h"
#include "authorgram/interface/reply_colors.h"

#include "authorgram/hooks/gen/interface.h"

#include <utility>

namespace AuthorGram {
namespace {

bool Forced = false;

} // namespace

bool Hooks::Interface::UseThemeReplyColors() {
	return Forced || ThemeReplyColors();
}

Interface::ThemeReplyColorsScope::ThemeReplyColorsScope(bool enabled)
: _was(std::exchange(Forced, Forced || enabled)) {
}

Interface::ThemeReplyColorsScope::~ThemeReplyColorsScope() {
	Forced = _was;
}

} // namespace AuthorGram
