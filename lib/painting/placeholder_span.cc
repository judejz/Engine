#include "placeholder_span.h"

namespace flutter {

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

// void PlaceholderSpan::debugFillProperties(DiagnosticPropertiesBuilder* properties) {
//   InlineSpan::debugFillProperties(properties);

//   properties->add(EnumProperty<Alignment>("alignment", alignment_, Alignment::Bottom));
//   properties->add(EnumProperty<TextBaseline>("baseline", baseline_, nullptr));
// }

// bool PlaceholderSpan::debugAssertIsValid() {
//   assert(false, "Consider implementing the WidgetSpan interface instead.");
//   return InlineSpan::debugAssertIsValid();
// }

}  // namespace flutter