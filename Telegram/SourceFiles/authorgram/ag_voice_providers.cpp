#include "authorgram/ag_voice_providers.h"

#include <algorithm>
#include <cctype>

namespace AuthorGram::Voice {
namespace {

constexpr const char *kVoicePrompt =
    "Transcribe all speech from this audio accurately and completely in its original language. "
    "Preserve punctuation and paragraphs. Return only the transcript, without headers, summaries or translation.";

std::string EncodeBase64(const std::vector<uint8_t> &in) {
    static constexpr char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((in.size() + 2) / 3) * 4);
    for (size_t i = 0; i < in.size(); i += 3) {
        uint32_t v = static_cast<uint32_t>(in[i]) << 16;
        if (i + 1 < in.size()) v |= static_cast<uint32_t>(in[i + 1]) << 8;
        if (i + 2 < in.size()) v |= static_cast<uint32_t>(in[i + 2]);
        out.push_back(kTable[(v >> 18) & 0x3F]);
        out.push_back(kTable[(v >> 12) & 0x3F]);
        out.push_back((i + 1 < in.size()) ? kTable[(v >> 6) & 0x3F] : '=');
        out.push_back((i + 2 < in.size()) ? kTable[v & 0x3F] : '=');
    }
    return out;
}

std::string JsonEscape(const std::string &s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char ch : s) {
        switch (ch) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out.push_back(static_cast<char>(ch)); break;
        }
    }
    return out;
}

std::optional<std::string> ExtractJsonField(const std::string &json, const std::string &key, size_t start = 0) {
    const std::string pat = "\"" + key + "\"";
    size_t pos = json.find(pat, start);
    if (pos == std::string::npos) return std::nullopt;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos) return std::nullopt;
    ++pos;
    while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) ++pos;
    if (pos >= json.size() || json[pos] != '"') return std::nullopt;
    ++pos;
    std::string out;
    while (pos < json.size()) {
        const char ch = json[pos++];
        if (ch == '"') return out;
        if (ch == '\\' && pos < json.size()) {
            const char esc = json[pos++];
            switch (esc) {
            case '"': out.push_back('"'); break;
            case '\\': out.push_back('\\'); break;
            case 'n': out.push_back('\n'); break;
            case 'r': out.push_back('\r'); break;
            case 't': out.push_back('\t'); break;
            default: out.push_back(esc); break;
            }
        } else {
            out.push_back(ch);
        }
    }
    return std::nullopt;
}

} // namespace

bool HasAiCredentials(const VoiceConfig &cfg) {
    return (!cfg.cfAccountId.empty() && !cfg.cfApiToken.empty())
        || !cfg.geminiApiKey.empty()
        || !cfg.openAiKey.empty();
}

Provider ResolveEffectiveProvider(const VoiceConfig &cfg) {
    if (cfg.selected != Provider::Auto) return cfg.selected;
    if (!cfg.cfAccountId.empty() && !cfg.cfApiToken.empty()) return Provider::Cloudflare;
    if (!cfg.geminiApiKey.empty()) return Provider::Gemini;
    if (!cfg.openAiKey.empty()) return Provider::OpenAi;
    return Provider::Telegram;
}

bool ShouldUseExternalAi(const VoiceConfig &cfg) {
    if (cfg.selected == Provider::Telegram || cfg.selected == Provider::TelegramLocal) return false;
    if (cfg.selected == Provider::Cloudflare || cfg.selected == Provider::Gemini || cfg.selected == Provider::OpenAi) {
        return true;
    }
    return HasAiCredentials(cfg);
}

