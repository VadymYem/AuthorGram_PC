#pragma once

namespace AuthorGram {

#ifdef AUTHORGRAM_SYSTEM_PACKAGE
inline constexpr auto kSystemPackage = true;
#else // AUTHORGRAM_SYSTEM_PACKAGE
inline constexpr auto kSystemPackage = false;
#endif // AUTHORGRAM_SYSTEM_PACKAGE

} // namespace AuthorGram
