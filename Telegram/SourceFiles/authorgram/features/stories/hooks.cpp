#include "authorgram/hooks/media/story_menu.h"

#include "authorgram/features/stories/composer.h"
#include "authorgram/features/stories/editor.h"
#include "authorgram/hooks/gen/media.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "data/data_stories.h"
#include "data/data_story.h"
#include "lang/lang_keys.h"
#include "ui/widgets/menu/menu_add_action_callback.h"
#include "styles/style_menu_icons.h"
#include "styles/style_authorgram.h"

namespace AuthorGram::Hooks::Media {

void FillStoryMenu(
		const Ui::Menu::MenuCallback &addAction,
		std::shared_ptr<ChatHelpers::Show> show,
		Data::Story *story) {
	if (!story || !StoryPosting()) {
		return;
	}
	const auto peer = story->peer();
	const auto id = story->id();
	if (peer->canEditStories()) {
		addAction(tr::lng_authorgram_story_edit(tr::now), [=] {
			AuthorGram::Stories::EditStory(show, peer, id);
		}, &st::authorgramMediaMenuIconEdit);
	} else if (story->canShare()) {
		addAction(tr::lng_authorgram_story_repost(tr::now), [=] {
			const auto found = peer->owner().stories().lookup({ peer->id, id });
			if (found) {
				AuthorGram::Stories::StartRepost(show, *found);
			}
		}, &st::mediaMenuIconShare);
	}
}

} // namespace AuthorGram::Hooks::Media