std::optional<RequestSpec> BuildRequestSpec(
        const VoiceConfig &cfg,
        const std::vector<uint8_t> &audioBytes,
        const std::string &mimeType) {
    if (audioBytes.empty()) return std::nullopt;
    const auto provider = ResolveEffectiveProvider(cfg);
    const std::string b64 = EncodeBase64(audioBytes);
    const std::string safeMime = mimeType.find('/') != std::string::npos ? mimeType : "audio/ogg";

    if (provider == Provider::Cloudflare) {
        if (cfg.cfAccountId.empty() || cfg.cfApiToken.empty()) return std::nullopt;
        RequestSpec spec;
        spec.effectiveProvider = Provider::Cloudflare;
        spec.url = "https://api.cloudflare.com/client/v4/accounts/" + cfg.cfAccountId
            + "/ai/run/@cf/openai/whisper-large-v3-turbo";
        spec.contentType = "application/json";
        spec.headers.emplace_back("Authorization", "Bearer " + cfg.cfApiToken);
        spec.body = "{\"audio\":\"" + b64 + "\",\"vad_filter\":true}";
        return spec;
    }
    if (provider == Provider::Gemini) {
        if (cfg.geminiApiKey.empty()) return std::nullopt;
        const std::string model = cfg.geminiModel.empty() ? "gemini-2.5-flash" : cfg.geminiModel;
        RequestSpec spec;
        spec.effectiveProvider = Provider::Gemini;
        spec.url = "https://generativelanguage.googleapis.com/v1beta/models/" + model + ":generateContent";
        spec.contentType = "application/json";
        spec.headers.emplace_back("x-goog-api-key", cfg.geminiApiKey);
        spec.body = "{\"contents\":[{\"parts\":[{\"text\":\"" + JsonEscape(kVoicePrompt)
            + "\"},{\"inline_data\":{\"mime_type\":\"" + JsonEscape(safeMime)
            + "\",\"data\":\"" + b64 + "\"}}]}],\"generationConfig\":{\"maxOutputTokens\":32768}}";
        return spec;
    }
    if (provider == Provider::OpenAi) {
        if (cfg.openAiKey.empty()) return std::nullopt;
        std::string base = cfg.openAiBase.empty() ? "https://api.openai.com/v1" : cfg.openAiBase;
        while (!base.empty() && base.back() == '/') base.pop_back();
        const std::string model = cfg.openAiModel.empty() ? "gpt-4o-mini-transcribe" : cfg.openAiModel;
        const std::string audioFmt = safeMime.find("mpeg") != std::string::npos ? "mp3" : "wav";
        RequestSpec spec;
        spec.effectiveProvider = Provider::OpenAi;
        spec.url = base + "/chat/completions";
        spec.contentType = "application/json";
        spec.headers.emplace_back("Authorization", "Bearer " + cfg.openAiKey);
        spec.body = "{\"model\":\"" + JsonEscape(model)
            + "\",\"messages\":[{\"role\":\"user\",\"content\":[{\"type\":\"text\",\"text\":\""
            + JsonEscape(kVoicePrompt)
            + "\"},{\"type\":\"input_audio\",\"input_audio\":{\"data\":\"" + b64
            + "\",\"format\":\"" + audioFmt + "\"}}]}]}";
        return spec;
    }
    return std::nullopt;
}

std::optional<std::string> ParseTranscriptResponse(Provider provider, const std::string &jsonBody) {
    if (jsonBody.empty()) return std::nullopt;
    if (provider == Provider::Cloudflare || provider == Provider::Auto) {
        if (const auto txt = ExtractJsonField(jsonBody, "text")) {
            if (!txt->empty()) return txt;
        }
        if (provider == Provider::Cloudflare) {
            return std::nullopt;
        }
    }
    if (provider == Provider::Gemini || provider == Provider::Auto) {
        const size_t cand = jsonBody.find("\"candidates\"");
        if (cand != std::string::npos) {
            if (const auto txt = ExtractJsonField(jsonBody, "text", cand)) {
                if (!txt->empty()) return txt;
            }
        }
        if (provider == Provider::Gemini) {
            return std::nullopt;
        }
    }
    if (provider == Provider::OpenAi || provider == Provider::Auto) {
        if (const auto txt = ExtractJsonField(jsonBody, "text")) {
            if (!txt->empty()) return txt;
        }
        if (const auto cnt = ExtractJsonField(jsonBody, "content")) {
            if (!cnt->empty()) return cnt;
        }
        return std::nullopt;
    }
    return std::nullopt;
}

} // namespace AuthorGram::Voice
