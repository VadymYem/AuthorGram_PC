#include "authorgram/menu/contributors.h"

namespace AuthorGram::Menu {
namespace {

[[nodiscard]] std::vector<Contributor> &Contributors() {
	static auto result = std::vector<Contributor>();
	return result;
}

} // namespace

void AddContributor(Contributor contributor) {
	Contributors().push_back(std::move(contributor));
}

void Contribute(const Context &context) {
	for (const auto &contributor : Contributors()) {
		contributor(context);
	}
}

} // namespace AuthorGram::Menu
