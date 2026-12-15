#pragma once

#include "base/object_ptr.h"

class QWidget;

namespace Main {
class Session;
} // namespace Main

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace Ui {
class RpWidget;
} // namespace Ui

namespace AuthorGram {

[[nodiscard]] object_ptr<Ui::RpWidget> CreateAppCover(
	QWidget *parent,
	Main::Session *session = nullptr);
void AddHomeCover(::Settings::Builder::SectionBuilder &builder);

} // namespace AuthorGram
