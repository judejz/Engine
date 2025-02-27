#include "text_painter.h"
#include <functional>
#include <iostream>

namespace keels {
const PlaceholderDimensions PlaceholderDimensions::empty =
    PlaceholderDimensions({0.0, 0.0}, PlaceholderAlignment::BOTTOM);
PlaceholderDimensions::PlaceholderDimensions(Size size,
                                             PlaceholderAlignment alignment,
                                             double baselineOffset,
                                             TextBaseline baseline)
    : size(size),
      alignment(alignment),
      baselineOffset(baselineOffset),
      baseline(baseline) {}

bool PlaceholderDimensions::operator==(
    const PlaceholderDimensions& other) const {
  return size.width() == other.size.width() &&
         size.height() == other.size.height() && alignment == other.alignment &&
         baselineOffset == other.baselineOffset && baseline == other.baseline;
}

bool PlaceholderDimensions::operator!=(
    const PlaceholderDimensions& other) const {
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
      return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " +
             std::to_string(size.height()) + ", " + "baseline(" +
             std::to_string(baselineOffset) + " from top))";
    case PlaceholderAlignment::ABOVE_BASELINE:
    case PlaceholderAlignment::BELOW_BASELINE:
    case PlaceholderAlignment::TOP:
    case PlaceholderAlignment::BOTTOM:
    case PlaceholderAlignment::MIDDLE:
      return "PlaceholderDimensions(" + std::to_string(size.width()) + ", " +
             std::to_string(size.height()) + ", " + "alignment)";
    default:
      return "PlaceholderDimensions(unknown)";
  }
}

LineCaretMetrics::LineCaretMetrics(Offset off, TextDirection dir)
    : offset(off), writingDirection(dir) {}

LineCaretMetrics LineCaretMetrics::shift(const Offset& delta) const {
  if (delta == Offset()) {
    return *this;
  }
  return LineCaretMetrics(offset + delta, writingDirection);
}

_TextLayout::_TextLayout(std::shared_ptr<Paragraph> paragraph,
                         TextDirection writingDirection,
                         const std::string& rawString)
    : paragraph(paragraph),
      writingDirection(writingDirection),
      rawString(rawString) {}

double _TextLayout::getDistanceToBaseline(TextBaseline baseline) const {
  switch (baseline) {
    case TextBaseline::ALPHABETIC:
      return paragraph->alphabeticBaseline();
    case TextBaseline::IDEOGRAPHIC:
      return paragraph->ideographicBaseline();
  }
  // Default should not reach here
  return 0.0;
}

LineCaretMetrics _TextLayout::getEndOfTextCaretMetrics() const {
  if (originalEndOfTextCaretMetrics) {
    return *originalEndOfTextCaretMetrics;
  }
  originalEndOfTextCaretMetrics = computeEndOfTextCaretAnchorOffset();
  return *originalEndOfTextCaretMetrics;
}

LineCaretMetrics _TextLayout::computeEndOfTextCaretAnchorOffset() const {
  int lastLineIndex = paragraph->getNumberOfLines() - 1;
  assert(lastLineIndex >= 0);
  std::shared_ptr<LineMetrics> lineMetricsOpt =
      paragraph->getLineMetricsAt2(lastLineIndex);
  assert(lineMetricsOpt);
  LineMetrics lineMetrics = *lineMetricsOpt;
  // SkParagraph currently treats " " and "\t" as white spaces. Trailing white
  // spaces don't contribute to the line width and thus require special handling
  // when they're present.
  // Luckily they have the same bidi embedding level as the paragraph as per
  // https://unicode.org/reports/tr9/#L1, so we can anchor the caret to the
  // last logical trailing space.
  bool hasTrailingSpaces = false;
  switch (rawString.back()) {
    case 0x9:   // horizontal tab
    case 0x20:  // space
      hasTrailingSpaces = true;
      break;
    default:
      hasTrailingSpaces = false;
      break;
  }
  double baseline = lineMetrics.baseline;
  double dx;
  std::shared_ptr<keels::GlyphInfo> lastGlyphOpt =
      paragraph->getGlyphInfoAt2(rawString.length() - 1);
  // TODO(LongCatIsLooong): handle the case where maxLine is set to non-null
  // and the last line ends with trailing whitespaces.
  if (hasTrailingSpaces && lastGlyphOpt) {
    Rect glyphBounds = lastGlyphOpt->graphemeClusterLayoutBounds;
    assert(!glyphBounds.isEmpty());
    switch (writingDirection) {
      case TextDirection::LTR:
        dx = glyphBounds.right;
        break;
      case TextDirection::RTL:
        dx = glyphBounds.left;
        break;
    }
  } else {
    switch (writingDirection) {
      case TextDirection::LTR:
        dx = lineMetrics.left + lineMetrics.width;
        break;
      case TextDirection::RTL:
        dx = lineMetrics.left;
        break;
    }
  }
  return LineCaretMetrics(Offset(dx, baseline), writingDirection);
}

