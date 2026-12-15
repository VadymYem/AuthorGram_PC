#pragma once

#include <gsl/pointers>

class History;

namespace Api {
struct SendOptions;
} // namespace Api

namespace AuthorGram::Hooks {

void ApplySendOptions(
	gsl::not_null<::History*> history,
	Api::SendOptions &options);

} // namespace AuthorGram::Hooks
