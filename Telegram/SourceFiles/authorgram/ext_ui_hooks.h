#pragma once

#include "authorgram/hooks/interface/main_menu.h"
#include "authorgram/hooks/interface/shortcuts.h"
#include "authorgram/ports/chat_settings.h"
#include "ui/widgets/menu/menu_add_action_callback.h"

#include <gsl/pointers>

#include <QtCore/QString>

#include <vector>

class HistoryItem;
class PeerData;

namespace Main {
class Session;
} // namespace Main

namespace Platform {
class Tray;
} // namespace Platform

namespace AuthorGram {
class Registry;
} // namespace AuthorGram

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace Shortcuts {
class Request;
} // namespace Shortcuts

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram::ExtUi {

void RegisterExtraModules();
void StartExtraSessionModules(gsl::not_null<Main::Session*> session);
void RegisterExtraOptions(AuthorGram::Registry &registry);
void RegisterExtraInspector();
void RegisterExtraMessageMenu();

void FillExtraHomeRows(::Settings::Builder::SectionBuilder &builder);
void FillExtraPrivacyRows(::Settings::Builder::SectionBuilder &builder);
void FillExtraMainMenu(
	gsl::not_null<Window::SessionController*> controller,
	const AuthorGram::Hooks::MainMenuAction &addAction);
void FillExtraTrayMenu(Platform::Tray &tray);
void FillExtraPeerMenu(
	const Ui::Menu::MenuCallback &addAction,
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer);
void AppendExtraChatSettingsRows(
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer,
	std::vector<AuthorGram::ChatSettingsRow> &rows);

[[nodiscard]] bool HandleExtraShortcut(gsl::not_null<Shortcuts::Request*> request);
void AppendExtraShortcuts(std::vector<AuthorGram::Hooks::ShortcutEntry> &entries);

[[nodiscard]] bool FormatExtraOwnOnlineStatus(
	gsl::not_null<Main::Session*> session,
	bool detailed,
	bool &invisibleOut,
	QString &hiddenOut);
void QueryExtraHistoryMarks(
	gsl::not_null<HistoryItem*> item,
	bool hasEditedFlag,
	bool &deletedOut,
	bool &editedOut);

} // namespace AuthorGram::ExtUi
