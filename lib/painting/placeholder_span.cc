#include "placeholder_span.h"
#include <sstream>
#include <cassert>

namespace keels {

PlaceholderSpan::PlaceholderSpan(const std::optional<PlaceholderAlignment>& alignment,
                                 const std::optional<TextBaseline>& baseline,
                                 const std::optional<std::shared_ptr<TextStyle>>& style)
    : InlineSpan(style), alignment_(alignment), baseline_(baseline) {}

void PlaceholderSpan::build(ParagraphBuilder& builder, const TextScaler& textScaler,
                            const std::vector<PlaceholderDimensions>& dimensions) {
    // Placeholder implementation; adjust when integrating with actual UI
}

bool PlaceholderSpan::visitChildren(const InlineSpanVisitor& visitor) const {
    // PlaceholderSpan has no children, so always return true (no further traversal)
    return true;
}

bool PlaceholderSpan::visitDirectChildren(const InlineSpanVisitor& visitor) const {
    // No direct children
    return true;
}

std::shared_ptr<InlineSpan> PlaceholderSpan::getSpanForPosition(const TextPosition& position) const {
    return InlineSpan::getSpanForPosition(position);
}

std::shared_ptr<InlineSpan> PlaceholderSpan::getSpanForPositionVisitor(const TextPosition& position, Accumulator& offset) const {
    if (position.getOffset() >= offset.value() && position.getOffset() < offset.value() + 1) {
        return std::make_shared<PlaceholderSpan>(*this);
    }
    offset.increment(1); // Placeholder spans occupy one code unit
    return nullptr;
}

std::string PlaceholderSpan::toPlainText(bool includeSemanticsLabels, bool includePlaceholders) const {
    std::ostringstream buffer;
    computeToPlainText(buffer, includeSemanticsLabels, includePlaceholders);
    return buffer.str();
}

std::vector<InlineSpanSemanticsInformation> PlaceholderSpan::getSemanticsInformation() const {
    std::vector<InlineSpanSemanticsInformation> collector;
    computeSemanticsInformation(collector);
    return collector;
}

void PlaceholderSpan::computeSemanticsInformation(
    std::vector<InlineSpanSemanticsInformation>& collector, std::shared_ptr<Locale>&, bool) const {
    computeSemanticsInformation(collector);
}

void PlaceholderSpan::computeSemanticsInformation(
    std::vector<InlineSpanSemanticsInformation>& collector) const {
    collector.push_back(InlineSpanSemanticsInformation::placeholder);
}

void PlaceholderSpan::computeToPlainText(std::ostringstream& buffer, bool includeSemanticsLabels, bool includePlaceholders) const {
    if (includePlaceholders) {
        buffer << static_cast<char>(kPlaceholderCodeUnit);
    }
}

int PlaceholderSpan::codeUnitAt(int index) const {
    return InlineSpan::codeUnitAt(index);
}

int PlaceholderSpan::codeUnitAtVisitor(int index, Accumulator& offset) const {
    if (index == offset.value()) {
        offset.increment(1);
        return kPlaceholderCodeUnit;
    }
    offset.increment(1);
    return -1; // Invalid index
}

bool PlaceholderSpan::debugAssertIsValid() const {
    assert(false && "Consider implementing the WidgetSpan interface instead.");
    return InlineSpan::debugAssertIsValid();
}

RenderComparison PlaceholderSpan::compareTo(const InlineSpan& other) const {
    if (this == &other) {
      return RenderComparison::IDENTICAL;
    }
    if (other.getType() != SpanType::Placeholder) {
        return RenderComparison::LAYOUT;
    }
    // Add type identifier or assume type safety
    const PlaceholderSpan* otherSpan = static_cast<const PlaceholderSpan*>(&other); // Risky without type check
    if (alignment() != otherSpan->alignment() || baseline() != otherSpan->baseline()) {
        return RenderComparison::PAINT;
    }
    return style() == otherSpan->style() ? RenderComparison::IDENTICAL : RenderComparison::METADATA;
}

void PlaceholderSpan::debugFillProperties() const {
    InlineSpan::debugFillProperties();
    // Placeholder; add debug properties for alignment and baseline when needed
}

// Whether or not this class inherits from HitTestTarget
bool PlaceholderSpan::isHitTestTarget() {
    return false;
}

} // namespace keels