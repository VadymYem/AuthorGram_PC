#pragma once

namespace Dialogs::TopBarSuggestions {
enum class Priority : int;
} // namespace Dialogs::TopBarSuggestions

namespace AuthorGram::Chats {

[[nodiscard]] bool HideSponsoredMessages();
[[nodiscard]] bool HideProxySponsor();
[[nodiscard]] bool HideSuggestion(Dialogs::TopBarSuggestions::Priority priority);

} // namespace AuthorGram::Chats
