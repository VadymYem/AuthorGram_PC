#include "authorgram/hooks/services/web_apps.h"

#include "authorgram/hooks/gen/services.h"

namespace AuthorGram::Hooks {

QString WebAppPlatform() {
	return ServiceSettings::AndroidWebApps() ? u"android"_q : u"tdesktop"_q;
}

} // namespace AuthorGram::Hooks
