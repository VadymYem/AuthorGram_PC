#include "authorgram/settings/config.h"
#include "authorgram/settings/ayu_migration.h"
#include "authorgram/settings/exchange_preview.h"

#include "authorgram/ag_feed_model.h"
#include "authorgram/ag_feed_ui.h"
#include "authorgram/ag_virustotal_ui.h"
#include "authorgram/ag_voice_store.h"
#include "authorgram/ext_host.h"
#include "authorgram/core/exchange.h"
#include "authorgram/filters/model.h"
#include "authorgram/hooks/core/language.h"
#include "authorgram/hooks/settings/native.h"
#include "authorgram/links/model.h"
#include "authorgram/privacy/alias.h"
#include "data/data_session.h"
#include "authorgram/privacy/options.h"
#include "authorgram/schema/gen/config/filters.h"
#include "authorgram/settings/cloud_backup.h"
#include "authorgram/settings/chats.h"
#include "authorgram/settings/compose.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/interface.h"
#include "authorgram/settings/media.h"
#include "authorgram/settings/menu.h"
#include "authorgram/settings/messages.h"
#include "authorgram/settings/privacy.h"
#include "authorgram/settings/restart.h"
#include "authorgram/settings/rules.h"
#include "authorgram/settings/services.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "authorgram/display/json_files.h"
#include "core/application.h"
#include "core/version.h"
#include "lang/lang_instance.h"
#include "lang/lang_keys.h"
#include "lang_auto_counts.h"
#include "main/main_session.h"
#include "main/main_session_settings.h"
#include "settings.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QUuid>
#include <QtGui/QClipboard>

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

constexpr auto kMaximumImportBytes = 8 * 1024 * 1024;
constexpr auto kBackupVersion = 4;

class ConfigSection final : public Page<ConfigSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_config_title();
	}

	static const SectionBuildMethod kBuild;

};

[[nodiscard]] ExchangeExport ExportAll(
		not_null<Window::SessionController*> controller) {
	auto result = Exchange::Export(
		ForDevice(),
		AccountOptions(controller),
		RegisteredOptions());
	result.data = QJsonDocument(QJsonObject{
		{ u"version"_q, kBackupVersion },
		{ u"authorgram"_q, QJsonDocument::fromJson(result.data).object() },
		{ u"telegram"_q, Hooks::ExportNativeSettings(&controller->session()) },
	}).toJson(QJsonDocument::Indented);
	return result;
}

Settings::Type CategorySection(Category category) {
	switch (category) {
	case Category::Interface: return InterfaceId();
	case Category::Chats: return ChatsId();
	case Category::Messages: return MessagesId();
	case Category::Compose: return ComposeId();
	case Category::Menu: return MenuId();
	case Category::Media: return MediaId();
	case Category::Privacy: return PrivacyId();
	case Category::Services: return ServicesId();
	case Category::Rules: return RulesId();
	}
	Unexpected("Invalid AuthorGram option category.");
}

void ShowModified(not_null<Window::SessionController*> controller) {
	const auto root = QJsonDocument::fromJson(ExportAll(controller).data).object().value(u"authorgram"_q).toObject();
	auto keys = root.value(u"options"_q).toObject().keys();
	keys += root.value(u"account"_q).toObject().keys();
	const auto entries = SearchRegistry::Instance().collectAll(
		&controller->session());
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_config_modified());
		AddSelectableText(box, tr::lng_authorgram_config_modified_about(tr::now));
		if (keys.isEmpty()) {
			AddSelectableText(box, tr::lng_authorgram_config_no_changes(tr::now));
		}
		for (const auto &key : keys) {
			const auto encodedKey = key.toUtf8();
			const auto info = RegisteredOptions().Find(std::string_view(
				encodedKey.constData(), encodedKey.size()));
			if (!info) {
				continue;
			}
			const auto title = OptionTitle(*info);
			const auto fallback = CategorySection(info->category);
			const auto found = ranges::find_if(entries, [&](const SearchEntry &entry) {
				return entry.section == fallback && entry.title == title;
			});
			const auto section = (found != entries.end())
				? found->section : fallback;
			const auto id = (found != entries.end()) ? found->id : QString();
			const auto button = box->addRow(object_ptr<Ui::SettingsButton>(
				box, rpl::single(ScopedOptionTitle(*info)), st::settingsButtonNoIcon));
			button->setClickedCallback(crl::guard(controller, [=] {
				box->closeBox();
				if (!id.isEmpty()) {
					controller->setHighlightControlId(id);
				}
				controller->showSettings(section);
			}));
		}
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	}));
}

