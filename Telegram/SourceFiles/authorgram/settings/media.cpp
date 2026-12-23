#include "authorgram/settings/media.h"
#include "authorgram/hooks/media/media_convert.h"

#include "authorgram/ext_host.h"
#include "authorgram/media/options.h"
#include "authorgram/media/sticker_catalog.h"
#include "authorgram/settings/gen/media_rows.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "settings.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class MediaSection final : public Page<MediaSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_media();
	}

	static const SectionBuildMethod kBuild;

};

struct AudioPresetConfig {
	int broadcastPreset = 0;
	int opusBitrateBps = 32000;
	bool noiseSuppression = false;
	bool echoCancellation = false;
	bool gainControl = false;
};

[[nodiscard]] QString AudioPresetPath() {
	return cWorkingDir() + u"tdata/authorgram/audio_preset.json"_q;
}

[[nodiscard]] AudioPresetConfig LoadAudioPreset() {
	AudioPresetConfig cfg;
	QFile f(AudioPresetPath());
	if (!f.open(QIODevice::ReadOnly)) {
		return cfg;
	}
	const auto obj = QJsonDocument::fromJson(f.read(32 * 1024)).object();
	cfg.broadcastPreset = obj.value(u"broadcastPreset"_q).toInt(0);
	cfg.opusBitrateBps = obj.value(u"opusBitrateBps"_q).toInt(32000);
	cfg.noiseSuppression = obj.value(u"noiseSuppression"_q).toBool(false);
	cfg.echoCancellation = obj.value(u"echoCancellation"_q).toBool(false);
	cfg.gainControl = obj.value(u"gainControl"_q).toBool(false);
	return cfg;
}

void SaveAudioPreset(const AudioPresetConfig &cfg) {
	QDir().mkpath(cWorkingDir() + u"tdata/authorgram"_q);
	const auto obj = QJsonObject{
		{ u"broadcastPreset"_q, cfg.broadcastPreset },
		{ u"opusBitrateBps"_q, cfg.opusBitrateBps },
		{ u"noiseSuppression"_q, cfg.noiseSuppression },
		{ u"echoCancellation"_q, cfg.echoCancellation },
		{ u"gainControl"_q, cfg.gainControl },
	};
	QFile f(AudioPresetPath());
	if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
	}
}

