#pragma once

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace AuthorGram::Filters {

void AddKeywordAlerts(::Settings::Builder::SectionBuilder &builder);

} // namespace AuthorGram::Filters
