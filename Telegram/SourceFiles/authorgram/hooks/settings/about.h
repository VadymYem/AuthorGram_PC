#pragma once

#include <gsl/pointers>

namespace Ui {
class GenericBox;
} // namespace Ui

namespace AuthorGram {

void AboutBox(gsl::not_null<Ui::GenericBox*> box);

} // namespace AuthorGram
