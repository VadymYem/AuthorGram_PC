#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace AuthorGram::Voice {

enum class Provider : int {
    Auto = 0,
    Telegram = 1,
    Cloudflare = 2,
    Gemini = 3,
    OpenAi = 4,
    TelegramLocal = 5,
};

struct VoiceConfig {
    Provider selected = Provider::Auto;
    std::string cfAccountId;
    std::string cfApiToken;
    std::string geminiApiKey;
    std::string geminiModel = "gemini-2.5-flash";
    std::string openAiBase = "https://api.openai.com/v1";
    std::string openAiKey;
    std::string openAiModel = "whisper-1";
    std::string localModelLang;
};

struct RequestSpec {
    Provider effectiveProvider = Provider::Telegram;
    std::string url;
    std::string contentType;
    std::vector<std::pair<std::string, std::string>> headers;
    std::string body;
};

[[nodiscard]] bool HasAiCredentials(const VoiceConfig &cfg);
[[nodiscard]] Provider ResolveEffectiveProvider(const VoiceConfig &cfg);
[[nodiscard]] std::string ProviderDisplayName(const VoiceConfig &cfg);
[[nodiscard]] bool ShouldUseExternalAi(const VoiceConfig &cfg);
[[nodiscard]] std::optional<RequestSpec> BuildRequestSpec(
    const VoiceConfig &cfg,
    const std::vector<uint8_t> &audioBytes,
    const std::string &mimeType);
[[nodiscard]] std::optional<std::string> ParseTranscriptResponse(
    Provider provider,
    const std::string &jsonBody);

} // namespace AuthorGram::Voice
