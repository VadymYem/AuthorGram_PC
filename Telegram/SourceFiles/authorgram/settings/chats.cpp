#include "authorgram/settings/chats.h"

#include "authorgram/chats/cleanup.h"
#include "authorgram/chats/options.h"
#include "authorgram/hooks/chats/sort.h"
#include "authorgram/core/options.h"
#include "authorgram/settings/gen/chats_rows.h"
#include "authorgram/settings/home.h"
#include "authorgram/settings/page.h"
#include "authorgram/settings/rows.h"
#include "data/data_chat_filters.h"
#include "data/data_session.h"
#include "main/main_session.h"
#include "lang/lang_keys.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/vertical_list.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_layers.h"

#include <bit>

namespace AuthorGram {
namespace {

using namespace ::Settings;
using namespace ::Settings::Builder;

class ChatsSection final : public Page<ChatsSection> {
public:
	using Page::Page;

	[[nodiscard]] rpl::producer<QString> title() override {
		return tr::lng_authorgram_chats();
	}

	static const SectionBuildMethod kBuild;

};

QString StartupFolderLabel(not_null<Main::Session*> session) {
	auto &options = ForAccount(session);
	switch (options.Get(Chats::kStartupFolderMode)) {
	case 1: return tr::lng_authorgram_startup_folder_last(tr::now);
	case 2: {
		const auto id = options.Get(Chats::kStartupFolderId);
		const auto &list = session->data().chatsFilters().list();
		const auto found = ranges::find(list, id, &Data::ChatFilter::id);
		return found == list.end()
			? tr::lng_authorgram_preview_follow(tr::now)
			: found->titleText().text;
	}
	default: return tr::lng_authorgram_preview_follow(tr::now);
	}
}

void StartupFolderBox(
		not_null<Ui::GenericBox*> box,
		not_null<Main::Session*> session) {
	box->setTitle(tr::lng_authorgram_startup_folder());
	const auto options = &ForAccount(session);
	const auto mode = options->Get(Chats::kStartupFolderMode);
	const auto current = mode == 2
		? options->Get(Chats::kStartupFolderId) + 2
		: mode;
	const auto group = std::make_shared<Ui::RadiobuttonGroup>(current);
	for (const auto value : { 0, 1 }) {
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, group, value,
			value ? tr::lng_authorgram_startup_folder_last(tr::now)
				: tr::lng_authorgram_preview_follow(tr::now),
			st::settingsSendType), st::settingsSendTypePadding);
	}
	for (const auto &filter : session->data().chatsFilters().list()) {
		if (!filter.id()) continue;
		box->addRow(object_ptr<Ui::Radiobutton>(
			box, group, filter.id() + 2,
			tr::lng_authorgram_startup_folder_specific(tr::now)
				+ u" · "_q + filter.titleText().text,
			st::settingsSendType), st::settingsSendTypePadding);
	}
	group->setChangedCallback([=](int value) {
		if (value > 2) {
			Expects(options->Set(Chats::kStartupFolderId, value - 2));
			Expects(options->Set(Chats::kStartupFolderMode, 2));
		} else {
			Expects(options->Set(Chats::kStartupFolderMode, value));
		}
		box->closeBox();
	});
}

[[nodiscard]] QString HiddenFoldersLabel(not_null<Main::Session*> session) {
	const auto value = ForAccount(session).Get(Chats::kHiddenFolderIds);
	const auto count = value.split(u',', Qt::SkipEmptyParts).size();
	return count
		? QString::number(count)
		: tr::lng_authorgram_config_off(tr::now);
}