double _TextLayout::contentWidthFor(double minWidth,
                                    double maxWidth,
                                    TextWidthBasis widthBasis) const {
  return clampDouble(widthBasis == TextWidthBasis::LONGEST_LINE
                         ? getLongestLine()
                         : getMaxIntrinsicLineExtent(),
                     minWidth, maxWidth);
}

Offset TextPainterLayoutCacheWithOffset::getPaintOffset() const {
  if (textAlignment == 0) {
    return Offset::zero;
  }
  if (!std::isfinite(getParagraph()->width())) {
    return Offset(std::numeric_limits<double>::infinity(), 0.0);
  }
  double dx = textAlignment * (contentWidth - getParagraph()->width());
  assert(!std::isnan(dx));
  return Offset(dx, 0.0);
}

std::shared_ptr<Paragraph> TextPainterLayoutCacheWithOffset::getParagraph()
    const {
  return layout->paragraph;
}

bool TextPainterLayoutCacheWithOffset::resizeToFit(double minWidth,
                                                   double maxWidth,
                                                   TextWidthBasis widthBasis) {
  assert(std::isfinite(layout->getMaxIntrinsicLineExtent()));
  assert(minWidth <= maxWidth);

  if (maxWidth == contentWidth && minWidth == contentWidth) {
    contentWidth = layout->contentWidthFor(minWidth, maxWidth, widthBasis);
    return true;
  }

  // Special case:
  // When the paint offset and the paragraph width are both +∞, it's likely
  // that the text layout engine skipped layout because there weren't anything
  // to paint. Always try to re-compute the text layout.
  if (!std::isfinite(getPaintOffset().dx()) &&
      !std::isfinite(getParagraph()->width()) && std::isfinite(minWidth)) {
    assert(getPaintOffset().dx() == std::numeric_limits<double>::infinity());
    assert(getParagraph()->width() == std::numeric_limits<double>::infinity());
    return false;
  }

  double maxIntrinsicWidth = getParagraph()->maxIntrinsicWidth();
  // Skip line breaking if the input width remains the same, of there will be
  // no soft breaks.
  bool skipLineBreaking =
      maxWidth ==
          layoutMaxWidth  // Same input max width so relayout is unnecessary.
      || ((getParagraph()->width() - maxIntrinsicWidth) >
              -precisionErrorTolerance &&
          (maxWidth - maxIntrinsicWidth) > -precisionErrorTolerance);
  if (skipLineBreaking) {
    // Adjust the content width in case the TextWidthBasis changed.
    contentWidth = layout->contentWidthFor(minWidth, maxWidth, widthBasis);
    return true;
  }
  return false;
}

std::vector<TextBox>
TextPainterLayoutCacheWithOffset::getInlinePlaceholderBoxes() {
  if (!cachedInlinePlaceholderBoxes) {
    cachedInlinePlaceholderBoxes =
        _decodeTextBoxes(getParagraph()->getRectsForPlaceholders2());
  }
  return *cachedInlinePlaceholderBoxes;
}

std::vector<LineMetrics> TextPainterLayoutCacheWithOffset::getLineMetrics() {
  if (!cachedLineMetrics) {
    cachedLineMetrics =
        _computeLineMetrics(getParagraph()->computeLineMetrics2());
  }
  return *cachedLineMetrics;
}

