#include "authorgram/ext_host.h"

#include <algorithm>
#include <cctype>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace AuthorGram::Ext {
namespace {

struct PublicBadgeStore {
    std::mutex mu;
    std::set<int64_t> authors;
    std::set<int64_t> love;
    std::set<int64_t> support;
    std::set<int64_t> supportPro;
    std::set<int64_t> ban;
};

PublicBadgeStore &Badges() {
    static PublicBadgeStore store;
    return store;
}

std::string ToLowerAscii(std::string s) {
    for (auto &ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

std::vector<int64_t> NormalizePeerCandidates(int64_t rawId) {
    std::vector<int64_t> out;
    if (rawId == 0) {
        return out;
    }
    out.push_back(rawId);
    constexpr int64_t kChannelPrefix = -1000000000000LL;
    if (rawId < kChannelPrefix) {
        const int64_t bare = -(rawId - kChannelPrefix);
        if (bare > 0) {
            out.push_back(bare);
            out.push_back(-bare);
        }
    } else if (rawId > 0) {
        out.push_back(-rawId);
        out.push_back(kChannelPrefix - rawId);
    } else {
        const int64_t bare = -rawId;
        out.push_back(bare);
        out.push_back(kChannelPrefix - bare);
    }
    return out;
}

// Minimal permissive flat JSON value extraction for free public settings in open builds.
std::optional<std::string> ExtractJsonString(const std::string &json, const std::string &key) {
    const std::string pat = "\"" + key + "\"";
    size_t pos = json.find(pat);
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

std::optional<bool> ExtractJsonBool(const std::string &json, const std::string &key) {
    const std::string pat = "\"" + key + "\"";
    size_t pos = json.find(pat);
    if (pos == std::string::npos) return std::nullopt;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos) return std::nullopt;
    ++pos;
    while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) ++pos;
    if (json.compare(pos, 4, "true") == 0) return true;
    if (json.compare(pos, 5, "false") == 0) return false;
    return std::nullopt;
}

std::optional<int> ExtractJsonInt(const std::string &json, const std::string &key) {
    const std::string pat = "\"" + key + "\"";
    size_t pos = json.find(pat);
    if (pos == std::string::npos) return std::nullopt;
    pos = json.find(':', pos + pat.size());
    if (pos == std::string::npos) return std::nullopt;
    ++pos;
    while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) ++pos;
    bool neg = false;
    if (pos < json.size() && json[pos] == '-') { neg = true; ++pos; }
    if (pos >= json.size() || !std::isdigit(static_cast<unsigned char>(json[pos]))) return std::nullopt;
    int64_t val = 0;
    while (pos < json.size() && std::isdigit(static_cast<unsigned char>(json[pos]))) {
        val = val * 10 + (json[pos++] - '0');
    }
    return static_cast<int>(neg ? -val : val);
}

} // namespace

void Initialize(const std::string &) {
}

bool IsExtensionLoaded() {
    return false;
}

bool CheckIntegrity() {
    return true;
}

bool CanUseCapability(int64_t, Capability cap) {
    return cap == Capability::BasicQr || cap == Capability::ChannelFeed;
}

bool CanUseSpy(int64_t) {
    return false;
}

bool IsSpyDisabledForPeer(int64_t) {
    return true;
}

BadgeType GetDisplayBadge(int64_t peerId) {
    const auto candidates = NormalizePeerCandidates(peerId);
    auto &b = Badges();
    std::lock_guard<std::mutex> lock(b.mu);
    for (int64_t c : candidates) if (b.authors.count(c)) return BadgeType::Author;
    for (int64_t c : candidates) if (b.love.count(c)) return BadgeType::Love;
    for (int64_t c : candidates) if (b.supportPro.count(c)) return BadgeType::SupportPro;
    for (int64_t c : candidates) if (b.support.count(c)) return BadgeType::Support;
    return BadgeType::None;
}

bool IsUserBanned(int64_t userId) {
    auto &b = Badges();
    std::lock_guard<std::mutex> lock(b.mu);
    return b.ban.count(userId) > 0;
}

std::optional<std::string> ResolveBadgeEndpoint(int) {
    return std::nullopt;
}

void UpdateBadgesFromLists(
        const std::vector<int64_t> &authors,
        const std::vector<int64_t> &love,
        const std::vector<int64_t> &support,
        const std::vector<int64_t> &supportPro,
        const std::vector<int64_t> &ban) {
    auto &b = Badges();
    std::lock_guard<std::mutex> lock(b.mu);
    b.authors.clear(); b.authors.insert(authors.begin(), authors.end());
    b.love.clear(); b.love.insert(love.begin(), love.end());
    b.support.clear(); b.support.insert(support.begin(), support.end());
    b.supportPro.clear(); b.supportPro.insert(supportPro.begin(), supportPro.end());
    b.ban.clear(); b.ban.insert(ban.begin(), ban.end());
}

bool IsChatEncrypted(int64_t, int64_t) {
    return false;
}

bool IsChatFileEncryptionEnabled(int64_t, int64_t) {
    return false;
}

bool SetChatEncryptionKey(int64_t, int64_t, int64_t, const std::string &, bool) {
    return false;
}

void SetChatEncryptionEnabled(int64_t, int64_t, bool, bool) {
}

void RemoveChatEncryptionKey(int64_t, int64_t) {
}

