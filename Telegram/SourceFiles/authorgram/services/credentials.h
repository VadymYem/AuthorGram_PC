#pragma once

#include "authorgram/ports/credentials.h"

namespace AuthorGram {

[[nodiscard]] CredentialResult ReadCredential(const QString &account);
[[nodiscard]] CredentialError WriteCredential(
	const QString &account,
	const QByteArray &secret);
[[nodiscard]] CredentialError DeleteCredential(const QString &account);

} // namespace AuthorGram
