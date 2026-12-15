#pragma once

#include "authorgram/ag_voice_providers.h"
#include "authorgram/ext_host.h"
#include "base/basic_types.h"

#include <QtCore/QByteArray>
#include <QtCore/QString>

#include <optional>

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::VoiceStore {

[[nodiscard]] AuthorGram::Voice::VoiceConfig Load();
void Save(const AuthorGram::Voice::VoiceConfig &cfg);
void ApplyFromImport(const AuthorGram::Ext::ImportedSettings &imported);
[[nodiscard]] bool HasConfiguredProvider();

void TranscribeAudio(
	const QByteArray &bytes,
	const QString &mimeType,
	Fn<void(std::optional<QString> text, QString error)> done);

void ShowVoiceConfigBox(Window::SessionController *controller);

} // namespace AuthorGram::VoiceStore
