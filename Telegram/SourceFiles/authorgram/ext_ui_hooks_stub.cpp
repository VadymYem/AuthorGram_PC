#include "authorgram/ext_ui_hooks.h"

#include "authorgram/hooks/interface/main_menu.h"
#include "authorgram/hooks/interface/shortcuts.h"

namespace AuthorGram::ExtUi {

void RegisterExtraModules() {
}

void StartExtraSessionModules(gsl::not_null<Main::Session*>) {
}

void RegisterExtraOptions(AuthorGram::Registry &) {
}

void RegisterExtraInspector() {
}

void RegisterExtraMessageMenu() {
}

void FillExtraHomeRows(::Settings::Builder::SectionBuilder &) {
}

void FillExtraPrivacyRows(::Settings::Builder::SectionBuilder &) {
}

void FillExtraMainMenu(
		gsl::not_null<Window::SessionController*>,
		const AuthorGram::Hooks::MainMenuAction &) {
}

void FillExtraTrayMenu(Platform::Tray &) {
}

void FillExtraPeerMenu(
		const Ui::Menu::MenuCallback &,
		gsl::not_null<Window::SessionController*>,
		gsl::not_null<PeerData*>) {
}

void AppendExtraChatSettingsRows(
		gsl::not_null<Window::SessionController*>,
		gsl::not_null<PeerData*>,
		std::vector<AuthorGram::ChatSettingsRow> &) {
}

bool HandleExtraShortcut(gsl::not_null<Shortcuts::Request*>) {
	return false;
}

void AppendExtraShortcuts(std::vector<AuthorGram::Hooks::ShortcutEntry> &) {
}

bool FormatExtraOwnOnlineStatus(
		gsl::not_null<Main::Session*>,
		bool,
		bool &invisibleOut,
		QString &hiddenOut) {
	invisibleOut = false;
	hiddenOut.clear();
	return false;
}

void QueryExtraHistoryMarks(
		gsl::not_null<HistoryItem*>,
		bool,
		bool &deletedOut,
		bool &editedOut) {
	deletedOut = false;
	editedOut = false;
}

} // namespace AuthorGram::ExtUi