void StripGatedKeysFromObject(
		QJsonObject &obj,
		bool allowSpy,
		bool allowPrivacyPro,
		bool allowFilters) {
	const auto keys = obj.keys();
	for (const auto &key : keys) {
		if (!allowSpy && (key.startsWith(u"authorgram.ghost"_q)
				|| key.startsWith(u"authorgram.history"_q)
				|| key == u"authorgram.fadeDeletedMessages"_q
				|| key == u"authorgram.hideSponsoredMessages"_q
				|| key == u"authorgram.hideProxySponsor"_q)) {
			obj.remove(key);
		} else if (!allowPrivacyPro && (key == u"authorgram.hidePremiumPromotions"_q
				|| key == u"authorgram.stripTrackingParameters"_q)) {
			obj.remove(key);
		} else if (!allowFilters && (key == u"authorgram.filterRules"_q
				|| key.startsWith(u"authorgram.filters"_q))) {
			obj.remove(key);
		}
	}
}

void StripGatedOptionsForCapabilities(
		int64_t uid,
		QJsonObject &deviceObj,
		QJsonObject &accountObj) {
	const auto allowSpy = AuthorGram::Ext::CanUseSpy(uid);
	const auto allowPrivacyPro = AuthorGram::Ext::CanUseCapability(
		uid,
		AuthorGram::Ext::Capability::PrivacyPro);
	const auto allowFilters = AuthorGram::Ext::CanUseCapability(
		uid,
		AuthorGram::Ext::Capability::AdvancedFilters);
	StripGatedKeysFromObject(
		deviceObj, allowSpy, allowPrivacyPro, allowFilters);
	StripGatedKeysFromObject(
		accountObj, allowSpy, allowPrivacyPro, allowFilters);
}

