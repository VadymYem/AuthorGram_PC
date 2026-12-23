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
		if (i + 1 < in.size()) {
			v |= static_cast<uint32_t>(in[i + 1]) << 8;
		}
		if (i + 2 < in.size()) {
			v |= static_cast<uint32_t>(in[i + 2]);
		}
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

void AppendUtf8(std::string &out, uint32_t cp) {
	if (cp <= 0x7F) {
		out.push_back(static_cast<char>(cp));
	} else if (cp <= 0x7FF) {
		out.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
		out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	} else if (cp <= 0xFFFF) {
		out.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
		out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
		out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	} else if (cp <= 0x10FFFF) {
		out.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
		out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
		out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
		out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	}
}

std::optional<uint32_t> ParseHex4(const std::string &json, size_t pos) {
	if (pos + 4 > json.size()) {
		return std::nullopt;
	}
	uint32_t val = 0;
	for (size_t i = 0; i < 4; ++i) {
		const unsigned char c = static_cast<unsigned char>(json[pos + i]);
		val <<= 4;
		if (c >= '0' && c <= '9') {
			val |= static_cast<uint32_t>(c - '0');
		} else if (c >= 'a' && c <= 'f') {
			val |= static_cast<uint32_t>(10 + (c - 'a'));
		} else if (c >= 'A' && c <= 'F') {
			val |= static_cast<uint32_t>(10 + (c - 'A'));
		} else {
			return std::nullopt;
		}
	}
	return val;
}

std::optional<std::string> ReadQuotedString(const std::string &json, size_t start, size_t *endOut = nullptr) {
	if (start >= json.size() || json[start] != '"') {
		return std::nullopt;
	}
	size_t pos = start + 1;
	std::string out;
	while (pos < json.size()) {
		const char ch = json[pos++];
		if (ch == '"') {
			if (endOut) {
				*endOut = pos;
			}
			return out;
		}
		if (ch == '\\' && pos < json.size()) {
			const char esc = json[pos++];
			switch (esc) {
			case '"': out.push_back('"'); break;
			case '\\': out.push_back('\\'); break;
			case '/': out.push_back('/'); break;
			case 'b': out.push_back('\b'); break;
			case 'f': out.push_back('\f'); break;
			case 'n': out.push_back('\n'); break;
			case 'r': out.push_back('\r'); break;
			case 't': out.push_back('\t'); break;
			case 'u': {
				const auto hi = ParseHex4(json, pos);
				if (!hi) {
					return std::nullopt;
				}
				pos += 4;
				uint32_t cp = *hi;
				if (cp >= 0xD800 && cp <= 0xDBFF
					&& pos + 6 <= json.size()
					&& json[pos] == '\\'
					&& json[pos + 1] == 'u') {
					if (const auto lo = ParseHex4(json, pos + 2)) {
						if (*lo >= 0xDC00 && *lo <= 0xDFFF) {
							cp = 0x10000 + (((cp - 0xD800) << 10) | (*lo - 0xDC00));
							pos += 6;
						}
					}
				}
				AppendUtf8(out, cp);
				break;
			}
			default: out.push_back(esc); break;
			}
		} else {
			out.push_back(ch);
		}
	}
	return std::nullopt;
}

std::optional<std::string> ExtractJsonField(
		const std::string &json,
		const std::string &key,
		size_t start = 0,
		size_t *valueEndOut = nullptr) {
	const std::string pat = "\"" + key + "\"";
	size_t search = start;
	while (true) {
		size_t pos = json.find(pat, search);
		if (pos == std::string::npos) {
			return std::nullopt;
		}
		search = pos + pat.size();
		pos = search;
		while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) {
			++pos;
		}
		if (pos >= json.size() || json[pos] != ':') {
			continue;
		}
		++pos;
		while (pos < json.size() && std::isspace(static_cast<unsigned char>(json[pos]))) {
			++pos;
		}
		if (pos >= json.size() || json[pos] != '"') {
			continue;
		}
		return ReadQuotedString(json, pos, valueEndOut);
	}
}

bool ObjectHasThoughtTrue(const std::string &json, size_t aroundPos) {
	const size_t objStart = json.rfind('{', aroundPos);
	const size_t objEnd = json.find('}', aroundPos);
	if (objStart == std::string::npos || objEnd == std::string::npos || objEnd <= objStart) {
		return false;
	}
	const std::string slice = json.substr(objStart, objEnd - objStart + 1);
	const size_t tPos = slice.find("\"thought\"");
	if (tPos == std::string::npos) {
		return false;
	}
	size_t colon = slice.find(':', tPos + 9);
	if (colon == std::string::npos) {
		return false;
	}
	++colon;
	while (colon < slice.size() && std::isspace(static_cast<unsigned char>(slice[colon]))) {
		++colon;
	}
	return slice.compare(colon, 4, "true") == 0;
}

