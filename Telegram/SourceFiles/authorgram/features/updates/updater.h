#pragma once

#include "base/basic_types.h"
#include "authorgram/features/updates/checker.h"

#include <gsl/pointers>

namespace Window {
class Controller;
} // namespace Window

namespace AuthorGram::Updates {

[[nodiscard]] bool CanSelfUpdate(const AvailableUpdate &update);
void ShowUpdateDialog(
	gsl::not_null<Window::Controller*> window,
	const AvailableUpdate &update);
void DownloadAndInstall(
	const AvailableUpdate &update,
	Fn<void(int percent)> onProgress,
	Fn<void(QString error)> onFinished);

} // namespace AuthorGram::Updates
