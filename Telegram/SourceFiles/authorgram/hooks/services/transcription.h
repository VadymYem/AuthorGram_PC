#pragma once

#include <QtCore/QString>
#include <gsl/pointers>

#include <memory>

class HistoryItem;

namespace Main {
class Session;
class SessionShow;
} // namespace Main

namespace AuthorGram {

void ShowCustomTranscription(
	std::shared_ptr<Main::SessionShow> show,
	gsl::not_null<HistoryItem*> item,
	bool manage = false);

[[nodiscard]] bool ExternalTranscriptionSelected(
	gsl::not_null<Main::Session*> session);
[[nodiscard]] bool UseLocalAiTranscription();
[[nodiscard]] QString LocalAiModelLanguage();

// Non-null while an external service replaces Telegram transcriptions.
template <typename Entry>
[[nodiscard]] const Entry *TranscriptionOverride(
	gsl::not_null<HistoryItem*> item);

} // namespace AuthorGram
