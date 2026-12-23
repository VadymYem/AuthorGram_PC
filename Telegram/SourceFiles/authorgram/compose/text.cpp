#include "authorgram/hooks/compose/text.h"

#include "authorgram/compose/options.h"
#include "authorgram/compose/spacing.h"
#include "authorgram/display/text_entities.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/popup_menu.h"
#include "lang/lang_keys.h"
#include "settings.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QRegularExpression>
#include <QtWidgets/QMenu>

#include <algorithm>
#include <vector>

namespace AuthorGram::Compose {
namespace {

[[nodiscard]] QString ComposePrefsPath() {
	return cWorkingDir() + u"tdata/authorgram/compose_prefs.json"_q;
}

bool &FixSocialLinksCache() {
	static bool value = false;
	static bool loaded = false;
	if (!loaded) {
		loaded = true;
		QFile f(ComposePrefsPath());
		if (f.open(QIODevice::ReadOnly)) {
			const auto doc = QJsonDocument::fromJson(f.read(64 * 1024));
			if (doc.isObject()) {
				value = doc.object().value(u"fixSocialLinks"_q).toBool(false);
			}
		}
	}
	return value;
}

[[nodiscard]] TextWithEntities RewriteSocialLinks(const TextWithEntities &in) {
	static const auto kPattern = QRegularExpression(
		u"https?://(?:www\\.|mobile\\.)?(x\\.com|twitter\\.com|instagram\\.com|tiktok\\.com|reddit\\.com)(?=/)"_q,
		QRegularExpression::CaseInsensitiveOption);
	auto it = kPattern.globalMatch(in.text);
	if (!it.hasNext()) {
		return in;
	}
	struct Edit {
		int start = 0;
		int oldLen = 0;
		QString replacement;
	};
	auto edits = std::vector<Edit>();
	while (it.hasNext()) {
		const auto m = it.next();
		const auto host = m.captured(1).toLower();
		const auto target = (host == u"x.com"_q || host == u"twitter.com"_q)
			? u"https://fixupx.com"_q
			: (host == u"instagram.com"_q)
			? u"https://ddinstagram.com"_q
			: (host == u"tiktok.com"_q)
			? u"https://vxtiktok.com"_q
			: u"https://rxddit.com"_q;
		edits.push_back({ int(m.capturedStart()), int(m.capturedLength()), target });
	}
	auto outText = QString();
	auto pos = 0;
	for (const auto &e : edits) {
		outText += QStringView(in.text).mid(pos, e.start - pos);
		outText += e.replacement;
		pos = e.start + e.oldLen;
	}
	outText += QStringView(in.text).mid(pos);
	const auto mapPos = [&](int originalPos) {
		auto delta = 0;
		for (const auto &e : edits) {
			if (originalPos <= e.start) {
				break;
			}
			const auto end = e.start + e.oldLen;
			if (originalPos >= end) {
				delta += int(e.replacement.size()) - e.oldLen;
			} else {
				return e.start + delta + std::min(originalPos - e.start, int(e.replacement.size()));
			}
		}
		return originalPos + delta;
	};
	auto out = TextWithEntities{ .text = std::move(outText) };
	out.entities.reserve(in.entities.size());
	for (const auto &entity : in.entities) {
		const auto s = mapPos(entity.offset());
		const auto e = mapPos(entity.offset() + entity.length());
		if (e > s) {
			out.entities.push_back(EntityInText(entity.type(), s, e - s, entity.data()));
		}
	}
	return out;
}

} // namespace

bool FixSocialLinks() {
	return FixSocialLinksCache();
}

void SetFixSocialLinks(bool enabled) {
	FixSocialLinksCache() = enabled;
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	QJsonObject obj;
	obj.insert(u"fixSocialLinks"_q, enabled);
	QFile f(ComposePrefsPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

TextWithEntities AddChineseLatinSpacing(const TextWithEntities &text) {
	const auto length = int(text.text.size());
	if (length < 2) {
		return text;
	}
	for (const auto &entity : text.entities) {
		if (!entity.validForText(length)) {
			return text;
		}
	}
	auto boundaries = std::vector<int>(length + 1);
	const auto protect = [&](const EntitiesInText &entities) {
		for (const auto &entity : entities) {
			if (Display::VerbatimEntity(entity.type())
				&& entity.validForText(length)) {
				++boundaries[entity.offset() + 1];
				--boundaries[entity.offset() + entity.length()];
			}
		}
	};
	protect(text.entities);
	protect(TextUtilities::ParseEntities(text.text,
		TextParseLinks | TextParseMentions | TextParseHashtags | TextParseBotCommands
	).entities);
	auto codeStart = -1;
	auto codeTicks = 0;
	for (auto i = 0; i < length;) {
		if (text.text.at(i) == u'\\' && codeStart < 0) {
			i += std::min(2, length - i);
		} else if (text.text.at(i) != u'`') {
			++i;
		} else {
			const auto start = i;
			while (i < length && text.text.at(i) == u'`') {
				++i;
			}
			if (codeStart < 0) {
				codeStart = start;
				codeTicks = i - start;
			} else if (i - start == codeTicks) {
				++boundaries[codeStart + 1];
				--boundaries[i];
				codeStart = -1;
			}
		}
	}
	if (codeStart >= 0) {
		++boundaries[codeStart + 1];
		--boundaries[length];
	}

	const auto spaced = InsertChineseLatinSpacing(text.text, boundaries);
	if (spaced.text == text.text) {
		return text;
	}
	auto result = TextWithEntities();
	result.text = spaced.text;
	for (const auto &entity : text.entities) {
		const auto start = spaced.after[entity.offset()];
		const auto end = spaced.before[entity.offset() + entity.length()];
		result.entities.push_back(EntityInText(
			entity.type(), start, end - start, entity.data()));
	}
	return result;
}

TextWithEntities PrepareText(const TextWithEntities &text, bool editing) {
	const auto enabled = ForDevice().Get(editing ? kSpaceOnEdit : kSpaceOnSend);
	auto result = enabled ? AddChineseLatinSpacing(text) : text;
	if (!editing && FixSocialLinks()) {
		result = RewriteSocialLinks(result);
	}
	const auto language = ForDevice().Get(kDefaultCodeLanguage);
	if (!language.isEmpty()) {
		for (auto &entity : result.entities) {
			if (entity.type() == EntityType::Pre && entity.data().isEmpty()) {
				entity = EntityInText(entity.type(), entity.offset(),
					entity.length(), language);
			}
		}
	}
	return result;
}

QStringList QuickReplies() {
	const auto raw = ForDevice().Get(kQuickReplies);
	const auto document = QJsonDocument::fromJson(raw);
	if (!document.isObject()) {
		return {};
	}
	const auto values = document.object().value(u"replies"_q).toArray();
	if (values.size() != 2 || !values[0].isString() || !values[1].isString()) {
		return {};
	}
	return { values[0].toString(), values[1].toString() };
}

bool SetQuickReplies(const QStringList &replies) {
	if (replies.size() != 2) {
		return false;
	}
	const auto raw = QJsonDocument(QJsonObject{
		{ u"version"_q, 1 },
		{ u"replies"_q, QJsonArray{ replies[0], replies[1] } },
	}).toJson(QJsonDocument::Compact);
	return ForDevice().Set(kQuickReplies, raw);
}

void InstallQuickReplies(not_null<Ui::InputField*> field) {
	field->addContextMenuHook([=](Ui::InputField::ContextMenuRequest request) {
		const auto replies = QuickReplies();
		for (auto i = 0; i != replies.size(); ++i) {
			const auto reply = replies[i];
			if (reply.isEmpty()) {
				continue;
			}
			request.menu->addAction(tr::lng_authorgram_quick_reply_insert(
				tr::now, lt_index, QString::number(i + 1)), field, [=] {
				auto cursor = field->textCursor();
				cursor.beginEditBlock();
				cursor.insertText(reply);
				cursor.endEditBlock();
				field->setTextCursor(cursor);
			});
		}
	});
}

} // namespace AuthorGram::Compose
