#pragma once

namespace Ui {
class VerticalLayout;
} // namespace Ui

namespace AuthorGram {

void GuardSettings(not_null<Ui::VerticalLayout*> content, Fn<void()> build);
void StartSettingsLock();

} // namespace AuthorGram
