#pragma once

namespace Main {
class SessionShow;
} // namespace Main

namespace AuthorGram::Network {

void SortProxiesByLatency(std::shared_ptr<Main::SessionShow> show);
void RemoveUnavailableProxies(std::shared_ptr<Main::SessionShow> show);

} // namespace AuthorGram::Network
