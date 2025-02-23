#include "inline_span.h"
#include <functional>
#include <sstream>

namespace keels {

const InlineSpanSemanticsInformation InlineSpanSemanticsInformation::placeholder =
    InlineSpanSemanticsInformation("\uFFFC", true);

InlineSpanSemanticsInformation::InlineSpanSemanticsInformation(const std::string& text,
                                                               bool isPlaceholder,
                                                               const std::optional<std::string>& semanticsLabel,
                                                               const std::vector<mocked::StringAttribute>& stringAttributes,
                                                               std::shared_ptr<GestureRecognizer> recognizer)
    : text_(text),
      semanticsLabel_(semanticsLabel),
      recognizer_(recognizer),
      isPlaceholder_(isPlaceholder),
      requiresOwnNode_(isPlaceholder || recognizer != nullptr),
      stringAttributes_(stringAttributes) {
    if (isPlaceholder_) {
        assert(text_ == "\uFFFC" && !semanticsLabel_.has_value() && recognizer_ == nullptr);
    }
}

bool InlineSpanSemanticsInformation::operator==(const InlineSpanSemanticsInformation& other) const {
    if (stringAttributes_.size() != other.stringAttributes_.size()) return false;
    for (size_t i = 0; i < stringAttributes_.size(); ++i) {
        if (stringAttributes_[i] != other.stringAttributes_[i]) return false;
    }
    return text_ == other.text_ &&
           semanticsLabel_ == other.semanticsLabel_ &&
           recognizer_ == other.recognizer_ &&
           isPlaceholder_ == other.isPlaceholder_;
}

std::size_t InlineSpanSemanticsInformation::hashCode() const {
    std::size_t hash = std::hash<std::string>{}(text_) ^
                       (semanticsLabel_.has_value() ? std::hash<std::string>{}(semanticsLabel_.value()) : 0) ^
                       std::hash<std::shared_ptr<GestureRecognizer>>{}(recognizer_) ^
                       std::hash<bool>{}(isPlaceholder_);
    for (const auto& attr : stringAttributes_) {
        hash ^= attr.hashCode();
    }
    return hash;
}

std::string InlineSpanSemanticsInformation::toString() const {
    std::ostringstream oss;
    oss << "InlineSpanSemanticsInformation{text: " << text_;
    if (semanticsLabel_.has_value()) {
        oss << ", semanticsLabel: " << semanticsLabel_.value();
    }
    oss << ", recognizer: " << (recognizer_ ? "true" : "false") << "}";
    return oss.str();
}

InlineSpan::InlineSpan(const std::optional<std::shared_ptr<TextStyle>>& style)
    : style_(style) {}

std::shared_ptr<InlineSpan> InlineSpan::getSpanForPosition(const mocked::TextPosition& position) const {
    assert(debugAssertIsValid());
    Accumulator offset;
    std::shared_ptr<InlineSpan> result;
    visitChildren([&](std::shared_ptr<InlineSpan> span) {
        result = span->getSpanForPositionVisitor(position, offset);
        return result == nullptr;
    });
    return result;
}

std::string InlineSpan::toPlainText(bool includeSemanticsLabels, bool includePlaceholders) const {
    std::ostringstream buffer;
    computeToPlainText(buffer, includeSemanticsLabels, includePlaceholders);
    return buffer.str();
}

std::vector<InlineSpanSemanticsInformation> InlineSpan::getSemanticsInformation() const {
    std::vector<InlineSpanSemanticsInformation> collector;
    computeSemanticsInformation(collector);
    return collector;
}

int InlineSpan::codeUnitAt(int index) const {
    if (index < 0) return -1; // Dart returns null; C++ uses -1 for invalid
    Accumulator offset;
    int result = -1;
    visitChildren([&](std::shared_ptr<InlineSpan> span) {
        result = span->codeUnitAtVisitor(index, offset);
        return result == -1;
    });
    return result;
}

bool InlineSpan::debugAssertIsValid() const {
    return true;
}

bool InlineSpan::operator==(const InlineSpan& other) const {
    if (this == &other) return true;
    // Removed typeid check to avoid RTTI; rely on virtual methods or type safety
    return style_ == other.style_;
}

std::size_t InlineSpan::hashCode() const {
    // Simplified hash; implement TextStyle::hashCode if needed
    // return style_.has_value() ? std::hash<std::size_t>{}(style_.value()->fontSize()) : 0;
    // fix me
    return 0;
}

void InlineSpan::debugFillProperties() const {
    // Placeholder; implement as needed for debugging
}

} // namespace keels