#pragma once

namespace Ui { class InputField; }
namespace Window { class SessionController; }

namespace AuthorGram::Chats {

void AttachChatListTools(
	gsl::not_null<Ui::InputField*> field,
	gsl::not_null<Window::SessionController*> controller);

} // namespace AuthorGram::Chats
