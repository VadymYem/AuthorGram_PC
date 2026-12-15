#pragma once

namespace Settings::Builder {
class SectionBuilder;
} // namespace Settings::Builder

namespace AuthorGram::Interface {

void AddQuietHours(::Settings::Builder::SectionBuilder &builder);

} // namespace AuthorGram::Interface