[[nodiscard]] QByteArray SanitizeAuthorGramImportJson(
		int64_t uid,
		const QByteArray &rawBytes) {
	const auto doc = QJsonDocument::fromJson(rawBytes);
	if (!doc.isObject()) {
		return rawBytes;
	}
	auto root = doc.object();
	auto devObj = root.value(u"options"_q).toObject();
	auto accObj = root.value(u"account"_q).toObject();
	StripGatedOptionsForCapabilities(uid, devObj, accObj);
	if (root.contains(u"options"_q)) {
		root.insert(u"options"_q, devObj);
	}
	if (root.contains(u"account"_q)) {
		root.insert(u"account"_q, accObj);
	}
	return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

void PreviewImport(
		not_null<Window::SessionController*> controller,
		const QByteArray &settings,
		const NativeSettingsPlan &native = {},
		const QStringList &skipped = {}) {
	const auto sanitized = SanitizeAuthorGramImportJson(
		int64_t(controller->session().userId().bare),
		settings);
	auto plan = Exchange::PlanImport(
		ForDevice(),
		AccountOptions(controller),
		RegisteredOptions(),
		sanitized);
	plan.skippedKeys += skipped;
	ShowExchangePreview(controller, plan, {
		.title = tr::lng_authorgram_config_preview,
		.about = tr::lng_authorgram_config_import_about,
		.apply = tr::lng_authorgram_config_apply,
		.done = tr::lng_authorgram_config_imported,
	}, native);
}

void ShowImport(
		not_null<Window::SessionController*> controller,
		const QByteArray &bytes) {
	if (bytes.size() > kMaximumImportBytes) {
		controller->showToast(tr::lng_authorgram_config_invalid(tr::now));
		return;
	}
	auto settings = bytes;
	auto native = NativeSettingsPlan();
	const auto parsed = QJsonDocument::fromJson(bytes);
	const auto root = parsed.object();
	const auto version = root.value(u"version"_q);
	const auto isDesktopV12 = parsed.isObject()
		&& (version == QJsonValue(1) || version == QJsonValue(2))
		&& (root.contains(u"options"_q) || root.contains(u"account"_q));
	const auto isDesktopV3 = parsed.isObject()
		&& (version == QJsonValue(3) || version == QJsonValue(kBackupVersion))
		&& root.size() == 3
		&& root.value(u"authorgram"_q).isObject()
		&& root.value(u"telegram"_q).isObject();
	const auto isAuthorGramNative = isDesktopV12 || isDesktopV3;
	if (!isAuthorGramNative) {
		const auto session = &controller->session();
		const auto uid = int64_t(session->userId().bare);
		const auto agImport = AuthorGram::Ext::ImportBackupBytes(
			uid,
			std::vector<uint8_t>(
				reinterpret_cast<const uint8_t*>(bytes.constData()),
				reinterpret_cast<const uint8_t*>(bytes.constData()) + bytes.size()));
		if (!agImport.ok) {
			const auto msg = agImport.error.empty()
				? tr::lng_authorgram_config_invalid(tr::now)
				: (tr::lng_authorgram_config_invalid(tr::now)
					+ u" ("_q
					+ QString::fromStdString(agImport.error)
					+ u")"_q);
			controller->showToast(msg);
			return;
		}
		const auto &s = agImport.settings;
		const auto hasVoice = s.transcribeProvider.has_value()
			|| !s.cfAccountId.empty()
			|| !s.cfApiToken.empty()
			|| !s.geminiApiKey.empty()
			|| !s.geminiModel.empty()
			|| !s.openAiBase.empty()
			|| !s.openAiKey.empty()
			|| !s.openAiSttModel.empty();
		const auto hasFeed = s.feedIncludeArchived.has_value()
			|| !s.feedChannels.empty()
			|| !s.feedCategoriesJson.empty();
		const auto allowPrivacyPro = AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::PrivacyPro);
		const auto allowVirusTotal = AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::VirusTotal);
		const auto allowFilters = AuthorGram::Ext::CanUseCapability(
			uid,
			AuthorGram::Ext::Capability::AdvancedFilters);

		if (hasVoice) {
			native.preview.push_back(tr::lng_authorgram_config_ag_voice(tr::now));
		}
		if (hasFeed) {
			native.preview.push_back(tr::lng_authorgram_config_ag_feed(
				tr::now,
				lt_amount,
				QString::number(s.feedChannels.size())));
		}
		if (s.hidePhone) {
			native.preview.push_back(tr::lng_authorgram_config_ag_hide_phone(
				tr::now,
				lt_value,
				*s.hidePhone
					? tr::lng_authorgram_config_on(tr::now)
					: tr::lng_authorgram_config_off(tr::now)));
		}
		if (s.confirmLinks) {
			native.preview.push_back(tr::lng_authorgram_confirm_links(tr::now)
				+ u": "_q
				+ (*s.confirmLinks
					? tr::lng_authorgram_config_on(tr::now)
					: tr::lng_authorgram_config_off(tr::now)));
		}
		if (allowPrivacyPro && s.scrubExif) {
			native.preview.push_back(tr::lng_authorgram_exif_scrub(tr::now)
				+ u": "_q
				+ (*s.scrubExif
					? tr::lng_authorgram_config_on(tr::now)
					: tr::lng_authorgram_config_off(tr::now)));
		}
		if (allowPrivacyPro && s.phishingGuard) {
			native.preview.push_back(tr::lng_authorgram_phishing_guard(tr::now)
				+ u": "_q
				+ (*s.phishingGuard
					? tr::lng_authorgram_config_on(tr::now)
					: tr::lng_authorgram_config_off(tr::now)));
		}
		if (allowVirusTotal && !s.vtApiKey.empty()) {
			native.preview.push_back(tr::lng_authorgram_vt_title(tr::now));
		}
		if (allowFilters && !s.filterRules.empty()) {
			native.preview.push_back(tr::lng_authorgram_config_ag_filters(
				tr::now,
				lt_amount,
				QString::number(s.filterRules.size())));
		}
		if (!s.audioPresetJson.empty() || !s.promptsJson.empty()) {
			native.preview.push_back(tr::lng_authorgram_config_ag_extras(tr::now));
		}
		if (!s.localNames.empty()) {
			native.preview.push_back(u"Local peer names (%1)"_q.arg(s.localNames.size()));
		}
		if (!s.chatKeys.empty()
			&& AuthorGram::Ext::CanUseCapability(
				uid,
				AuthorGram::Ext::Capability::Encryption)) {
			native.preview.push_back(u"Chat encryption keys (%1)"_q.arg(s.chatKeys.size()));
		}

		const auto importedSettings = s;
		native.apply = [=, weakSession = base::make_weak(session)] {
			const auto liveSession = weakSession.get();
			if (!liveSession) {
				return;
			}
			if (hasVoice) {
				AuthorGram::VoiceStore::ApplyFromImport(importedSettings);
			}
			if (hasFeed) {
				AuthorGram::Feed::ApplyImportedFeedConfig(
					liveSession,
					importedSettings.feedIncludeArchived.value_or(false),
					importedSettings.feedChannels,
					QString::fromStdString(importedSettings.feedCategoriesJson));
			}
			if (importedSettings.hidePhone) {
				liveSession->settings().setPhoneNumberHidden(
					*importedSettings.hidePhone);
				liveSession->saveSettingsDelayed();
			}
			if (importedSettings.confirmLinks) {
				auto links = Links::ReadRules(
					ForDevice().Get(Links::kRules)).value_or(Links::LinkRules{});
				links.confirmAll = *importedSettings.confirmLinks;
				[[maybe_unused]] const auto savedLinks = ForDevice().Set(
					Links::kRules,
					Links::WriteRules(links));
			}
			if (allowPrivacyPro) {
				if (importedSettings.scrubExif) {
					AuthorGram::PrivacyPrefs::SetExifScrubEnabled(
						*importedSettings.scrubExif);
				}
				if (importedSettings.phishingGuard) {
					AuthorGram::PrivacyPrefs::SetPhishingGuardEnabled(
						*importedSettings.phishingGuard);
				}
			}
			if (allowVirusTotal && !importedSettings.vtApiKey.empty()) {
				AuthorGram::VirusTotal::SetApiKey(
					QString::fromStdString(importedSettings.vtApiKey));
			}
			if (allowFilters && !importedSettings.filterRules.empty()) {
				auto &acc = ForAccount(liveSession);
				auto filters = Filters::ReadRules(
					acc.Get(Filters::kRules)
				).value_or(Filters::FilterRules{});
				filters.enabled = true;
				for (const auto &r : importedSettings.filterRules) {
					const auto pat = QString::fromStdString(r.pattern);
					if (pat.isEmpty() || pat.size() > 2048) {
						continue;
					}
					const auto exists = ranges::any_of(
						filters.rules,
						[&](const Filters::FilterRule &cur) {
							return cur.pattern == pat;
						});
					if (!exists) {
						auto title = pat;
						if (title.size() > 120) {
							title.truncate(120);
							if (title.back().isHighSurrogate()) {
								title.chop(1);
							}
						}
						filters.rules.push_back(Filters::FilterRule{
							.id = QUuid::createUuid().toString(QUuid::WithoutBraces),
							.title = title,
							.pattern = pat,
							.enabled = r.enabled,
							.caseInsensitive = r.caseInsensitive,
							.reversed = r.inverted,
							.action = u"hide"_q,
						});
						if (!Filters::ValidFilterRules(filters)) {
							filters.rules.pop_back();
						}
					}
				}
				if (Filters::ValidFilterRules(filters)) {
					[[maybe_unused]] const auto savedFilters = acc.Set(
						Filters::kRules,
						Filters::SerializeFilterRules(filters));
				}
			}
			if (!importedSettings.audioPresetJson.empty()
				|| !importedSettings.promptsJson.empty()) {
				const auto dir = cWorkingDir() + u"tdata/authorgram"_q;
				QDir().mkpath(dir);
				if (!importedSettings.audioPresetJson.empty()) {
					QFile f(dir + u"/audio_preset.json"_q);
					if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
						f.write(
							importedSettings.audioPresetJson.data(),
							qint64(importedSettings.audioPresetJson.size()));
					}
				}
				if (!importedSettings.promptsJson.empty()) {
					QFile f(dir + u"/prompts.json"_q);
					if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
						f.write(
							importedSettings.promptsJson.data(),
							qint64(importedSettings.promptsJson.size()));
					}
				}
			}
			if (!importedSettings.localNames.empty()) {
				auto &acc = ForAccount(liveSession);
				auto aliases = Privacy::ParseAliases(
					acc.Get(Privacy::kAliases)
				).value_or(Privacy::PeerAliases());
				for (const auto &entry : importedSettings.localNames) {
					const auto name = QString::fromStdString(entry.name).trimmed();
					if (name.isEmpty() || !Privacy::ValidAlias(name)) {
						continue;
					}
					if (!entry.isChat) {
						aliases[peerFromUser(UserId(uint64(std::abs(entry.peerId))))] = name;
					} else if (entry.peerId <= -1000000000000LL) {
						aliases[peerFromChannel(ChannelId(uint64(-(entry.peerId + 1000000000000LL))))] = name;
					} else {
						const auto bare = uint64(std::abs(entry.peerId));
						if (liveSession->data().channelLoaded(ChannelId(bare))) {
							aliases[peerFromChannel(ChannelId(bare))] = name;
						} else {
							aliases[peerFromChat(ChatId(bare))] = name;
						}
					}
				}
				if (!aliases.empty()) {
					if (acc.Set(
							Privacy::kAliases,
							Privacy::SerializeAliases(aliases))) {
						[[maybe_unused]] const auto savedLocalNames = ForDevice().Set(
							Privacy::kLocalNames,
							true);
					}
				}
			}
			if (!importedSettings.chatKeys.empty()
				&& AuthorGram::Ext::CanUseCapability(
					uid,
					AuthorGram::Ext::Capability::Encryption)) {
				for (const auto &ck : importedSettings.chatKeys) {
					if (!AuthorGram::Ext::SetChatEncryptionKey(
							uid,
							uid,
							ck.dialogId,
							ck.passphrase,
							false)) {
						continue;
					}
				}
			}
		};

		auto deviceObj = QJsonObject();
		auto accountObj = QJsonObject();
		if (s.wideChannels) {
			deviceObj.insert(u"authorgram.wideChannelPosts"_q, *s.wideChannels);
		}
		if (s.hideStories) {
			deviceObj.insert(u"authorgram.hideStories"_q, *s.hideStories);
		}
		if (AuthorGram::Ext::CanUseSpy(uid) && s.hideSponsored) {
			deviceObj.insert(u"authorgram.hideSponsoredMessages"_q, *s.hideSponsored);
			deviceObj.insert(u"authorgram.hideProxySponsor"_q, *s.hideSponsored);
		}
		if (allowPrivacyPro && s.hideSponsored) {
			deviceObj.insert(u"authorgram.hidePremiumPromotions"_q, *s.hideSponsored);
		}
		if (allowPrivacyPro && s.stripTrackers) {
			deviceObj.insert(u"authorgram.stripTrackingParameters"_q, *s.stripTrackers);
		}
		if (s.telegramXMode.value_or(false)) {
			deviceObj.insert(u"authorgram.hideStories"_q, true);
			if (AuthorGram::Ext::CanUseSpy(uid)) {
				deviceObj.insert(u"authorgram.hideSponsoredMessages"_q, true);
				deviceObj.insert(u"authorgram.hideProxySponsor"_q, true);
			}
			if (allowPrivacyPro) {
				deviceObj.insert(u"authorgram.hidePremiumPromotions"_q, true);
			}
			deviceObj.insert(u"authorgram.hideBirthdaySuggestions"_q, true);
			deviceObj.insert(u"authorgram.hideRecommendedChannels"_q, true);
			deviceObj.insert(u"authorgram.hideGiftButton"_q, true);
			deviceObj.insert(u"authorgram.hideStarsReactionButton"_q, true);
			deviceObj.insert(u"authorgram.hideRecommendedStickers"_q, true);
			deviceObj.insert(u"authorgram.hideRecommendedEmoji"_q, true);
			deviceObj.insert(u"authorgram.hideGifCategories"_q, true);
			deviceObj.insert(u"authorgram.hideGreetingSticker"_q, true);
			deviceObj.insert(u"authorgram.disablePremiumStickerEffects"_q, true);
			deviceObj.insert(u"authorgram.disableMessageEffects"_q, true);
			deviceObj.insert(u"authorgram.disableEmojiInteractions"_q, true);
			deviceObj.insert(u"authorgram.hideProfileGifts"_q, true);
			deviceObj.insert(u"authorgram.chatListCompact"_q, true);
		}
		if (AuthorGram::Ext::CanUseSpy(uid)) {
			if (s.saveDeleted) {
				accountObj.insert(u"authorgram.historySaveDeleted"_q, *s.saveDeleted);
				accountObj.insert(u"authorgram.historyKeepDeletedInPlace"_q, *s.saveDeleted);
			}
			if (s.saveEdits) {
				accountObj.insert(u"authorgram.historySaveEdits"_q, *s.saveEdits);
			}
			if (s.suppressTyping) {
				accountObj.insert(u"authorgram.ghostHideTyping"_q, *s.suppressTyping);
			}
			if (s.ghostHideOnline) {
				accountObj.insert(u"authorgram.ghostHideOnline"_q, *s.ghostHideOnline);
			}
			if (s.ghostHideRead) {
				accountObj.insert(u"authorgram.ghostHideReadReceipts"_q, *s.ghostHideRead);
			}
			if (s.ghostHideStories) {
				accountObj.insert(u"authorgram.ghostHideStoryViews"_q, *s.ghostHideStories);
			}
		}
		StripGatedOptionsForCapabilities(uid, deviceObj, accountObj);
		if (deviceObj.isEmpty() && accountObj.isEmpty() && native.preview.isEmpty()) {
			controller->showToast(tr::lng_authorgram_config_no_changes(tr::now));
			return;
		}
		const auto converted = QJsonDocument(QJsonObject{
			{ u"version"_q, 2 },
			{ u"options"_q, deviceObj },
			{ u"account"_q, accountObj },
		}).toJson();
		PreviewImport(controller, converted, native);
		return;
	}
	if (version == QJsonValue(3) || version == QJsonValue(kBackupVersion)) {
		if (root.size() != 3
			|| !root.value(u"authorgram"_q).isObject() || !root.value(u"telegram"_q).isObject()) {
			controller->showToast(tr::lng_authorgram_native_invalid(tr::now));
			return;
		}
		settings = QJsonDocument(root.value(u"authorgram"_q).toObject()).toJson();
		native = Hooks::PlanNativeSettings(&controller->session(), root.value(u"telegram"_q).toObject());
	}
	PreviewImport(controller, settings, native);
}