TextPainter::TextPainter(
    std::shared_ptr<InlineSpan> text,
    TextAlign textAlign,
    std::shared_ptr<TextDirection> textDirection,
    double textScaleFactor,
    std::shared_ptr<TextScaler> textScaler,
    std::shared_ptr<int64_t> maxLines,
    std::shared_ptr<std::string> ellipsis,
    std::shared_ptr<Locale> locale,
    std::shared_ptr<StrutStyle> strutStyle,
    TextWidthBasis textWidthBasis,
    std::shared_ptr<TextHeightBehavior> textHeightBehavior,
    const std::optional<std::vector<std::shared_ptr<PlaceholderDimensions>>>
        placeholderDimensions)
    : text_(text),
      textAlign_(textAlign),
      textDirection_(textDirection),
      textScaler_(textScaleFactor == 1.0
                      ? textScaler
                      : LinearTextScaler::linear(textScaleFactor)),
      maxLines_(maxLines),
      ellipsis_(ellipsis),
      locale_(locale),
      strutStyle_(strutStyle),
      textWidthBasis_(textWidthBasis),
      textHeightBehavior_(textHeightBehavior),
      placeholderDimensions_(placeholderDimensions) {
  assert((text_ == nullptr) || text_->debugAssertIsValid());
  assert((maxLines_ == nullptr) || (*maxLines_ > 0));
  assert((textScaleFactor == 1.0) || !textScaler_->isNoScaling());

  if (kFlutterMemoryAllocationsEnabled) {
    // TODO 待适配 foundation/memoty_allocations.h 的 class
    // FlutterMemoryAllocations dispatchObjectCreated(_flutterPaintingLibrary,
    // typeid(TextPainter).name(), this);
  }
}

std::shared_ptr<InlineSpan> TextPainter::getText() const {
  return text_;
}

void TextPainter::setText(const std::shared_ptr<InlineSpan>& value) {
  assert(value == nullptr || value->debugAssertIsValid());
  if (text_ == value) {
    return;
  }
  if (text_ && text_->style() != value->style()) {
    disposeLayoutTemplate();
  }

  RenderComparison comparison = value == nullptr ? RenderComparison::LAYOUT
                                : text_          ? text_->compareTo(*value)
                                                 : RenderComparison::LAYOUT;

  text_ = value;
  cachedPlainText_ = nullptr;

  if (comparison >= RenderComparison::LAYOUT) {
    markNeedsLayout();
  } else if (comparison >= RenderComparison::PAINT) {
    // Don't invalid the _layoutCache just yet. It still contains valid
    // information.
    rebuildParagraphForPaint_ = true;
  }
  // Neither relayout or repaint is needed.
}

std::string TextPainter::getPlainText() {
  if ((!cachedPlainText_) && text_) {
    cachedPlainText_ = std::make_shared<std::string>(text_->toPlainText(false));
  }
  return *cachedPlainText_;
}

TextAlign TextPainter::getTextAlign() const {
  return textAlign_;
}

void TextPainter::setTextAlign(TextAlign value) {
  if (textAlign_ == value) {
    return;
  }
  textAlign_ = value;
  markNeedsLayout();
}

std::shared_ptr<TextDirection> TextPainter::getTextDirection() const {
  return textDirection_;
}

void TextPainter::setTextDirection(
    const std::shared_ptr<TextDirection>& value) {
  if (textDirection_ == value) {
    return;
  }
  textDirection_ = value;
  markNeedsLayout();
  disposeLayoutTemplate();
}

void TextPainter::markNeedsLayout() {
  assert([&]() {
    if (layoutCache_) {
      debugMarkNeedsLayoutCallStack_ = StackTrace::getCurrent();
    }
    return true;
  }());

  if (layoutCache_) {
    layoutCache_->getParagraph()->dispose();
    layoutCache_ = nullptr;
  }
}

double TextPainter::getTextScaleFactor() {
  return textScaler->getTextScaleFactor();
}

void TextPainter::setTextScaleFactor(double value) {
  textScaler = LinearTextScaler::linear(value);
}

std::shared_ptr<TextScaler> TextPainter::getTextScaler() const {
  return textScaler_;
}

void TextPainter::setTextScaler(std::shared_ptr<TextScaler> value) {
  if (value == textScaler_) {
    return;
  }
  textScaler_ = value;
  markNeedsLayout();
  disposeLayoutTemplate();
}

std::shared_ptr<std::string> TextPainter::getEllipsis() const {
  return ellipsis_;
}

