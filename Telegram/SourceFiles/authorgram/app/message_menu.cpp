#include "authorgram/app/message_menu.h"

#include "authorgram/ag_bookmarks_ui.h"
#include "authorgram/ag_crypto_ui.h"
#include "authorgram/ag_lyrics_ui.h"
#include "authorgram/ag_virustotal_ui.h"
#include "authorgram/privacy/qr_scan.h"
#include "authorgram/ext_host.h"
#include "authorgram/ext_ui_hooks.h"
#include "data/data_document.h"
#include "data/data_media_types.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "authorgram/features/inspector/menu.h"
#include "authorgram/filters/hide_message_menu.h"
#include "authorgram/filters/menu.h"
#include "authorgram/menu/batch.h"
#include "authorgram/media/queue_menu.h"
#include "authorgram/media/cache.h"
#include "authorgram/menu/forward.h"
#include "authorgram/menu/buttons.h"
#include "authorgram/menu/contributors.h"
#include "authorgram/menu/media.h"
#include "authorgram/menu/rating.h"
#include "authorgram/menu/reminder.h"
#include "authorgram/menu/repeat.h"
#include "authorgram/messages/markdown_menu.h"
#include "authorgram/messages/reading_menu.h"
#include "authorgram/snapshot/snapshot.h"

namespace AuthorGram::App {
namespace {

using ItemAction = void (*)(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);

void AddItemAction(ItemAction action) {
	Menu::AddContributor([=](const Menu::Context &context) {
		if (context.item) {
			action(context.menu, context.item, context.controller);
		}
	});
}

void AddSelectionActions() {
	Menu::AddContributor([](const Menu::Context &context) {
		if (!context.item && context.selected.empty()) {
			return;
		}
		Media::InsertQueueAction(context.menu, context.item, context.controller, context.selected);
		Menu::InsertBatchActions(
			context.menu,
			context.item,
			context.controller,
			context.selected,
			context.selection);
		Snapshot::InsertAction(
			context.menu,
			context.controller,
			context.item,
			context.selected);
	});
}

void InsertVirusTotalAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	const auto media = item ? item->media() : nullptr;
	const auto doc = media ? media->document() : nullptr;
	if (!menu || !item || !controller || !doc || doc->sticker() || doc->isAnimation()) {
		return;
	}
	const auto uid = qint64(item->history()->session().userId().bare);
	if (!AuthorGram::Ext::CanUseCapability(uid, AuthorGram::Ext::Capability::VirusTotal)) {
		return;
	}
	menu->addAction(tr::lng_authorgram_vt_check_file(tr::now), [=] {
		AuthorGram::VirusTotal::CheckDocument(controller, item);
	}, &st::menuIconSearch);
}

void InsertQrAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller) {
		return;
	}
	const auto text = AuthorGram::CryptoUi::DecryptPreviewText(
		item,
		item->originalText()).text.trimmed();
	if (text.isEmpty()) {
		return;
	}
	menu->addAction(tr::lng_authorgram_qr_create(tr::now), [=] {
		const auto uid = int64_t(controller->session().userId().bare);
		AuthorGram::Privacy::ShowQrGenerator(
			controller,
			text,
			AuthorGram::Ext::CanUseCapability(
				uid,
				AuthorGram::Ext::Capability::AdvancedQr));
	}, &st::menuIconQrCode);
}

} // namespace

void RegisterMessageMenu() {
	AddItemAction(Menu::InsertQuickRatingActions);
	AddItemAction(Menu::InsertRepeatActions);
	AddItemAction(Menu::InsertForwardActions);
	AddItemAction(Menu::InsertReminderAction);
	AddItemAction(AuthorGram::Bookmarks::InsertMessageAction);
	AddItemAction(AuthorGram::Lyrics::InsertMessageAction);
	AddItemAction(InsertVirusTotalAction);
	AddItemAction(InsertQrAction);
	AddSelectionActions();
	AddItemAction(Menu::InsertMediaInfoAction);
	AddItemAction(Menu::InsertCopyAsStickerAction);
	AddItemAction(Media::InsertClearCacheAction);
	AddItemAction(Messages::InsertReadingAction);
	AddItemAction(Filters::InsertAuthorAction);
	AuthorGram::ExtUi::RegisterExtraMessageMenu();
	AddItemAction(Menu::InsertButtonDataAction);
	AddItemAction(Inspector::InsertDetailsAction);
	AddItemAction(Messages::InsertCopyMarkdownAction);
	AddItemAction(Filters::InsertHideMessageAction);
}

} // namespace AuthorGram::App