void ShowAyuImport(
		not_null<Window::SessionController*> controller,
		const QByteArray &bytes) {
	if (bytes.size() > kMaximumImportBytes) {
		controller->showToast(tr::lng_authorgram_config_invalid(tr::now));
		return;
	}
	const auto migration = MigrateAyuSettings(
		QJsonDocument::fromJson(bytes).object(),
		controller->session().userId().bare);
	if (migration.settings.isEmpty()) {
		controller->showToast(tr::lng_authorgram_config_ayu_invalid(tr::now));
		return;
	}
	PreviewImport(controller, migration.settings, {}, migration.skippedKeys);
}

void ShowReset(not_null<Window::SessionController*> controller) {
	const auto plan = Exchange::PlanReset(
		ForDevice(),
		AccountOptions(controller),
		RegisteredOptions());
	if (plan.error.isEmpty() && plan.changes.empty()) {
		controller->showToast(tr::lng_authorgram_config_no_changes(tr::now));
		return;
	}
	ShowExchangePreview(controller, plan, {
		.title = tr::lng_authorgram_config_reset,
		.about = tr::lng_authorgram_config_reset_about,
		.apply = tr::lng_authorgram_config_reset_apply,
		.done = tr::lng_authorgram_config_reset_done,
	});
}

void Export(not_null<Window::SessionController*> controller) {
	const auto exported = ExportAll(controller);
	if (!exported.invalidKeys.isEmpty()) {
		controller->showToast(tr::lng_authorgram_config_invalid(tr::now));
		return;
	}
	Display::SaveJsonFile(
		u"authorgram-settings.json"_q,
		exported.data,
		crl::guard(controller, [=](QString text) {
			controller->showToast(text);
		}), crl::guard(controller, [=] {
			if (ForDevice().Get(Privacy::kAutoBackupExports)) {
				BackUpToSavedMessages(controller, exported.data);
			}
		}));
}

