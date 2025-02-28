#include "text_painter.h"
#include <iostream>
#include <functional>

namespace keels {
const PlaceholderDimensions PlaceholderDimensions::empty = PlaceholderDimensions({0.0, 0.0}, PlaceholderAlignment::BOTTOM);
PlaceholderDimensions::PlaceholderDimensions(
    Size size,
    PlaceholderAlignment alignment,
    double baselineOffset,
    TextBaseline baseline
) : size(size), alignment(alignment), baselineOffset(baselineOffset), baseline(baseline) {}

bool PlaceholderDimensions::operator==(const PlaceholderDimensions& other) const {
    return size.width() == other.size.width() &&
           size.height() == other.size.height() &&
           alignment == other.alignment &&
           baselineOffset == other.baselineOffset &&
           baseline == other.baseline;
}

bool PlaceholderDimensions::operator!=(const PlaceholderDimensions& other) const {
    return !(*this == other);
}

size_t PlaceholderDimensions::hash() const {
    size_t result = 17;
    result = 31 * result + std::hash<double>()(size.width());
    result = 31 * result + std::hash<double>()(size.height());
    result = 31 * result + static_cast<int>(alignment);
    result = 31 * result + std::hash<double>()(baselineOffset);
    result = 31 * result + static_cast<int>(baseline);
    return result;
}

std::string PlaceholderDimensions::toString() const {
    switch (alignment) {
        case PlaceholderAlignment::BASELINE:
            return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " + std::to_string(size.height()) + ", " + "baseline(" + std::to_string(baselineOffset) + " from top))";
        case PlaceholderAlignment::ABOVE_BASELINE:
        case PlaceholderAlignment::BELOW_BASELINE:
        case PlaceholderAlignment::TOP:
        case PlaceholderAlignment::BOTTOM:
        case PlaceholderAlignment::MIDDLE:
            return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " + std::to_string(size.height()) + ", " + "alignment)";
        default:
            return "PlaceholderDimensions(unknown)";
    }
}

void TextPainter::dispose() {
    // [TODO]
}

std::shared_ptr<InlineSpan> TextPainter::getText() {
    return _text;
}

void TextPainter::setText(std::shared_ptr<InlineSpan> value) {
    // [TODO] 需要完善，当前只是简单mock
    _text = value;
}

std::shared_ptr<TextAlign> TextPainter::getTextAlign() {
    return _textAlign;
}

void TextPainter::setTextAlign(std::shared_ptr<TextAlign> value) {
    // [TODO] 需要完善，当前只是简单mock
    _textAlign = value;
}

TextDirection TextPainter::getTextDirection() {
    return _textDirection;
}

void TextPainter::setTextDirection(TextDirection value) {
    // [TODO] 需要完善，当前只是简单mock
    _textDirection = value;
}

std::optional<std::string> TextPainter::getEllipsis() {
    return _ellipsis;
}

void TextPainter::setEllipsis(std::optional<std::string> value) {
    // [TODO] 需要完善，当前只是简单mock
    _ellipsis = value;
}

double TextPainter::getTextScaleFactor() {
    return getTextScaler()->getTextScaleFactor();
}

std::shared_ptr<TextScaler> TextPainter::getTextScaler() {
    return _textScaler;
}

void TextPainter::setTextScaler(std::shared_ptr<TextScaler> value) {
    // [TODO] 需要完善，当前只是简单mock
    _textScaler = value;
}

std::optional<int64_t> TextPainter::getMaxLines() {
    return _maxLines;
}

void TextPainter::setMaxLines(std::optional<int64_t> value) {
    // [TODO] 需要完善，当前只是简单mock
    _maxLines = value;
}

std::shared_ptr<Locale> TextPainter::getLocale() {
    return _locale;
}

void TextPainter::setLocale(std::shared_ptr<Locale> value) {
    // [TODO] 需要完善，当前只是简单mock
    _locale = value;
}

std::shared_ptr<StrutStyle> TextPainter::getStrutStyle() {
    return _strutStyle;
}

void TextPainter::setStrutStyle(std::shared_ptr<StrutStyle> value) {
    // [TODO] 需要完善，当前只是简单mock
    _strutStyle = value;
}

std::shared_ptr<TextWidthBasis> TextPainter::getTextWidthBasis() {
    return _textWidthBasis;
}

void TextPainter::setTextWidthBasis(std::shared_ptr<TextWidthBasis> value) {
    // [TODO] 需要完善，当前只是简单mock
    _textWidthBasis = value;
}

std::shared_ptr<TextHeightBehavior> TextPainter::getTextHeightBehavior() {
    return _textHeightBehavior;
}

void TextPainter::setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value) {
    // [TODO] 需要完善，当前只是简单mock
    _textHeightBehavior = value;
}

void TextPainter::setPlaceholderDimensions(std::vector<PlaceholderDimensions>) {
    // [TODO]
}

void TextPainter::layout(double minWidth, double maxWidth) {
    // [TODO]
}
} // namespace keels