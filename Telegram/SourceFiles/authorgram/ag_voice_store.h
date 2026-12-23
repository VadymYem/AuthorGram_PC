#pragma once

#include "authorgram/ag_voice_providers.h"
#include "authorgram/ext_host.h"
#include "base/basic_types.h"

#include <rpl/producer.h>

#include <QtCore/QByteArray>
#include <QtCore/QPointer>
#include <QtCore/QString>

#include <optional>

class QNetworkReply;

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::VoiceStore {

[[nodiscard]] AuthorGram::Voice::VoiceConfig Load();
void Save(const AuthorGram::Voice::VoiceConfig &cfg);
void ApplyFromImport(const AuthorGram::Ext::ImportedSettings &imported);
[[nodiscard]] bool HasConfiguredProvider();
[[nodiscard]] QString ActiveProviderLabel();
[[nodiscard]] rpl::producer<> Changes();

QPointer<QNetworkReply> TranscribeAudio(
	const QByteArray &bytes,
	const QString &mimeType,
	Fn<void(std::optional<QString> text, QString error)> done);

void ShowVoiceConfigBox(Window::SessionController *controller);

} // namespace AuthorGram::VoiceStore
