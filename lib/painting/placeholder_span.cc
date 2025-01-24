#include "placeholder_span.h"

namespace keels {

PlaceholderSpan::PlaceholderSpan(Alignment alignment, const TextBaseline* baseline, const TextStyle* style)
    : alignment_(alignment), baseline_(baseline), style_(style) {}

void PlaceholderSpan::computeToPlainText(std::stringstream& buffer, bool includeSemanticsLabels, bool includePlaceholders) {
  if (includePlaceholders) {
     buffer << static_cast<char>(placeholderCodeUnit);
  }
}

void PlaceholderSpan::computeSemanticsInformation(std::vector<InlineSpanSemanticsInformation>& collector) {
  collector.emplace_back(InlineSpanSemanticsInformation::placeholder);
}
}  // namespace keels