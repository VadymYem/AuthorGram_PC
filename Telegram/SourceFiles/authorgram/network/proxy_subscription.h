#pragma once

#include <QtCore/QStringList>

namespace AuthorGram::Network {

inline constexpr auto kSubscriptionLinksLimit = 200;
inline constexpr auto kSubscriptionMaximumSize = 1024 * 1024;

[[nodiscard]] QStringList ExtractProxyLinks(const QString &body);

} // namespace AuthorGram::Network
