#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace AuthorGram::Ext {

enum class BadgeType : int {
    None = 0,
    Author = 1,
    Love = 2,
    Support = 3,
    SupportPro = 4,
};

enum class Capability : int {
    BasicQr = 0,
    ChannelFeed = 1,
    AdvancedQr = 2,
    AdvancedAudio = 3,
    VirusTotal = 4,
    Encryption = 5,
    AdvancedFilters = 6,
    PrivacyPro = 7,
    Spy = 8,
    ModernGlass = 9,
};

enum class ForwardDecision : int {
    NativeForward = 0,
    ResendTextForDest = 1,
    EncryptForDest = 2,
    DecryptAndSendPlain = 3,
    ReencryptForDest = 4,
};

struct FileMediaMeta {
    std::string fileName;
    std::string mimeType = "application/octet-stream";
    int64_t originalSize = 0;
    std::string mediaKind = "file";
    int width = 0;
    int height = 0;
    double durationSec = 0.0;
    std::string waveformHex;
};

struct ForwardMediaSpec {
    bool isAgenc = false;
    bool hasMedia = false;
    bool sourceIsEncryptedText = false;
    int64_t sourceDialogId = 0;
    int64_t destDialogId = 0;
};

struct ParsedFilterRule {
    std::string pattern;
    bool caseInsensitive = true;
    bool inverted = false;
    bool enabled = true;
};

struct ImportedLocalName {
    int64_t peerId = 0;
    bool isChat = false;
    std::string name;
};

struct ImportedChatKey {
    int64_t dialogId = 0;
    std::string passphrase;
};

struct ImportedSettings {
    std::optional<int> transcribeProvider;
    std::string cfAccountId;
    std::string cfApiToken;
    std::string geminiApiKey;
    std::string geminiModel;
    std::string openAiBase;
    std::string openAiKey;
    std::string openAiModel;
    std::string openAiSttModel;
    std::string deepLKey;
    std::optional<int> translationProvider;
    std::string targetLang;

    std::optional<bool> wideChannels;
    std::optional<bool> hideStories;
    std::optional<bool> confirmLinks;
    std::optional<bool> hidePhone;
    std::optional<bool> telegramXMode;
    std::optional<int> fontSize;
    std::string langCode;
    std::optional<bool> hideChannelComments;
    std::optional<bool> feedIncludeArchived;
    std::vector<int64_t> feedChannels;
    std::string feedCategoriesJson;
    std::string audioPresetJson;
    std::string promptsJson;

    // Optional extension-gated preferences (populated only when active extension authorizes them)
    std::optional<bool> hideSponsored;
    std::optional<bool> saveDeleted;
    std::optional<bool> saveEdits;
    std::optional<bool> suppressTyping;
    std::optional<bool> ghostHideOnline;
    std::optional<bool> ghostHideRead;
    std::optional<bool> ghostHideStories;
    std::optional<bool> scrubExif;
    std::optional<bool> stripTrackers;
    std::optional<bool> phishingGuard;
    std::string vtApiKey;
    std::vector<ParsedFilterRule> filterRules;
    std::vector<ImportedLocalName> localNames;
    std::vector<ImportedChatKey> chatKeys;
};

struct ImportResult {
    bool ok = false;
    int imported = 0;
    int skipped = 0;
    std::string format;
    std::string error;
    ImportedSettings settings;
};

void Initialize(const std::string &appDataDir);
[[nodiscard]] bool IsExtensionLoaded();
[[nodiscard]] bool CheckIntegrity();

[[nodiscard]] bool CanUseCapability(int64_t userId, Capability cap);
[[nodiscard]] bool CanUseSpy(int64_t userId);
[[nodiscard]] bool IsSpyDisabledForPeer(int64_t peerId);

[[nodiscard]] BadgeType GetDisplayBadge(int64_t peerId);
[[nodiscard]] bool IsUserBanned(int64_t userId);
[[nodiscard]] std::optional<std::string> ResolveBadgeEndpoint(int kind);
void UpdateBadgesFromLists(
    const std::vector<int64_t> &authors,
    const std::vector<int64_t> &love,
    const std::vector<int64_t> &support,
    const std::vector<int64_t> &supportPro,
    const std::vector<int64_t> &ban);

[[nodiscard]] bool IsChatEncrypted(int64_t activeUserId, int64_t dialogId);
[[nodiscard]] bool IsChatFileEncryptionEnabled(int64_t activeUserId, int64_t dialogId);
[[nodiscard]] bool SetChatEncryptionKey(
    int64_t activeUserId,
    int64_t ownUserId,
    int64_t dialogId,
    const std::string &passphraseUtf8,
    bool encryptFiles);
void SetChatEncryptionEnabled(int64_t activeUserId, int64_t dialogId, bool enabled, bool encryptFiles);
void RemoveChatEncryptionKey(int64_t activeUserId, int64_t dialogId);
[[nodiscard]] bool HasSavedChatKey(int64_t dialogId);
[[nodiscard]] bool HasSavedChatKeyForUser(int64_t activeUserId, int64_t dialogId);

[[nodiscard]] std::optional<std::string> EncryptOutgoingText(
    int64_t activeUserId,
    int64_t dialogId,
    const std::string &plainUtf8);
[[nodiscard]] std::optional<std::string> DecryptIncomingText(
    int64_t activeUserId,
    int64_t dialogId,
    const std::string &wireUtf8);
[[nodiscard]] std::vector<std::string> SplitPlaintextForWire(
    const std::string &plainUtf8,
    size_t maxWireChars = 4096);
[[nodiscard]] bool IsEncryptedMessageMarker(const std::string &textUtf8);
[[nodiscard]] bool IsAgencFileName(const std::string &fileNameUtf8);
[[nodiscard]] std::optional<std::vector<uint8_t>> EncryptFileForDialog(
    int64_t activeUserId,
    int64_t dialogId,
    const std::vector<uint8_t> &plainBytes,
    const FileMediaMeta &meta);
[[nodiscard]] std::optional<std::vector<uint8_t>> DecryptFileForDialog(
    int64_t activeUserId,
    int64_t dialogId,
    const std::vector<uint8_t> &agf1Bytes,
    FileMediaMeta *metaOut = nullptr);
[[nodiscard]] std::string WrapFileCaption(
    const FileMediaMeta &meta,
    const std::string &userCaption);
[[nodiscard]] bool UnwrapFileCaption(
    const std::string &plainText,
    FileMediaMeta *metaOut = nullptr,
    std::string *userCaptionOut = nullptr);
[[nodiscard]] ForwardDecision DecideSmartForward(int64_t activeUserId, const ForwardMediaSpec &spec);

[[nodiscard]] bool IsBackupFileName(const std::string &fileNameUtf8);
[[nodiscard]] ImportResult ImportBackupBytes(
    int64_t activeUserId,
    const std::vector<uint8_t> &bytes);

[[nodiscard]] std::string CleanTrackingUrl(int64_t activeUserId, const std::string &urlUtf8);
[[nodiscard]] bool IsSuspiciousPhishingUrl(
    int64_t activeUserId,
    const std::string &urlUtf8,
    std::string *reasonOut = nullptr);
[[nodiscard]] std::vector<uint8_t> ScrubImageExif(
    int64_t activeUserId,
    const std::vector<uint8_t> &jpegBytes);
[[nodiscard]] std::string EncodeVirusTotalUrlId(const std::string &urlUtf8);

} // namespace AuthorGram::Ext
