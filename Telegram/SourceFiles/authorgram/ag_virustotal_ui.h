#pragma once

#include "base/basic_types.h"

#include <rpl/producer.h>

class HistoryItem;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::VirusTotal {

[[nodiscard]] bool HasApiKey();
void SetApiKey(const QString &key);
void ShowApiKeyBox(Window::SessionController *controller);
void CheckDocument(
	Window::SessionController *controller,
	not_null<HistoryItem*> item);

} // namespace AuthorGram::VirusTotal

namespace AuthorGram::PrivacyPrefs {

[[nodiscard]] bool ExifScrubEnabled();
void SetExifScrubEnabled(bool enabled);
[[nodiscard]] rpl::producer<bool> ExifScrubValue();
[[nodiscard]] bool PhishingGuardEnabled();
void SetPhishingGuardEnabled(bool enabled);
[[nodiscard]] rpl::producer<bool> PhishingGuardValue();

} // namespace AuthorGram::PrivacyPrefs