std::optional<std::string> ExtractGeminiTranscript(const std::string &json) {
	const size_t cand = json.find("\"candidates\"");
	if (cand == std::string::npos) {
		return std::nullopt;
	}
	size_t parts = json.find("\"parts\"", cand);
	if (parts == std::string::npos) {
		parts = cand;
	}
	size_t cursor = parts;
	while (cursor < json.size()) {
		size_t textKey = json.find("\"text\"", cursor);
		if (textKey == std::string::npos) {
			break;
		}
		size_t colon = textKey + 6;
		while (colon < json.size() && std::isspace(static_cast<unsigned char>(json[colon]))) {
			++colon;
		}
		if (colon >= json.size() || json[colon] != ':') {
			cursor = textKey + 6;
			continue;
		}
		++colon;
		while (colon < json.size() && std::isspace(static_cast<unsigned char>(json[colon]))) {
			++colon;
		}
		size_t nextPos = colon + 1;
		const auto val = ReadQuotedString(json, colon, &nextPos);
		cursor = nextPos;
		if (!val || val->empty()) {
			continue;
		}
		if (ObjectHasThoughtTrue(json, textKey)) {
			continue;
		}
		return val;
	}
	return std::nullopt;
}

std::string ToLowerAscii(std::string s) {
	for (char &ch : s) {
		ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
	}
	return s;
}

std::string ExtensionForMime(const std::string &mime) {
	const auto lower = ToLowerAscii(mime);
	if (lower.find("mp4") != std::string::npos || lower.find("m4a") != std::string::npos) {
		return "mp4";
	}
	if (lower.find("mpeg") != std::string::npos || lower.find("mp3") != std::string::npos) {
		return "mp3";
	}
	if (lower.find("wav") != std::string::npos) {
		return "wav";
	}
	if (lower.find("webm") != std::string::npos) {
		return "webm";
	}
	return "ogg";
}

} // namespace

bool HasAiCredentials(const VoiceConfig &cfg) {
	return (!cfg.cfAccountId.empty() && !cfg.cfApiToken.empty())
		|| !cfg.geminiApiKey.empty()
		|| !cfg.openAiKey.empty();
}

Provider ResolveEffectiveProvider(const VoiceConfig &cfg) {
	if (cfg.selected != Provider::Auto) {
		return cfg.selected;
	}
	if (!cfg.cfAccountId.empty() && !cfg.cfApiToken.empty()) {
		return Provider::Cloudflare;
	}
	if (!cfg.geminiApiKey.empty()) {
		return Provider::Gemini;
	}
	if (!cfg.openAiKey.empty()) {
		return Provider::OpenAi;
	}
	return Provider::Telegram;
}

std::string ProviderDisplayName(const VoiceConfig &cfg) {
	switch (ResolveEffectiveProvider(cfg)) {
	case Provider::Cloudflare: return "Cloudflare Workers AI";
	case Provider::Gemini: return "Google Gemini";
	case Provider::OpenAi: return "OpenAI STT";
	case Provider::TelegramLocal: return "Telegram Local AI";
	case Provider::Telegram:
	case Provider::Auto:
		break;
	}
	return "Telegram";
}

bool ShouldUseExternalAi(const VoiceConfig &cfg) {
	if (cfg.selected == Provider::Telegram || cfg.selected == Provider::TelegramLocal) {
		return false;
	}
	if (cfg.selected == Provider::Cloudflare
		|| cfg.selected == Provider::Gemini
		|| cfg.selected == Provider::OpenAi) {
		return true;
	}
	return HasAiCredentials(cfg);
}