void Import(
		not_null<Window::SessionController*> controller,
		void (*show)(not_null<Window::SessionController*>, const QByteArray &)) {
	Display::OpenJsonFile(
		kMaximumImportBytes,
		crl::guard(controller, [=](QByteArray bytes) {
			show(controller, bytes);
		}),
		crl::guard(controller, [=](QString text) {
			controller->showToast(text);
		}));
}

void BackUp(not_null<Window::SessionController*> controller) {
	const auto exported = ExportAll(controller);
	if (!exported.invalidKeys.isEmpty()) {
		controller->showToast(tr::lng_authorgram_config_invalid(tr::now));
		return;
	}
	BackUpToSavedMessages(controller, exported.data);
}

void Restore(not_null<Window::SessionController*> controller) {
	RestoreFromSavedMessages(
		controller,
		crl::guard(controller, [=](QByteArray bytes) {
			ShowImport(controller, bytes);
		}));
}

void CopyDiagnostics(not_null<Window::SessionController*> controller) {
	const auto &registry = RegisteredOptions();
	const auto exported = Exchange::Export(ForDevice(), registry);
	const auto modified = QJsonDocument::fromJson(exported.data
		).object().value(u"options"_q).toObject().size();
	const auto managed = ranges::count_if(registry.All(), [](const OptionInfo &info) {
		return info.scope == Scope::Device;
	});
	const auto report = tr::lng_authorgram_config_diagnostic_report(
		tr::now,
		lt_version, QString::fromLatin1(AppVersionStr),
		lt_amount, QString::number(managed),
		lt_value, QString::number(modified),
		lt_error, QString::number(exported.invalidKeys.size()));
	QGuiApplication::clipboard()->setText(report);
	controller->showToast(tr::lng_authorgram_config_copy_report(tr::now));
}

