#include "inline_span.h"
#include <functional>
namespace keels {
const InlineSpanSemanticsInformation InlineSpanSemanticsInformation::placeholder = InlineSpanSemanticsInformation("\uFFFC", true);

InlineSpanSemanticsInformation::InlineSpanSemanticsInformation(const std::string& text, bool isPlaceholder,
                                                               const std::string& semanticsLabel,
                                                               const std::vector<StringAttribute>& stringAttributes,
                                                               std::shared_ptr<GestureRecognizer> recognizer)
    : text(text), semanticsLabel(semanticsLabel), recognizer(recognizer), isPlaceholder(isPlaceholder),
      requiresOwnNode(isPlaceholder || recognizer != nullptr), stringAttributes(stringAttributes) {
    if (isPlaceholder) {
        assert(text == "\uFFFC" && semanticsLabel.empty() && recognizer == nullptr);
    }
}

bool InlineSpanSemanticsInformation::operator==(const InlineSpanSemanticsInformation& other) const {
    return text == other.text &&
           semanticsLabel == other.semanticsLabel &&
           recognizer == other.recognizer &&
           isPlaceholder == other.isPlaceholder &&
           stringAttributes == other.stringAttributes;
}

bool InlineSpanSemanticsInformation::operator!=(const InlineSpanSemanticsInformation& other) const {
    return !(*this == other);
}

std::size_t InlineSpanSemanticsInformation::hashCode() const {
    std::size_t hash = std::hash<std::string>()(text) ^
                       std::hash<std::string>()(semanticsLabel) ^
                       std::hash<std::shared_ptr<GestureRecognizer>>()(recognizer) ^
                       std::hash<bool>()(isPlaceholder);

    for (const auto& attr : stringAttributes) {
        hash ^= attr.hashCode();
    }

    return hash;
}

std::string InlineSpanSemanticsInformation::toString() const {
    return "InlineSpanSemanticsInformation{text: " + text + ", semanticsLabel: " + semanticsLabel + ", recognizer: " + (recognizer ? "true" : "false") + "}";
}

InlineSpan::InlineSpan(const std::shared_ptr<TextStyle>& style)
    : style(style) {}

bool InlineSpan::operator==(const InlineSpan& other) const {
    return style == other.style;
}

bool InlineSpan::operator!=(const InlineSpan& other) const {
    return !(*this == other);
}

std::size_t InlineSpan::hashCode() const {
    return std::hash<std::shared_ptr<TextStyle>>()(style);
}

void InlineSpan::debugFillProperties() {
    // TODO Implementation here
}
} // namespace keels