void TextPainter::setEllipsis(std::shared_ptr<std::string> value) {
  if (value == ellipsis_) {
    return;
  }
  ellipsis_ = value;
  markNeedsLayout();
}

std::shared_ptr<Locale> TextPainter::getLocale() const {
  return locale_;
}

void TextPainter::setLocale(std::shared_ptr<Locale> value) {
  if (value == locale_) {
    return;
  }
  locale_ = value;
  markNeedsLayout();
}

std::shared_ptr<int64_t> TextPainter::getMaxLines() const {
  return maxLines_;
}

void TextPainter::setMaxLines(std::shared_ptr<int64_t> value) {
  if (value == maxLines_) {
    return;
  }
  maxLines_ = value;
  markNeedsLayout();
}

std::shared_ptr<StrutStyle> TextPainter::getStrutStyle() const {
  return strutStyle_;
}

void TextPainter::setStrutStyle(std::shared_ptr<StrutStyle> value) {
  if (value == strutStyle_) {
    return;
  }
  strutStyle_ = value;
  markNeedsLayout();
}

TextWidthBasis TextPainter::getTextWidthBasis() const {
  return textWidthBasis_;
}

void TextPainter::setTextWidthBasis(TextWidthBasis value) {
  if (textWidthBasis_ == value) {
    return;
  }
  assert(([this]() {
    debugNeedsRelayout_ = true;
    return true;
  }()));
  textWidthBasis_ = value;
}

std::shared_ptr<TextHeightBehavior> TextPainter::getTextHeightBehavior() const {
  return textHeightBehavior_;
}

void TextPainter::setTextHeightBehavior(
    std::shared_ptr<TextHeightBehavior> value) {
  if (textHeightBehavior_ == value) {
    return;
  }
  textHeightBehavior_ = value;
  markNeedsLayout();
}

std::vector<TextBox> TextPainter::getInlinePlaceholderBoxes() {
  std::shared_ptr<TextPainterLayoutCacheWithOffset> layout = layoutCache_;
  if (!layout) {
    return {};
  }

  Offset offset = layout->getPaintOffset();
  if (!offset.isFinite()) {
    return {};
  }

  std::vector<TextBox> rawBoxes = layout->getInlinePlaceholderBoxes();
  if (offset == Offset()) {
    return rawBoxes;
  }

  std::vector<TextBox> shiftedBoxes;
  shiftedBoxes.reserve(rawBoxes.size());
  for (const auto& box : rawBoxes) {
    shiftedBoxes.push_back(_shiftTextBox(box, offset));
  }

  return shiftedBoxes;
}

TextBox TextPainter::_shiftTextBox(const TextBox& box, const Offset& offset) {
  assert(std::isfinite(offset.dx()));
  assert(std::isfinite(offset.dy()));

  return TextBox(box.left + offset.dx(), box.top + offset.dy(),
                 box.right + offset.dx(), box.bottom + offset.dy(),
                 box.direction);
}

void TextPainter::setPlaceholderDimensions(
    std::optional<std::vector<std::shared_ptr<PlaceholderDimensions>>> value) {
  const std::optional<std::vector<std::shared_ptr<PlaceholderDimensions>>>&
      constValueRef = value;
  const std::optional<std::vector<std::shared_ptr<PlaceholderDimensions>>>&
      placeholderDimensionsRef = placeholderDimensions_;

  if (!value.has_value() || value->empty() ||
      listEquals(constValueRef, placeholderDimensionsRef)) {
    return;
  };

  // TODO fix assert编译报错
  // assert([this, &value]() {
  //   int placeholderCount = 0;
  //   if (!text_) {
  //     return false;
  //   }
  //   text_->visitChildren([&placeholderCount](InlineSpan* span) {
  //     if (dynamic_cast<PlaceholderSpan*>(span) != nullptr) {
  //       placeholderCount += 1;
  //     }
  //     return true;  // Continue visiting children
  //   });
  //   return placeholderCount == static_cast<int>(value->size());
  // }());

  placeholderDimensions_ = value;
  markNeedsLayout();
}

void TextPainter::disposeLayoutTemplate() {
  layoutTemplate_->dispose();
  layoutTemplate_ = nullptr;
}

}  // namespace keels