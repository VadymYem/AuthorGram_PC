#include "authorgram/hooks/chats/folder_icons.h"

#include "authorgram/chats/options.h"
#include "ui/emoji_config.h"
#include "ui/filter_icons.h"

#include <array>

#include "styles/style_authorgram.h"

namespace AuthorGram::Chats {
namespace {

constexpr auto kPackSize = 6;
constexpr auto kFirst = int(Ui::FilterIcon::AuthorGramDesk);

[[nodiscard]] const auto &Icons() {
	static const auto result = std::array{
		Ui::FilterIcons{
			&st::authorgramFolderDesk, &st::authorgramFolderDeskActive,
			&st::authorgramFolderDeskTabs, &st::authorgramFolderDeskUserpic,
			u"🖥️"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderCalendar, &st::authorgramFolderCalendarActive,
			&st::authorgramFolderCalendarTabs, &st::authorgramFolderCalendarUserpic,
			u"📅"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderPin, &st::authorgramFolderPinActive,
			&st::authorgramFolderPinTabs, &st::authorgramFolderPinUserpic,
			u"📌"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderDocument, &st::authorgramFolderDocumentActive,
			&st::authorgramFolderDocumentTabs, &st::authorgramFolderDocumentUserpic,
			u"📄"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderTools, &st::authorgramFolderToolsActive,
			&st::authorgramFolderToolsTabs, &st::authorgramFolderToolsUserpic,
			u"🛠️"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderWrench, &st::authorgramFolderWrenchActive,
			&st::authorgramFolderWrenchTabs, &st::authorgramFolderWrenchUserpic,
			u"🔧"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderCamera, &st::authorgramFolderCameraActive,
			&st::authorgramFolderCameraTabs, &st::authorgramFolderCameraUserpic,
			u"📷"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderHeadphones, &st::authorgramFolderHeadphonesActive,
			&st::authorgramFolderHeadphonesTabs, &st::authorgramFolderHeadphonesUserpic,
			u"🎧"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderPaw, &st::authorgramFolderPawActive,
			&st::authorgramFolderPawTabs, &st::authorgramFolderPawUserpic,
			u"🐾"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderCoffee, &st::authorgramFolderCoffeeActive,
			&st::authorgramFolderCoffeeTabs, &st::authorgramFolderCoffeeUserpic,
			u"☕"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderBooks, &st::authorgramFolderBooksActive,
			&st::authorgramFolderBooksTabs, &st::authorgramFolderBooksUserpic,
			u"📚"_q,
		},
		Ui::FilterIcons{
			&st::authorgramFolderMountain, &st::authorgramFolderMountainActive,
			&st::authorgramFolderMountainTabs, &st::authorgramFolderMountainUserpic,
			u"🏔️"_q,
		},
	};
	return result;
}

} // namespace

const Ui::FilterIcons *ExtraFolderIcon(Ui::FilterIcon icon) {
	const auto index = int(icon) - kFirst;
	return (index >= 0 && index < int(Icons().size())) ? &Icons()[index] : nullptr;
}

std::optional<Ui::FilterIcon> FindExtraFolderIcon(const QString &emoji) {
	const auto parsed = Ui::Emoji::Find(emoji);
	for (auto i = 0; i != int(Icons().size()); ++i) {
		const auto &entry = Icons()[i];
		if (entry.emoji == emoji || (parsed && parsed == Ui::Emoji::Find(entry.emoji))) {
			return Ui::FilterIcon(kFirst + i);
		}
	}
	return std::nullopt;
}

std::vector<Ui::FilterIcon> FolderIconChoices(std::span<const Ui::FilterIcon> builtins) {
	auto result = std::vector<Ui::FilterIcon>(builtins.begin(), builtins.end());
	const auto pack = ForDevice().Get(kFolderIconPack);
	if (pack < 1 || pack > 2) return result;
	const auto offset = kFirst + (pack - 1) * kPackSize;
	for (auto i = 0; i != kPackSize; ++i) result.push_back(Ui::FilterIcon(offset + i));
	return result;
}

} // namespace AuthorGram::Chats