bool HasSavedChatKey(int64_t) {
    return false;
}

bool HasSavedChatKeyForUser(int64_t, int64_t) {
    return false;
}

std::optional<std::string> EncryptOutgoingText(int64_t, int64_t, const std::string &) {
    return std::nullopt;
}

std::optional<std::string> DecryptIncomingText(int64_t, int64_t, const std::string &) {
    return std::nullopt;
}

std::vector<std::string> SplitPlaintextForWire(const std::string &plainUtf8, size_t) {
    return { plainUtf8 };
}

bool IsEncryptedMessageMarker(const std::string &) {
    return false;
}

bool IsAgencFileName(const std::string &fileNameUtf8) {
    const auto lower = ToLowerAscii(fileNameUtf8);
    return lower.size() >= 6
        && lower.compare(lower.size() - 6, 6, ".agenc") == 0;
}

std::optional<std::vector<uint8_t>> EncryptFileForDialog(
        int64_t,
        int64_t,
        const std::vector<uint8_t> &,
        const FileMediaMeta &) {
    return std::nullopt;
}

std::optional<std::vector<uint8_t>> DecryptFileForDialog(
        int64_t,
        int64_t,
        const std::vector<uint8_t> &,
        FileMediaMeta *) {
    return std::nullopt;
}

std::string WrapFileCaption(const FileMediaMeta &, const std::string &userCaption) {
    return userCaption;
}

bool UnwrapFileCaption(const std::string &, FileMediaMeta *, std::string *) {
    return false;
}

ForwardDecision DecideSmartForward(int64_t, const ForwardMediaSpec &) {
    return ForwardDecision::NativeForward;
}

bool IsBackupFileName(const std::string &fileNameUtf8) {
    const auto lower = ToLowerAscii(fileNameUtf8);
    auto endsWith = [&](const std::string &suffix) {
        return lower.size() >= suffix.size()
            && lower.compare(lower.size() - suffix.size(), suffix.size(), suffix) == 0;
    };
    return endsWith(".agpack")
        || endsWith(".agepack")
        || endsWith(".authorgram-settings.json")
        || endsWith(".nekox-settings.json")
        || (endsWith(".json") && lower.find("authorgram") != std::string::npos);
}

ImportResult ImportBackupBytes(int64_t, const std::vector<uint8_t> &bytes) {
    ImportResult res;
    if (bytes.empty()) {
        res.error = "Empty backup payload";
        return res;
    }
    if (bytes.size() >= 2 && bytes[0] == 0x50 && bytes[1] == 0x4B) {
        res.error = "Sealed archive backups require official AuthorGram+ build";
        return res;
    }
    const std::string json(bytes.begin(), bytes.end());
    if (json.find('{') == std::string::npos) {
        res.error = "Invalid JSON backup format";
        return res;
    }
    res.format = "android-json";
    auto &st = res.settings;

    if (const auto tp = ExtractJsonInt(json, "TranscribeProvider")) {
        if (*tp >= 0 && *tp <= 5) { st.transcribeProvider = *tp; ++res.imported; }
    }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderCfAccountID")) { st.cfAccountId = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderCfApiToken")) { st.cfApiToken = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderGeminiApiKey")) { st.geminiApiKey = *v; ++res.imported; }
    else if (const auto v2 = ExtractJsonString(json, "LlmProviderGeminiKey")) { st.geminiApiKey = *v2; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "LlmProviderGeminiModel")) { st.geminiModel = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderOpenAiApiBase")) { st.openAiBase = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderOpenAiApiKey")) { st.openAiKey = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TranscribeProviderOpenAiModel")) { st.openAiSttModel = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "DeepLTranslateKey")) { st.deepLKey = *v; ++res.imported; }
    if (const auto v = ExtractJsonString(json, "TransToLang")) { st.targetLang = *v; ++res.imported; }

    if (const auto b = ExtractJsonBool(json, "WidePostsInChannels")) { st.wideChannels = *b; ++res.imported; }
    if (const auto b = ExtractJsonBool(json, "HideStoriesFromHeader")) { st.hideStories = *b; ++res.imported; }
    if (const auto b = ExtractJsonBool(json, "HidePhone")) { st.hidePhone = *b; ++res.imported; }
    if (const auto b = ExtractJsonBool(json, "telegramXMode")) { st.telegramXMode = *b; ++res.imported; }
    if (const auto fs = ExtractJsonInt(json, "fontSize")) {
        if (*fs >= 12 && *fs <= 26) { st.fontSize = *fs; ++res.imported; }
    }
    if (const auto b = ExtractJsonBool(json, "hideComments")) { st.hideChannelComments = *b; ++res.imported; }

    res.ok = res.imported > 0;
    if (!res.ok) {
        res.error = "No compatible free settings found";
    }
    return res;
}

std::string CleanTrackingUrl(int64_t, const std::string &urlUtf8) {
    return urlUtf8;
}

bool IsSuspiciousPhishingUrl(int64_t, const std::string &, std::string *) {
    return false;
}

std::vector<uint8_t> ScrubImageExif(int64_t, const std::vector<uint8_t> &jpegBytes) {
    return jpegBytes;
}

std::string EncodeVirusTotalUrlId(const std::string &) {
    return {};
}

} // namespace AuthorGram::Ext
