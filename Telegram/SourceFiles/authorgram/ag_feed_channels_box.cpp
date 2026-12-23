#include "authorgram/ag_feed_channels_box.h"

#include "apiwrap.h"
#include "authorgram/ag_feed_model.h"
#include "authorgram/ag_feed_ui.h"
#include "data/data_session.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/layers/generic_box.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_widgets.h"

#include <QtCore/QMap>
#include <QtCore/QSet>

#include <algorithm>
#include <memory>
#include <set>

namespace AuthorGram::Feed {

void ShowFeedChannelsBoxImpl(
		Window::SessionController *controller,
		Fn<void()> onSaved) {
	if (!controller) {
		return;
	}
	const auto session = &controller->session();
	auto initial = LoadFeedConfig(session->userId().bare);
	const auto selectedSet = std::make_shared<std::set<uint64>>(
		initial.selectedChannels.begin(),
		initial.selectedChannels.end());
	const auto includeArchived = std::make_shared<bool>(initial.includeArchived);
	const auto keepUnsubscribed = std::make_shared<bool>(initial.keepUnsubscribedPublic);
	const auto hideFromChatList = std::make_shared<bool>(initial.hideChannelsFromChatList);
	const auto publicUsernames = std::make_shared<QMap<uint64, QString>>(
		initial.publicChannelUsernames);
	const auto removedUnsubscribed = std::make_shared<std::set<uint64>>();

	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setWidth(st::boxWideWidth);
		box->setTitle(tr::lng_authorgram_feed_channels());
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_authorgram_feed_channels_about(),
			st::boxLabel));
		Ui::AddSkip(box->verticalLayout(), 6);

		const auto searchField = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			tr::lng_dlg_filter()));
		Ui::AddSkip(box->verticalLayout(), 4);

		const auto publicField = box->addRow(object_ptr<Ui::InputField>(
			box,
			st::defaultInputField,
			tr::lng_authorgram_feed_public_hint()));
		const auto addPublicBtn = box->addRow(object_ptr<Ui::RoundButton>(
			box,
			tr::lng_authorgram_feed_add_public(),
			st::defaultBoxButton));
		addPublicBtn->setTextTransform(Ui::RoundButtonTextTransform::NoTransform);
		Ui::AddSkip(box->verticalLayout(), 4);

		const auto archivedCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_feed_include_archived(tr::now),
			*includeArchived,
			st::defaultBoxCheckbox));
		const auto keepUnsubCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_feed_keep_public(tr::now),
			*keepUnsubscribed,
			st::defaultBoxCheckbox));
		const auto hideListCheck = box->addRow(object_ptr<Ui::Checkbox>(
			box,
			tr::lng_authorgram_feed_hide_from_list(tr::now),
			*hideFromChatList,
			st::defaultBoxCheckbox));
		Ui::AddSkip(box->verticalLayout(), 6);

		const auto listWrap = box->addRow(object_ptr<Ui::VerticalLayout>(box));
		const auto rebuildRef = std::make_shared<Fn<void()>>();
		*rebuildRef = [=] {
			while (listWrap->count() > 0) {
				delete listWrap->widgetAt(0);
			}
			const auto query = searchField->getLastText().trimmed().toLower();
			const auto all = EnumerateAvailableChannels(session, *includeArchived);
			auto seenBare = std::set<uint64>();
			auto publicEntries = std::vector<AvailableChannelEntry>();
			auto joinedEntries = std::vector<AvailableChannelEntry>();

			for (const auto &entry : all) {
				seenBare.insert(entry.bare);
				if (entry.isPublicUnsubscribed) {
					if (!removedUnsubscribed->contains(entry.bare)) {
						publicEntries.push_back(entry);
					}
				} else {
					joinedEntries.push_back(entry);
				}
			}
			for (auto it = publicUsernames->constBegin();
				it != publicUsernames->constEnd();
				++it) {
				if (seenBare.contains(it.key())
					|| removedUnsubscribed->contains(it.key())) {
					continue;
				}
				seenBare.insert(it.key());
				publicEntries.push_back({
					.bare = it.key(),
					.title = u"@%1"_q.arg(it.value()),
					.username = it.value(),
					.subscribers = 0,
					.archived = false,
					.isPublicUnsubscribed = true,
				});
			}

			const auto matchesQuery = [&](const AvailableChannelEntry &entry) {
				if (query.isEmpty()) {
					return true;
				}
				return entry.title.toLower().contains(query)
					|| entry.username.toLower().contains(query)
					|| QString::number(entry.bare).contains(query);
			};

			int shown = 0;
			int publicShown = 0;
			for (const auto &entry : publicEntries) {
				if (matchesQuery(entry)) {
					++publicShown;
				}
			}
			if (publicShown > 0) {
				Ui::AddSubsectionTitle(
					listWrap,
					tr::lng_authorgram_feed_public_section());
				for (const auto &entry : publicEntries) {
					if (!matchesQuery(entry)) {
						continue;
					}
					auto label = entry.title;
					if (!entry.username.isEmpty()
						&& !label.contains(entry.username, Qt::CaseInsensitive)) {
						label += u" (@%1)"_q.arg(entry.username);
					}
					const auto row = listWrap->add(object_ptr<Ui::RpWidget>(listWrap));
					const auto cb = Ui::CreateChild<Ui::Checkbox>(
						row,
						label,
						selectedSet->contains(entry.bare),
						st::defaultBoxCheckbox);
					const auto removeBtn = Ui::CreateChild<Ui::LinkButton>(
						row,
						tr::lng_authorgram_feed_remove_channel(tr::now));
					const auto bare = entry.bare;
					cb->checkedChanges(
					) | rpl::on_next([=](bool checked) {
						if (checked) {
							selectedSet->insert(bare);
						} else {
							selectedSet->erase(bare);
						}
					}, cb->lifetime());
					removeBtn->setClickedCallback([=] {
						selectedSet->erase(bare);
						publicUsernames->remove(bare);
						removedUnsubscribed->insert(bare);
						if (*rebuildRef) {
							(*rebuildRef)();
						}
					});
					row->widthValue() | rpl::on_next([=](int w) {
						if (w <= 0) {
							return;
						}
						const auto btnW = removeBtn->width();
						const auto cbMaxW = std::max(80, w - btnW - 12);
						cb->resizeToWidth(cbMaxW);
						const auto rowH = std::max(cb->height(), removeBtn->height()) + 4;
						cb->moveToLeft(0, (rowH - cb->height()) / 2, w);
						removeBtn->moveToRight(0, (rowH - removeBtn->height()) / 2, w);
						row->resize(w, rowH);
					}, row->lifetime());
					row->show();
					++shown;
				}
				Ui::AddSkip(listWrap, 8);
			}

			int joinedShown = 0;
			for (const auto &entry : joinedEntries) {
				if (matchesQuery(entry)) {
					++joinedShown;
				}
			}
			if (joinedShown > 0) {
				if (publicShown > 0) {
					Ui::AddSubsectionTitle(
						listWrap,
						tr::lng_authorgram_feed_joined_section());
				}
				for (const auto &entry : joinedEntries) {
					if (!matchesQuery(entry)) {
						continue;
					}
					auto label = entry.title;
					if (entry.archived) {
						label += u" · "_q + tr::lng_archived_name(tr::now);
					}
					const auto cb = listWrap->add(object_ptr<Ui::Checkbox>(
						listWrap,
						label,
						selectedSet->contains(entry.bare),
						st::defaultBoxCheckbox));
					const auto bare = entry.bare;
					cb->checkedChanges(
					) | rpl::on_next([=](bool checked) {
						if (checked) {
							selectedSet->insert(bare);
						} else {
							selectedSet->erase(bare);
						}
					}, cb->lifetime());
					++shown;
				}
			}

			if (shown == 0) {
				listWrap->add(object_ptr<Ui::FlatLabel>(
					listWrap,
					tr::lng_authorgram_feed_no_channels(),
					st::boxLabel));
			}
			listWrap->resizeToWidth(listWrap->width());
		};

		addPublicBtn->setClickedCallback([=] {
			auto raw = publicField->getLastText().trimmed();
			if (raw.startsWith(u"https://t.me/"_q, Qt::CaseInsensitive)) {
				raw = raw.mid(13);
			} else if (raw.startsWith(u"http://t.me/"_q, Qt::CaseInsensitive)) {
				raw = raw.mid(12);
			} else if (raw.startsWith(u"t.me/"_q, Qt::CaseInsensitive)) {
				raw = raw.mid(5);
			}
			if (raw.startsWith(u'@')) {
				raw = raw.mid(1);
			}
			const auto slash = raw.indexOf(u'/');
			if (slash > 0) {
				raw = raw.left(slash);
			}
			const auto username = raw.trimmed();
			if (username.isEmpty()) {
				return;
			}
			addPublicBtn->setDisabled(true);
			session->api().request(MTPcontacts_ResolveUsername(
				MTP_flags(0),
				MTP_string(username),
				MTP_string()
			)).done([=](const MTPcontacts_ResolvedPeer &result) {
				addPublicBtn->setDisabled(false);
				const auto &data = result.c_contacts_resolvedPeer();
				session->data().processUsers(data.vusers());
				session->data().processChats(data.vchats());
				if (data.vpeer().type() != mtpc_peerChannel) {
					controller->showToast(tr::lng_authorgram_feed_not_public_channel(tr::now));
					return;
				}
				const auto chId = data.vpeer().c_peerChannel().vchannel_id().v;
				const auto bare = uint64(chId);
				removedUnsubscribed->erase(bare);
				publicUsernames->insert(bare, username);
				selectedSet->insert(bare);
				*keepUnsubscribed = true;
				keepUnsubCheck->setChecked(true);
				publicField->setText(QString());
				if (*rebuildRef) {
					(*rebuildRef)();
				}
			}).fail([=](const MTP::Error &) {
				addPublicBtn->setDisabled(false);
				controller->showToast(tr::lng_authorgram_feed_channel_not_found(tr::now));
			}).send();
		});

		(*rebuildRef)();
		searchField->changes() | rpl::on_next([=] {
			if (*rebuildRef) {
				(*rebuildRef)();
			}
		}, searchField->lifetime());
		archivedCheck->checkedChanges(
		) | rpl::on_next([=](bool checked) {
			*includeArchived = checked;
			if (*rebuildRef) {
				(*rebuildRef)();
			}
		}, archivedCheck->lifetime());
		keepUnsubCheck->checkedChanges(
		) | rpl::on_next([=](bool checked) {
			*keepUnsubscribed = checked;
		}, keepUnsubCheck->lifetime());
		hideListCheck->checkedChanges(
		) | rpl::on_next([=](bool checked) {
			*hideFromChatList = checked;
		}, hideListCheck->lifetime());

		box->addButton(tr::lng_settings_save(), [=] {
			auto cfg = LoadFeedConfig(session->userId().bare);
			cfg.includeArchived = *includeArchived;
			cfg.keepUnsubscribedPublic = *keepUnsubscribed;
			cfg.hideChannelsFromChatList = *hideFromChatList;
			auto nextPublic = *publicUsernames;
			for (const auto bare : *removedUnsubscribed) {
				nextPublic.remove(bare);
				selectedSet->erase(bare);
			}
			for (auto it = nextPublic.begin(); it != nextPublic.end();) {
				if (!selectedSet->contains(it.key()) && !*keepUnsubscribed) {
					it = nextPublic.erase(it);
				} else {
					++it;
				}
			}
			cfg.publicChannelUsernames = std::move(nextPublic);
			cfg.selectedChannels.assign(selectedSet->begin(), selectedSet->end());
			for (auto &cat : cfg.categories) {
				cat.channels.erase(
					std::remove_if(
						cat.channels.begin(),
						cat.channels.end(),
						[&](uint64 id) {
							return removedUnsubscribed->contains(id)
								|| !selectedSet->contains(id);
						}),
					cat.channels.end());
			}
			SaveFeedConfig(session->userId().bare, cfg);
			controller->showToast(tr::lng_settings_save(tr::now));
			box->closeBox();
			if (onSaved) {
				onSaved();
			} else {
				ShowFeedBox(controller);
			}
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	}));
}

} // namespace AuthorGram::Feed