void HiddenFoldersBox(
		not_null<Ui::GenericBox*> box,
		not_null<Main::Session*> session) {
	box->setTitle(tr::lng_authorgram_hidden_folders());
	const auto current = ForAccount(session).Get(Chats::kHiddenFolderIds)
		.split(u',', Qt::SkipEmptyParts);
	auto checks = std::vector<std::pair<FilterId, Ui::Checkbox*>>();
	for (const auto &filter : session->data().chatsFilters().list()) {
		if (!filter.id()) {
			continue;
		}
		const auto check = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			filter.title().text.text,
			current.contains(QString::number(filter.id()))));
		checks.emplace_back(filter.id(), check);
	}
	box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		(checks.empty()
			? tr::lng_authorgram_hidden_folders_empty()
			: tr::lng_authorgram_hidden_folders_about()),
		st::boxDividerLabel));
	if (checks.empty()) {
		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
		return;
	}
	box->addButton(tr::lng_settings_save(), [=] {
		auto ids = std::vector<FilterId>();
		for (const auto &[id, check] : checks) {
			if (check->checked()) {
				ids.push_back(id);
			}
		}
		ranges::sort(ids);
		auto parts = QStringList();
		for (const auto id : ids) {
			parts.push_back(QString::number(id));
		}
		Expects(ForAccount(session).Set(
			Chats::kHiddenFolderIds,
			parts.join(u',')));
		box->closeBox();
	});
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

const auto kMeta = BuildHelper({
	.id = ChatsSection::Id(),
	.parentId = HomeId(),
	.title = Chats::kSubpageTitle,
	.icon = Chats::kSubpageIcon,
}, [](SectionBuilder &builder) {
	const auto controller = builder.controller();
	Chats::AddLayout(builder, {
		.chatSort = [&] {
			AddRow(builder, {
				.id = u"authorgram/chats/chat-sort"_q,
				.title = tr::lng_authorgram_chat_sort(),
				.label = ForDevice().Value(Chats::kChatSort)
					| rpl::map([](int value) {
						const auto count = std::popcount(unsigned(value & 15));
						return count
							? QString::number(count)
								+ tr::lng_authorgram_sort_active_suffix(tr::now)
							: tr::lng_authorgram_preview_follow(tr::now);
					}),
				.onClick = [=] { controller->show(Box(Chats::ChatSortBox)); },
				.keywords = { u"sort"_q, u"unread"_q, u"contacts"_q },
				.visual = {
					.icon = &st::menuIconReorder,
					.about = tr::lng_authorgram_chat_sort_about,
				},
			});
		},
		.startupFolderMode = [&] {
			const auto session = builder.session();
			AddRow(builder, {
				.id = u"authorgram/chats/startup-folder"_q,
				.title = tr::lng_authorgram_startup_folder(),
				.label = rpl::single(StartupFolderLabel(session)) | rpl::then(
					ForAccount(session).changes() | rpl::map([=](auto) {
						return StartupFolderLabel(session);
					})),
				.onClick = [=] {
					controller->show(Box([=](not_null<Ui::GenericBox*> box) {
						StartupFolderBox(box, session);
					}));
				},
				.keywords = { u"startup"_q, u"folder"_q },
				.visual = {
					.icon = &st::menuIconAddToFolder,
					.about = tr::lng_authorgram_startup_folder_about,
				},
			});
		},
		.hiddenFolderIds = [&] {
			const auto session = builder.session();
			AddRow(builder, {
				.id = u"authorgram/chats/hidden-folders"_q,
				.title = tr::lng_authorgram_hidden_folders(),
				.label = ForAccount(session).Value(
					Chats::kHiddenFolderIds
				) | rpl::map([=](const QString &) {
					return HiddenFoldersLabel(session);
				}),
				.onClick = [=] {
					controller->show(Box(HiddenFoldersBox, session));
				},
				.keywords = { u"folder"_q, u"hide"_q, u"tabs"_q },
				.visual = {
					.icon = &st::menuIconStealth,
					.about = tr::lng_authorgram_hidden_folders_row_about,
				},
			});
		},
		.cleanup = [&] {
			AddRow(builder, {
				.id = u"authorgram/chats/cleanup"_q,
				.title = tr::lng_authorgram_cleanup(),
				.onClick = [=] { Chats::ShowChatCleanup(controller); },
				.keywords = { u"clean"_q, u"deleted"_q, u"inactive"_q, u"bot"_q },
				.visual = {
					.icon = &st::menuIconClear,
					.about = tr::lng_authorgram_cleanup_row_about,
				},
			});
		},
	});
});

const SectionBuildMethod ChatsSection::kBuild = kMeta.build;

} // namespace

Settings::Type ChatsId() {
	return ChatsSection::Id();
}

} // namespace AuthorGram
