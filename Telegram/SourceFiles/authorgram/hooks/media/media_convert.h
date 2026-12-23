#pragma once

#include <QtCore/QString>
#include <gsl/pointers>

#include <memory>

class PeerData;
struct FullReplyTo;

namespace Api {
struct SendOptions;
} // namespace Api

namespace ChatHelpers {
class Show;
} // namespace ChatHelpers

namespace AuthorGram::Hooks {

[[nodiscard]] bool AlwaysSendHdPhotos();
void SetAlwaysSendHdPhotos(bool enabled);

[[nodiscard]] bool IsConvertibleAudioOrVideoPath(const QString &path);

void SendAsRoundVideo(
	std::shared_ptr<ChatHelpers::Show> show,
	gsl::not_null<PeerData*> peer,
	const QString &path,
	const Api::SendOptions &options,
	const FullReplyTo &replyTo);

void SendAsVoiceMessage(
	std::shared_ptr<ChatHelpers::Show> show,
	gsl::not_null<PeerData*> peer,
	const QString &path,
	const Api::SendOptions &options,
	const FullReplyTo &replyTo);

} // namespace AuthorGram::Hooks
