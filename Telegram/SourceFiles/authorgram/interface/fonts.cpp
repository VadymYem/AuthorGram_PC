#include "authorgram/interface/fonts.h"

#include "authorgram/interface/options.h"
#include "ui/style/style_core_font.h"

#include <QtGui/QFontDatabase>

#include <array>

namespace AuthorGram::Interface {

void StartFonts() {
	const auto fonts = std::array{
		std::pair{ ":/authorgram/fonts/unifont.otf", QChar::Script_Unknown },
		std::pair{ ":/authorgram/fonts/unifont_upper.otf", QChar::Script_Unknown },
		std::pair{ ":/authorgram/fonts/NotoSansBamum-Regular.ttf", QChar::Script_Bamum },
		std::pair{ ":/authorgram/fonts/NotoSansLinearA-Regular.ttf", QChar::Script_LinearA },
		std::pair{ ":/authorgram/fonts/NotoSansTaiTham-Regular.ttf", QChar::Script_TaiTham },
	};
	for (const auto &[file, script] : fonts) {
		const auto id = QFontDatabase::addApplicationFont(QString::fromLatin1(file));
		if (id < 0) {
			LOG(("Font Error: Could not load Unicode fallback font %1."
				).arg(QString::fromLatin1(file)));
			continue;
		}
#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
		if (script != QChar::Script_Unknown) {
			for (const auto &family : QFontDatabase::applicationFontFamilies(id)) {
				QFontDatabase::addApplicationFallbackFontFamily(script, family);
			}
		}
#endif
	}
	const auto family = ForDevice().Get(kMonospaceFont);
	style::SetCustomMonospaceFont(
		QFontDatabase::hasFamily(family) ? family : QString(),
		ForDevice().Get(kMonospaceLigatures));
}

} // namespace AuthorGram::Interface