void AddAdvancedAudioSection(
		SectionBuilder &builder,
		Window::SessionController *controller) {
	const auto uid = int64_t(builder.session()->userId().bare);
	if (!Ext::CanUseCapability(uid, Ext::Capability::AdvancedAudio)) {
		return;
	}
	const auto cfg = std::make_shared<AudioPresetConfig>(LoadAudioPreset());
	const auto bitrateText = std::make_shared<rpl::variable<QString>>(
		u"%1 kbps"_q.arg(std::max(16, cfg->opusBitrateBps / 1000)));
	const auto presetLabel = [](int p) -> QString {
		switch (p) {
		case 1: return u"Voice / Speech"_q;
		case 2: return u"Music / Studio"_q;
		default: return u"Default"_q;
		}
	};
	const auto presetText = std::make_shared<rpl::variable<QString>>(
		presetLabel(cfg->broadcastPreset));

	builder.addDivider();
	builder.addSkip();
	builder.addSubsectionTitle(rpl::single(u"Advanced Audio"_q));

	if (const auto btn = AddRow(builder, {
			.id = u"authorgram/media/audio-noise"_q,
			.title = rpl::single(u"Voice noise suppression"_q),
			.toggled = rpl::single(cfg->noiseSuppression),
			.keywords = { u"audio"_q, u"noise"_q, u"voice"_q },
			.visual = { .icon = &st::menuIconVideoChat },
		})) {
		btn->toggledChanges() | rpl::on_next([=](bool value) {
			cfg->noiseSuppression = value;
			SaveAudioPreset(*cfg);
		}, btn->lifetime());
	}
	if (const auto btn = AddRow(builder, {
			.id = u"authorgram/media/audio-echo"_q,
			.title = rpl::single(u"Echo cancellation"_q),
			.toggled = rpl::single(cfg->echoCancellation),
			.keywords = { u"audio"_q, u"echo"_q },
			.visual = { .icon = &st::menuIconVideoChat },
		})) {
		btn->toggledChanges() | rpl::on_next([=](bool value) {
			cfg->echoCancellation = value;
			SaveAudioPreset(*cfg);
		}, btn->lifetime());
	}
	if (const auto btn = AddRow(builder, {
			.id = u"authorgram/media/audio-agc"_q,
			.title = rpl::single(u"Auto gain control"_q),
			.toggled = rpl::single(cfg->gainControl),
			.keywords = { u"audio"_q, u"gain"_q },
			.visual = { .icon = &st::menuIconVideoChat },
		})) {
		btn->toggledChanges() | rpl::on_next([=](bool value) {
			cfg->gainControl = value;
			SaveAudioPreset(*cfg);
		}, btn->lifetime());
	}
	AddRow(builder, {
		.id = u"authorgram/media/audio-bitrate"_q,
		.title = rpl::single(u"Voice Opus bitrate"_q),
		.label = bitrateText->value(),
		.onClick = [=] {
			static constexpr int kBitrates[] = { 32000, 64000, 96000, 128000 };
			auto next = kBitrates[0];
			for (size_t i = 0; i < std::size(kBitrates); ++i) {
				if (kBitrates[i] == cfg->opusBitrateBps) {
					next = kBitrates[(i + 1) % std::size(kBitrates)];
					break;
				}
			}
			cfg->opusBitrateBps = next;
			SaveAudioPreset(*cfg);
			*bitrateText = u"%1 kbps"_q.arg(next / 1000);
			if (controller) {
				controller->showToast(u"Voice bitrate: %1 kbps"_q.arg(next / 1000));
			}
		},
		.keywords = { u"audio"_q, u"bitrate"_q, u"opus"_q },
		.visual = { .icon = &st::menuIconSettings },
	});
	AddRow(builder, {
		.id = u"authorgram/media/audio-preset"_q,
		.title = rpl::single(u"Voice broadcast preset"_q),
		.label = presetText->value(),
		.onClick = [=] {
			cfg->broadcastPreset = (cfg->broadcastPreset + 1) % 3;
			SaveAudioPreset(*cfg);
			*presetText = presetLabel(cfg->broadcastPreset);
		},
		.keywords = { u"audio"_q, u"preset"_q, u"voice"_q },
		.visual = { .icon = &st::menuIconCustomize },
	});
}

const auto kMeta = BuildHelper({
	.id = MediaSection::Id(),
	.parentId = HomeId(),
	.title = Media::kSubpageTitle,
	.icon = Media::kSubpageIcon,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();
	Media::AddLayout(builder);
	AddRow(builder, {
		.id = u"authorgram/media/sticker-catalog"_q,
		.title = tr::lng_authorgram_catalog_title(),
		.onClick = [=] { ShowStickerCatalog(controller); },
		.keywords = { u"sticker"_q, u"catalog"_q },
		.visual = {
			.icon = &st::menuIconExportTheme,
			.about = tr::lng_authorgram_catalog_title_about,
		},
	});
	if (const auto btn = AddRow(builder, {
			.id = u"authorgram/media/always-hd-photos"_q,
			.title = tr::lng_authorgram_always_hd_photos(),
			.toggled = rpl::single(AuthorGram::Hooks::AlwaysSendHdPhotos()),
			.keywords = { u"hd"_q, u"photo"_q, u"quality"_q, u"large"_q },
			.visual = {
				.icon = &st::menuIconPhoto,
				.about = tr::lng_authorgram_always_hd_photos_about,
			},
		})) {
		btn->toggledChanges() | rpl::on_next([](bool value) {
			AuthorGram::Hooks::SetAlwaysSendHdPhotos(value);
		}, btn->lifetime());
	}
	AddAdvancedAudioSection(builder, controller);
});

const SectionBuildMethod MediaSection::kBuild = kMeta.build;

} // namespace

Settings::Type MediaId() {
	return MediaSection::Id();
}

} // namespace AuthorGram
