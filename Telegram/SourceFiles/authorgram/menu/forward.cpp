#include "authorgram/menu/forward.h"

#include "authorgram/hooks/menu/actions.h"
#include "authorgram/menu/model.h"

#include "api/api_common.h"
#include "api/api_sending.h"
#include "apiwrap.h"
#include "data/data_document.h"
#include "data/data_media_types.h"
#include "data/data_photo.h"
#include "data/data_session.h"
#include "data/data_thread.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/layers/generic_box.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_peer_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"

#include <QtGui/QGuiApplication>

namespace AuthorGram::Menu {
namespace {

void Forward(
		not_null<Window::SessionController*> controller,
		FullMsgId id,
		Data::ForwardOptions options,
		bool saved) {
	const auto item = controller->session().data().message(id);
	if (!item || !item->allowsForward() || item->isLocal()) {
		return;
	}
	auto &data = item->history()->owner();
	auto ids = data.itemOrItsGroup(item);
	if (ranges::any_of(ids, [&](FullMsgId id) {
		const auto item = data.message(id);
		return !item || item->isLocal() || !item->allowsForward();
	})) {
		return;
	}
	auto draft = Data::ForwardDraft{ .ids = std::move(ids), .options = options };
	if (saved) {
		Window::ForwardToSelf(controller->uiShow(), draft);
	} else {
		Window::ShowForwardMessagesBox(controller, std::move(draft));
	}
}

void ShowEditAndForwardBox(
		not_null<Window::SessionController*> controller,
		FullMsgId id) {
	const auto item = controller->session().data().message(id);
	if (!item || !item->allowsForward() || item->isLocal()) {
		return;
	}
	const auto media = item->media();
	const auto photo = media ? media->photo() : nullptr;
	const auto document = media ? media->document() : nullptr;
	const auto isSingleSupported = !media || photo || document;
	if (!isSingleSupported) {
		return;
	}
	const auto hasMedia = (media != nullptr);
	const auto initial = item->originalText();
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(tr::lng_authorgram_forward_edit());
		const auto field = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			Ui::InputField::Mode::MultiLine,
			tr::lng_message_ph(),
			initial.text));
		field->setMaxLength(4096);
		box->setFocusCallback([=] { field->setFocusFast(); });
		const auto proceed = crl::guard(controller, [=] {
			const auto editedText = field->getTextWithAppliedMarkdown();
			if (!hasMedia && editedText.text.trimmed().isEmpty()) {
				field->showError();
				return;
			}
			box->closeBox();
			Window::ShowChooseRecipientBox(
				controller,
				crl::guard(controller, [=](not_null<Data::Thread*> thread) {
					const auto current = controller->session().data().message(id);
					if (hasMedia && !current) {
						return false;
					}
					const auto curMedia = current ? current->media() : nullptr;
					const auto curPhoto = curMedia ? curMedia->photo() : nullptr;
					const auto curDoc = curMedia ? curMedia->document() : nullptr;
					const auto history = thread->owningHistory();
					auto message = Api::MessageToSend(
						Api::SendAction(history));
					message.textWithTags = editedText;
					if (curPhoto) {
						Api::SendExistingPhoto(std::move(message), curPhoto);
					} else if (curDoc) {
						Api::SendExistingDocument(std::move(message), curDoc);
					} else {
						controller->session().api().sendMessage(
							std::move(message));
					}
					controller->showThread(
						thread,
						ShowAtUnreadMsgId,
						Window::SectionShow::Way::ClearStack);
					return true;
				}),
				tr::lng_authorgram_forward_edit());
		});
		box->addButton(tr::lng_authorgram_forward_edit_send(), proceed);
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

void Fill(
		not_null<Ui::PopupMenu*> submenu,
		not_null<Window::SessionController*> controller,
		FullMsgId id,
		bool saved) {
	for (const auto option : {
			Data::ForwardOptions::PreserveInfo,
			Data::ForwardOptions::NoSenderNames,
			Data::ForwardOptions::NoNamesAndCaptions }) {
		const auto title = (option == Data::ForwardOptions::PreserveInfo)
			? tr::lng_authorgram_forward_original(tr::now)
			: (option == Data::ForwardOptions::NoSenderNames)
			? tr::lng_authorgram_forward_no_sender(tr::now)
			: tr::lng_authorgram_forward_no_caption(tr::now);
		submenu->addAction(title, crl::guard(controller, [=] {
			Forward(controller, id, option, saved);
		}), &st::menuIconForward);
	}
	if (!saved) {
		submenu->addAction(
			tr::lng_authorgram_forward_edit(tr::now),
			crl::guard(controller, [=] {
				ShowEditAndForwardBox(controller, id);
			}),
			&st::menuIconEdit);
	}
}

} // namespace

void InsertForwardActions(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller || !item->allowsForward()
		|| item->isService() || item->isLocal()) {
		return;
	}
	const auto showOptions = Visible(ReadVisibility(ForDevice().Get(kMenuConfig),
		ActionId::ForwardWithoutQuote), QGuiApplication::keyboardModifiers() & Qt::AltModifier);
	for (const auto &action : menu->items()) {
		if (action->text() == tr::lng_context_forward_msg(tr::now)) {
			const auto submenu = menu->ensureSubmenu(action.get(), menu->st());
			if (showOptions) {
				Fill(submenu, controller, item->fullId(), false);
			} else {
				const auto id = item->fullId();
				submenu->addAction(
					tr::lng_authorgram_forward_edit(tr::now),
					crl::guard(controller, [=] {
						ShowEditAndForwardBox(controller, id);
					}),
					&st::menuIconEdit);
			}
			break;
		}
	}
	const auto action = menu->addAction(
		tr::lng_authorgram_forward_saved(tr::now),
		[] {},
		&st::menuIconSavedMessages);
	Tag(action, ActionId::ForwardToSaved);
	Fill(menu->ensureSubmenu(action, menu->st()), controller, item->fullId(), true);
}

} // namespace AuthorGram::Menu
