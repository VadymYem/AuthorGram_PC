#pragma once

#include "base/basic_types.h"
#include "settings/settings_common.h"

#include <QtCore/QString>

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace Window {
class SessionController;
} // namespace Window

namespace AuthorGram {

[[nodiscard]] Settings::Type ConfigId();
void AddConfigButton(::Settings::Builder::SectionBuilder &builder);
void ShowImportFile(
	not_null<Window::SessionController*> controller,
	const QString &path);
void ShowImportFilePicker(not_null<Window::SessionController*> controller);
void ShowExportFilePicker(not_null<Window::SessionController*> controller);
void ShowResetDialog(not_null<Window::SessionController*> controller);

} // namespace AuthorGram
