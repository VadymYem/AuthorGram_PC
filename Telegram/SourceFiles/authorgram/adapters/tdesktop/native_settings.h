#pragma once

#include "authorgram/ports/native_settings.h"

#include <gsl/pointers>

namespace Main { class Session; }

namespace AuthorGram::Adapters {

[[nodiscard]] QJsonObject ExportNativeSettings(gsl::not_null<Main::Session*> session);
[[nodiscard]] NativeSettingsPlan PlanNativeSettings(
	gsl::not_null<Main::Session*> session,
	const QJsonObject &values);

} // namespace AuthorGram::Adapters
