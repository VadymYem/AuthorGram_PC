#include "authorgram/hooks/chats/promotions.h"

#include "authorgram/ext_host.h"
#include "core/application.h"
#include "dialogs/suggestions/suggestion.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "authorgram/chats/options.h"

namespace AuthorGram::Chats {
namespace {

[[nodiscard]] bool HasSpyAccess() {
	if (!Core::App().domain().started()) {
		return false;
	}
	auto &active = Core::App().domain().active();
	if (!active.sessionExists()) {
		return false;
	}
	return AuthorGram::Ext::CanUseSpy(
		qint64(active.session().userId().bare));
}

} // namespace

bool HideSponsoredMessages() {
	return HasSpyAccess() && ForDevice().Get(kHideSponsoredMessages);
}

bool HideProxySponsor() {
	return HasSpyAccess() && ForDevice().Get(kHideProxySponsor);
}

bool HideSuggestion(Dialogs::TopBarSuggestions::Priority priority) {
	using Priority = Dialogs::TopBarSuggestions::Priority;
	switch (priority) {
	case Priority::BirthdaySetup:
	case Priority::BirthdayContacts:
		return ForDevice().Get(kHideBirthdaySuggestions);
	case Priority::PremiumOffer:
	case Priority::PremiumGrace:
	case Priority::LowCreditsSubs:
	case Priority::CustomPromo:
	case Priority::GiftAuctions:
		return ForDevice().Get(kHidePremiumPromotions);
	default:
		return false;
	}
}

} // namespace AuthorGram::Chats
