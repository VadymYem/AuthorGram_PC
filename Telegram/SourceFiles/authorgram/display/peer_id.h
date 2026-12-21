#pragma once

#include <gsl/pointers>

#include <QtCore/QString>

class PeerData;

namespace AuthorGram::Display {

[[nodiscard]] QString PeerIdText(gsl::not_null<PeerData*> peer, bool botApi);

} // namespace AuthorGram::Display