std::optional<RequestSpec> BuildRequestSpec(
		const VoiceConfig &cfg,
		const std::vector<uint8_t> &audioBytes,
		const std::string &mimeType) {
	if (audioBytes.empty()) {
		return std::nullopt;
	}
	const auto provider = ResolveEffectiveProvider(cfg);
	const std::string safeMime = mimeType.find('/') != std::string::npos ? mimeType : "audio/ogg";

	if (provider == Provider::Cloudflare) {
		if (cfg.cfAccountId.empty() || cfg.cfApiToken.empty()) {
			return std::nullopt;
		}
		RequestSpec spec;
		spec.effectiveProvider = Provider::Cloudflare;
		spec.url = "https://api.cloudflare.com/client/v4/accounts/" + cfg.cfAccountId
			+ "/ai/run/@cf/openai/whisper-large-v3-turbo";
		spec.contentType = "application/json";
		spec.headers.emplace_back("Authorization", "Bearer " + cfg.cfApiToken);
		spec.body = "{\"audio\":\"" + EncodeBase64(audioBytes) + "\",\"vad_filter\":true}";
		return spec;
	}
	if (provider == Provider::Gemini) {
		if (cfg.geminiApiKey.empty()) {
			return std::nullopt;
		}
		const std::string model = cfg.geminiModel.empty() ? "gemini-2.5-flash" : cfg.geminiModel;
		RequestSpec spec;
		spec.effectiveProvider = Provider::Gemini;
		spec.url = "https://generativelanguage.googleapis.com/v1beta/models/" + model + ":generateContent";
		spec.contentType = "application/json";
		spec.headers.emplace_back("x-goog-api-key", cfg.geminiApiKey);
		spec.body = "{\"contents\":[{\"parts\":[{\"text\":\"" + JsonEscape(kVoicePrompt)
			+ "\"},{\"inline_data\":{\"mime_type\":\"" + JsonEscape(safeMime)
			+ "\",\"data\":\"" + EncodeBase64(audioBytes)
			+ "\"}}]}],\"generationConfig\":{\"maxOutputTokens\":32768}}";
		return spec;
	}
	if (provider == Provider::OpenAi) {
		if (cfg.openAiKey.empty()) {
			return std::nullopt;
		}
		std::string base = cfg.openAiBase.empty() ? "https://api.openai.com/v1" : cfg.openAiBase;
		while (!base.empty() && base.back() == '/') {
			base.pop_back();
		}
		const std::string model = cfg.openAiModel.empty() ? "whisper-1" : cfg.openAiModel;
		const std::string lowerModel = ToLowerAscii(model);
		const bool useChatAudio = (lowerModel.find("audio-preview") != std::string::npos)
			|| (lowerModel.find("gpt-4o-audio") != std::string::npos);

		RequestSpec spec;
		spec.effectiveProvider = Provider::OpenAi;
		spec.headers.emplace_back("Authorization", "Bearer " + cfg.openAiKey);
		if (useChatAudio) {
			const std::string audioFmt = (safeMime.find("mpeg") != std::string::npos) ? "mp3" : "wav";
			spec.url = base + "/chat/completions";
			spec.contentType = "application/json";
			spec.body = "{\"model\":\"" + JsonEscape(model)
				+ "\",\"messages\":[{\"role\":\"user\",\"content\":[{\"type\":\"text\",\"text\":\""
				+ JsonEscape(kVoicePrompt)
				+ "\"},{\"type\":\"input_audio\",\"input_audio\":{\"data\":\""
				+ EncodeBase64(audioBytes)
				+ "\",\"format\":\"" + audioFmt + "\"}}]}]}";
		} else {
			const std::string boundary = "----AuthorGramVoiceBoundary7d9e3f2a";
			const std::string ext = ExtensionForMime(safeMime);
			const std::string filename = "audio." + ext;
			spec.url = base + "/audio/transcriptions";
			spec.contentType = "multipart/form-data; boundary=" + boundary;
			spec.body.reserve(audioBytes.size() + 512);
			spec.body += "--" + boundary + "\r\n";
			spec.body += "Content-Disposition: form-data; name=\"model\"\r\n\r\n";
			spec.body += model + "\r\n";
			spec.body += "--" + boundary + "\r\n";
			spec.body += "Content-Disposition: form-data; name=\"file\"; filename=\"" + filename + "\"\r\n";
			spec.body += "Content-Type: " + safeMime + "\r\n\r\n";
			spec.body.append(reinterpret_cast<const char*>(audioBytes.data()), audioBytes.size());
			spec.body += "\r\n--" + boundary + "--\r\n";
		}
		return spec;
	}
	return std::nullopt;
}

std::optional<std::string> ParseTranscriptResponse(Provider provider, const std::string &jsonBody) {
	if (jsonBody.empty()) {
		return std::nullopt;
	}
	if (provider == Provider::Cloudflare || provider == Provider::Auto) {
		const size_t resultPos = jsonBody.find("\"result\"");
		if (resultPos != std::string::npos) {
			if (const auto txt = ExtractJsonField(jsonBody, "text", resultPos)) {
				if (!txt->empty()) {
					return txt;
				}
			}
		}
		if (const auto txt = ExtractJsonField(jsonBody, "text")) {
			if (!txt->empty()) {
				return txt;
			}
		}
		if (provider == Provider::Cloudflare) {
			return std::nullopt;
		}
	}
	if (provider == Provider::Gemini || provider == Provider::Auto) {
		if (const auto txt = ExtractGeminiTranscript(jsonBody)) {
			if (!txt->empty()) {
				return txt;
			}
		}
		if (provider == Provider::Gemini) {
			return std::nullopt;
		}
	}
	if (provider == Provider::OpenAi || provider == Provider::Auto) {
		if (const auto txt = ExtractJsonField(jsonBody, "text")) {
			if (!txt->empty()) {
				return txt;
			}
		}
		if (const auto cnt = ExtractJsonField(jsonBody, "content")) {
			if (!cnt->empty()) {
				return cnt;
			}
		}
		return std::nullopt;
	}
	return std::nullopt;
}

} // namespace AuthorGram::Voice
