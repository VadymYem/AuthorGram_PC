#pragma once

#include <memory>

namespace Ui {
class Show;
} // namespace Ui

namespace AuthorGram::Network {

void UpdateProxySubscription(std::shared_ptr<Ui::Show> show);

} // namespace AuthorGram::Network