constexpr auto kTitle = &tr::lng_authorgram_config_title;
const auto kIcon = &st::menuIconStorage;

const auto kMeta = BuildHelper({
	.id = ConfigSection::Id(),
	.parentId = HomeId(),
	.title = kTitle,
	.icon = kIcon,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();
	AddSection(builder, {
		u"authorgram/config/files"_q,
		tr::lng_authorgram_section_config_files,
		{ u"export"_q, u"import"_q, u"ayugram"_q },
	});
	AddRow(builder, {
		.id = u"authorgram/config/export"_q,
		.title = tr::lng_authorgram_config_export(),
		.onClick = [=] { Export(controller); },
		.visual = {
			.icon = &st::menuIconExportTheme,
			.about = tr::lng_authorgram_config_export_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/config/import"_q,
		.title = tr::lng_authorgram_config_import(),
		.onClick = [=] { Import(controller, ShowImport); },
		.visual = {
			.icon = &st::menuIconImportTheme,
			.about = tr::lng_authorgram_config_import_row_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/config/import-ayugram"_q,
		.title = tr::lng_authorgram_config_import_ayu(),
		.onClick = [=] { Import(controller, ShowAyuImport); },
		.visual = {
			.icon = &st::menuIconImportTheme,
			.about = tr::lng_authorgram_config_import_ayu_about,
		},
	});
	EndSection(builder, tr::lng_authorgram_config_scope);
	AddSection(builder, {
		u"authorgram/config/saved-backup"_q,
		tr::lng_authorgram_section_config_backup,
		{ u"backup"_q, u"restore"_q },
	});
	AddToggle(builder, {
		.option = &Privacy::kAutoBackupExports,
		.title = tr::lng_authorgram_auto_backup_exports,
		.id = u"authorgram/config/auto-backup"_q,
		.icon = &st::menuIconSavedMessages,
		.about = tr::lng_authorgram_auto_backup_exports_about,
	});
	AddRow(builder, {
		.id = u"authorgram/config/backup"_q,
		.title = tr::lng_authorgram_config_backup(),
		.onClick = [=] { BackUp(controller); },
		.visual = {
			.icon = &st::menuIconSavedMessages,
			.about = tr::lng_authorgram_config_backup_row_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/config/restore"_q,
		.title = tr::lng_authorgram_config_restore(),
		.onClick = [=] { Restore(controller); },
		.visual = {
			.icon = &st::menuIconRestore,
			.about = tr::lng_authorgram_config_restore_about,
		},
	});
	EndSection(builder, tr::lng_authorgram_config_backup_about);
	AddSection(builder, {
		u"authorgram/config/review"_q,
		tr::lng_authorgram_section_config_review,
		{ u"modified"_q, u"reset"_q, u"diagnostics"_q },
	});
	AddRow(builder, {
		.id = u"authorgram/config/modified"_q,
		.title = tr::lng_authorgram_config_modified(),
		.onClick = [=] { ShowModified(controller); },
		.visual = {
			.icon = &st::menuIconEdit,
			.about = tr::lng_authorgram_config_modified_row_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/config/reset"_q,
		.title = tr::lng_authorgram_config_reset(),
		.onClick = [=] { ShowReset(controller); },
		.visual = {
			.icon = &st::menuIconRetractVote,
			.about = tr::lng_authorgram_config_reset_row_about,
		},
	});
	AddRow(builder, {
		.id = u"authorgram/config/diagnostics"_q,
		.title = tr::lng_authorgram_config_diagnostics(),
		.onClick = [=] { CopyDiagnostics(controller); },
		.visual = {
			.icon = &st::menuIconCopy,
			.about = tr::lng_authorgram_config_diagnostics_about,
		},
	});
	EndSection(builder);
});

const SectionBuildMethod ConfigSection::kBuild = kMeta.build;

} // namespace

Settings::Type ConfigId() {
	return ConfigSection::Id();
}

void AddConfigButton(SectionBuilder &builder) {
	AddPageButton(builder, {
		.title = (*kTitle)(),
		.section = ConfigSection::Id(),
		.icon = kIcon,
		.tile = &st::settingsIconBg6,
		.keywords = { u"backup"_q, u"import"_q, u"export"_q },
		.about = tr::lng_authorgram_page_config_about,
	});
}

void ShowImportFile(
		not_null<Window::SessionController*> controller,
		const QString &path) {
	QFile f(path);
	if (!f.open(QIODevice::ReadOnly)) {
		controller->showToast(tr::lng_authorgram_config_read_error(tr::now));
		return;
	}
	ShowImport(controller, f.read(kMaximumImportBytes + 1));
}

void ShowImportFilePicker(not_null<Window::SessionController*> controller) {
	Import(controller, ShowImport);
}

void ShowExportFilePicker(not_null<Window::SessionController*> controller) {
	Export(controller);
}

void ShowResetDialog(not_null<Window::SessionController*> controller) {
	ShowReset(controller);
}

} // namespace AuthorGram
