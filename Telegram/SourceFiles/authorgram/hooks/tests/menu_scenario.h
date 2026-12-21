#pragma once

#ifdef _DEBUG

#include <gsl/pointers>

namespace Test {
class Runner;
} // namespace Test

namespace AuthorGram::Tests {

void AppendMenuScenario(gsl::not_null<Test::Runner*> runner);

} // namespace AuthorGram::Tests

#endif // _DEBUG
