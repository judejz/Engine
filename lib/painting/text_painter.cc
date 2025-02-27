#include "text_painter.h"
#include <functional>
#include <iostream>
#include <limits>
#include "text_style.h"
// #include "flutter/lib/ui/text/paragraph.h"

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

// void TextPainter::dispose() {
//     // [TODO]
// }

// std::shared_ptr<InlineSpan> TextPainter::getText() {
//     return _text;
// }

// void TextPainter::setText(std::shared_ptr<InlineSpan> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _text = value;
// }

// std::shared_ptr<TextAlign> TextPainter::getTextAlign() {
//     return _textAlign;
// }

// void TextPainter::setTextAlign(std::shared_ptr<TextAlign> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _textAlign = value;
// }

// TextDirection TextPainter::getTextDirection() {
//     return _textDirection;
// }

// void TextPainter::setTextDirection(TextDirection value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _textDirection = value;
// }

// std::optional<std::string> TextPainter::getEllipsis() {
//     return _ellipsis;
// }

// void TextPainter::setEllipsis(std::optional<std::string> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _ellipsis = value;
// }

// double TextPainter::getTextScaleFactor() {
//     return getTextScaler()->getTextScaleFactor();
// }

// std::shared_ptr<TextScaler> TextPainter::getTextScaler() {
//     return _textScaler;
// }

// void TextPainter::setTextScaler(std::shared_ptr<TextScaler> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _textScaler = value;
// }

// std::optional<int64_t> TextPainter::getMaxLines() {
//     return _maxLines;
// }

// void TextPainter::setMaxLines(std::optional<int64_t> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _maxLines = value;
// }

// std::shared_ptr<Locale> TextPainter::getLocale() {
//     return _locale;
// }

// void TextPainter::setLocale(std::shared_ptr<Locale> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _locale = value;
// }

// std::shared_ptr<StrutStyle> TextPainter::getStrutStyle() {
//     return _strutStyle;
// }

// void TextPainter::setStrutStyle(std::shared_ptr<StrutStyle> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _strutStyle = value;
// }

// std::shared_ptr<TextWidthBasis> TextPainter::getTextWidthBasis() {
//     return _textWidthBasis;
// }

// void TextPainter::setTextWidthBasis(std::shared_ptr<TextWidthBasis> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _textWidthBasis = value;
// }

// std::shared_ptr<TextHeightBehavior> TextPainter::getTextHeightBehavior() {
//     return _textHeightBehavior;
// }

// void TextPainter::setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value) {
//     // [TODO] 需要完善，当前只是简单mock
//     _textHeightBehavior = value;
// }

// void TextPainter::setPlaceholderDimensions(std::vector<PlaceholderDimensions>) {
//     // [TODO]
// }

// void TextPainter::layout(double minWidth, double maxWidth) {
//     // [TODO]
// }
// } // namespace keels
LineCaretMetrics::LineCaretMetrics(Offset off, TextDirection dir)
    : offset(off), writingDirection(dir) {}

LineCaretMetrics LineCaretMetrics::shift(const Offset& delta) const {
  if (delta == Offset()) {
    return *this;
  }
  return LineCaretMetrics(offset + delta, writingDirection);
}

_TextLayout::_TextLayout(fml::RefPtr<Paragraph> paragraph,
                         TextDirection writingDirection,
                         const std::string& rawString)
    : paragraph(paragraph),
      writingDirection(writingDirection),
      rawString(rawString) {}

void _TextLayout::setParagraph(fml::RefPtr<Paragraph> newParagraph) {
  paragraph = newParagraph;
}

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

TextPainterLayoutCacheWithOffset::TextPainterLayoutCacheWithOffset(
    const std::shared_ptr<_TextLayout> layout,
    double textAlignment,
    double layoutMaxWidth,
    double contentWidth)
    : layout(layout),
      textAlignment(textAlignment),
      layoutMaxWidth(layoutMaxWidth),
      contentWidth(contentWidth) {
  assert(textAlignment >= 0.0 && textAlignment <= 1.0);
  assert(!std::isnan(layoutMaxWidth));
  assert(!std::isnan(contentWidth));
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

fml::RefPtr<Paragraph> TextPainterLayoutCacheWithOffset::getParagraph() const {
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

bool TextPainter::_debugAssertTextLayoutIsValid() {
  assert(!debugDisposed());
  if (layoutCache_ == nullptr) {
    // TODO 待实现
    // throw FlutterError.fromParts(<DiagnosticsNode>[
    //     ErrorSummary('Text layout not available'),
    //     if (_debugMarkNeedsLayoutCallStack != null)
    //     DiagnosticsStackTrace('The calls that first invalidated the text
    //     layout were', _debugMarkNeedsLayoutCallStack) else
    //     ErrorDescription('The TextPainter has never been laid out.')
    // ]);
  }
  return true;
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

ParagraphStyle TextPainter::_createParagraphStyle(
    std::shared_ptr<TextAlign> textAlignOverride) {
  assert(textDirection_ &&
         "TextPainter.textDirection must be set to a non-null value before "
         "using the TextPainter.");

  TextStyle baseStyle{};
  if (text_ && text_->style()) {
    baseStyle = *(text_->style().value());
  }

  TextAlign textAlign = textAlignOverride ? *textAlignOverride : textAlign_;

  return baseStyle.getParagraphStyle(
      textAlign, *textDirection_, *textScaler_, *ellipsis_, *maxLines_,
      *textHeightBehavior_, *locale_, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, strutStyle_);
}

const std::u16string& utf8ToUtf16(
    const std::optional<std::string>& utf8StrOpt) {
  static std::u16string utf16Str;
  utf16Str.clear();

  if (!utf8StrOpt.has_value()) {
    return utf16Str;
  }

  const std::string& utf8Str = utf8StrOpt.value();

  for (size_t i = 0; i < utf8Str.size();) {
    uint32_t codePoint = 0;
    if ((utf8Str[i] & 0x80) == 0) {  // 1-byte sequence
      codePoint = utf8Str[i++];
    } else if ((utf8Str[i] & 0xE0) == 0xC0) {  // 2-byte sequence
      codePoint = (utf8Str[i++] & 0x1F) << 6;
      codePoint |= (utf8Str[i++] & 0x3F);
    } else if ((utf8Str[i] & 0xF0) == 0xE0) {  // 3-byte sequence
      codePoint = (utf8Str[i++] & 0x0F) << 12;
      codePoint |= (utf8Str[i++] & 0x3F) << 6;
      codePoint |= (utf8Str[i++] & 0x3F);
    } else if ((utf8Str[i] & 0xF8) == 0xF0) {  // 4-byte sequence
      codePoint = (utf8Str[i++] & 0x07) << 18;
      codePoint |= (utf8Str[i++] & 0x3F) << 12;
      codePoint |= (utf8Str[i++] & 0x3F) << 6;
      codePoint |= (utf8Str[i++] & 0x3F);
    } else {
      // throw std::runtime_error("Invalid UTF-8 sequence");
    }

    if (codePoint <= 0xFFFF) {
      utf16Str.push_back(static_cast<char16_t>(codePoint));
    } else {
      codePoint -= 0x10000;
      utf16Str.push_back(static_cast<char16_t>(0xD800 + (codePoint >> 10)));
      utf16Str.push_back(static_cast<char16_t>(0xDC00 + (codePoint & 0x3FF)));
    }
  }
  return utf16Str;
}

fml::RefPtr<ParagraphBuilder> getBuilderByParagraphStyle(
    const ParagraphStyle& paraStylePara) {
  std::optional<ByteData> encodedStrutStyle;
  const std::optional<UIStrutStyle>& strutStyle = paraStylePara._strutStyle;

  std::optional<std::vector<std::string>> tempStrutFontFamilies;

  if (strutStyle.has_value() && strutStyle->enabled()) {
    std::optional<std::string> fontFamily = strutStyle->_fontFamily;
    tempStrutFontFamilies = std::vector<std::string>();
    if (fontFamily.has_value()) {
      tempStrutFontFamilies->push_back(fontFamily.value());
    }
    if (strutStyle->_fontFamilyFallback.has_value()) {
      tempStrutFontFamilies->insert(tempStrutFontFamilies->end(),
                                    strutStyle->_fontFamilyFallback->begin(),
                                    strutStyle->_fontFamilyFallback->end());
    }

    TextLeadingDistribution leadingDistribution =
        strutStyle->_leadingDistribution.value_or(
            paraStylePara._leadingDistribution);
    encodedStrutStyle = strutStyle->_encoded;

    if (encodedStrutStyle.has_value()) {
      uint8_t bitmask = encodedStrutStyle->getInt8(0);
      bitmask |= (static_cast<int>(leadingDistribution)) << 3;
      encodedStrutStyle->setInt8(0, bitmask);
    }
  } else {
    encodedStrutStyle = std::nullopt;
    tempStrutFontFamilies = std::nullopt;
  }

  const std::vector<std::string>& strutFontFamilies =
      tempStrutFontFamilies.value_or(std::vector<std::string>{});

  const std::u16string& ellipsisU16Str = utf8ToUtf16(paraStylePara._ellipsis);

  return flutter::ParagraphBuilder::Create2(
      paraStylePara.encoded(), encodedStrutStyle->getBuffer(),
      paraStylePara._fontFamily.value_or(""), strutFontFamilies,
      paraStylePara._fontSize.value_or(0.0),
      paraStylePara._height.value_or(0.0), ellipsisU16Str,
      paraStylePara._locale->toString());
}

fml::RefPtr<Paragraph> TextPainter::_createLayoutTemplate() {
  ParagraphStyle paraStylePara =
      _createParagraphStyle(std::make_shared<TextAlign>(TextAlign::LEFT));

  fml::RefPtr<ParagraphBuilder> builder =
      getBuilderByParagraphStyle(paraStylePara);

  std::optional<UITextStyle> textStyle;
  if (text_ && text_->style()) {
    textStyle =
        text_->style().value()->getTextStyle(std::nullopt, *textScaler_);
  }

  if (textStyle) {
    // TODO 只有前向声明
    builder->pushStyle3(*textStyle);
  }
  std::u16string space = u" ";
  builder->addText(space);

  fml::RefPtr<Paragraph> paragraph = builder->build2();
  paragraph->layout(std::numeric_limits<double>::infinity());
  return paragraph;
}

fml::RefPtr<Paragraph> TextPainter::_getOrCreateLayoutTemplate() {
  if (!layoutTemplate_) {
    layoutTemplate_ = _createLayoutTemplate();
  }
  return layoutTemplate_;
}

double TextPainter::getPreferredLineHeight() {
  return _getOrCreateLayoutTemplate()->height();
}

double TextPainter::minIntrinsicWidth() {
  assert(_debugAssertTextLayoutIsValid());
  return layoutCache_->layout->getMinIntrinsicLineExtent();
}

double TextPainter::maxIntrinsicWidth() {
  assert(_debugAssertTextLayoutIsValid());
  return layoutCache_->layout->getMaxIntrinsicLineExtent();
}

double TextPainter::width() {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  return layoutCache_->contentWidth;
}

double TextPainter::height() {
  assert(_debugAssertTextLayoutIsValid());
  return layoutCache_->layout->getHeight();
}

Size TextPainter::size() {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  return Size(width(), height());
}

bool TextPainter::debugDisposed() const {
  bool disposed;
  assert([&]() -> bool {
    disposed = _disposed;
    return true;
  }());
  if (!disposed) {
    // TODO error处理
    // throw std::runtime_error("debugDisposed only available when asserts are
    // on.");
  }
  return disposed;
}

double TextPainter::computeDistanceToActualBaseline(TextBaseline baseline) {
  assert(_debugAssertTextLayoutIsValid());
  return layoutCache_->layout->getDistanceToBaseline(baseline);
}

bool TextPainter::getDidExceedMaxLines() {
  assert(_debugAssertTextLayoutIsValid());
  return layoutCache_->getParagraph()->didExceedMaxLines();
}

fml::RefPtr<Paragraph> TextPainter::_createParagraph(const InlineSpan& text) {
  fml::RefPtr<ParagraphBuilder> builder =
      getBuilderByParagraphStyle(_createParagraphStyle(nullptr));

  // TODO 待InlineSpan的build完善后适配
  // text.build(builder, textScaler, placeholderDimensions_);
  text.build();

  assert([this]() {
    debugMarkNeedsLayoutCallStack_ = nullptr;
    return true;
  }());

  rebuildParagraphForPaint_ = false;
  return builder->build2();
}

double TextPainter::_computePaintOffsetFraction(TextAlign textAlign,
                                                TextDirection textDirection) {
  switch (textAlign) {
    case TextAlign::LEFT:
      return 0.0;
    case TextAlign::RIGHT:
      return 1.0;
    case TextAlign::CENTER:
      return 0.5;
    case TextAlign::START:
    case TextAlign::JUSTIFY:
      if (textDirection == TextDirection::LTR) {
        return 0.0;
      } else if (textDirection == TextDirection::RTL) {
        return 1.0;
      }
      break;
    case TextAlign::END:
      if (textDirection == TextDirection::LTR) {
        return 1.0;
      } else if (textDirection == TextDirection::RTL) {
        return 0.0;
      }
      break;
    default:
      break;
  }
  return 0.0;
}

void TextPainter::layout(double minWidth, double maxWidth) {
  assert(std::isfinite(maxWidth) || std::isnan(maxWidth));
  assert(std::isfinite(minWidth) || std::isnan(minWidth));

  assert([&]() {
    debugNeedsRelayout_ = false;
    return true;
  }());

  std::shared_ptr<TextPainterLayoutCacheWithOffset> cachedLayout = layoutCache_;
  if (cachedLayout &&
      cachedLayout->resizeToFit(minWidth, maxWidth, textWidthBasis_)) {
    return;
  }

  if (!text_) {
    // TODO 待解决error
    // throw std::runtime_error(
    //     "TextPainter.text must be set to a non-null value before using the "
    //     "TextPainter.");
  }

  if (!textDirection_) {
    // TODO 待解决error
    // throw std::runtime_error(
    //     "TextPainter.textDirection must be set to a non-null value before "
    //     "using the TextPainter.");
  }

  double paintOffsetAlignment =
      _computePaintOffsetFraction(textAlign_, *textDirection_);
  // Try to avoid laying out the paragraph with maxWidth=double.infinity
  // when the text is not left-aligned, so we don't have to deal with an
  // infinite paint offset.
  bool adjustMaxWidth = !std::isfinite(maxWidth) && paintOffsetAlignment != 0;
  double adjustedMaxWidth =
      !adjustMaxWidth
          ? maxWidth
          : (cachedLayout ? cachedLayout->layout->getMaxIntrinsicLineExtent()
                          : std::numeric_limits<double>::infinity());
  double layoutMaxWidth =
      adjustedMaxWidth != std::numeric_limits<double>::infinity()
          ? adjustedMaxWidth
          : maxWidth;

  // Only rebuild the paragraph when there're layout changes, even when
  // `_rebuildParagraphForPaint` is true. It's best to not eagerly rebuild
  // the paragraph to avoid the extra work, because:
  // 1. the text color could change again before `paint` is called (so one of
  //    the paragraph rebuilds is unnecessary)
  // 2. the user could be measuring the text layout so `paint` will never be
  //    called.

  fml::RefPtr<Paragraph> paragraph =
      cachedLayout ? (cachedLayout->getParagraph()) : _createParagraph(*text_);
  paragraph->layout(layoutMaxWidth);

  _TextLayout layout(paragraph, *textDirection_, getPlainText());
  double contentWidth =
      layout.contentWidthFor(minWidth, maxWidth, textWidthBasis_);

  TextPainterLayoutCacheWithOffset* newLayoutCache;
  // Call layout again if newLayoutCache had an infinite paint offset.
  // This is not as expensive as it seems, line breaking is relatively cheap
  // as compared to shaping.

  if (adjustedMaxWidth == std::numeric_limits<double>::infinity() &&
      std::isfinite(minWidth)) {
    assert(std::isinf(maxWidth));
    double newInputWidth = layout.getMaxIntrinsicLineExtent();

    paragraph->layout(newInputWidth);
    newLayoutCache = new TextPainterLayoutCacheWithOffset(
        std::make_shared<_TextLayout>(layout), paintOffsetAlignment,
        newInputWidth, contentWidth);
  } else {
    newLayoutCache = new TextPainterLayoutCacheWithOffset(
        std::make_shared<_TextLayout>(layout), paintOffsetAlignment,
        layoutMaxWidth, contentWidth);
  }
  layoutCache_.reset(newLayoutCache);
}

void TextPainter::paint(const flutter::Canvas& canvas, const Offset& offset) {
  const auto& layoutCache = layoutCache_;
  if (layoutCache == nullptr) {
    // TODO error处理
    // throw std::runtime_error(
    //     "TextPainter.paint called when text geometry was not yet
    //     calculated.\n" "Please call layout() before paint() to position the
    //     text before painting it."
    // );
  }
  if (!(std::isfinite(layoutCache->getPaintOffset().dx())) ||
      !(std::isfinite(layoutCache->getPaintOffset().dy()))) {
    return;
  }

  if (rebuildParagraphForPaint_) {
    std::shared_ptr<Size> debugSize;

    assert([&]() -> bool {
      *debugSize = size();
      return true;
    }());

    auto paragraph = layoutCache->getParagraph();

    // Unfortunately even if we know that there is only paint changes, there's
    // no API to only make those updates so the paragraph has to be recreated
    // and re-laid out.
    assert(!std::isnan(layoutCache->layoutMaxWidth));

    if (text_ == nullptr) {
      // TODO 抛出异常
      return;
    }
    auto newParagraph = _createParagraph(*text_);
    newParagraph->layout(layoutCache->layoutMaxWidth);
    layoutCache->layout->setParagraph(newParagraph);

    assert(paragraph->width() == layoutCache->layout->paragraph->width());
    paragraph->dispose();
    assert(*debugSize == size());
  }
  assert(!rebuildParagraphForPaint_);
  // TODO 暂无drawParagraph实现
  // canvas.drawParagraph(layoutCache->paragraph,
  //                      offset + layoutCache->paintOffset);
  // }
}

bool TextPainter::_isUTF16(int64_t value) {
  return value >= 0x0 && value <= 0xFFFFF;
}

bool TextPainter::isHighSurrogate(int64_t value) {
  assert(_isUTF16(value));
  return (value & 0xFC00) == 0xD800;
}

bool TextPainter::isLowSurrogate(int64_t value) {
  assert(_isUTF16(value));
  return (value & 0xFC00) == 0xDC00;
}

std::optional<int64_t> TextPainter::getOffsetAfter(int64_t offset) {
  if (text_ == nullptr) {
    return std::nullopt;
  }

  auto nextCodeUnit = text_->codeUnitAt(offset);

  return isHighSurrogate(nextCodeUnit) ? offset + 2 : offset + 1;
}

std::optional<int64_t> TextPainter::getOffsetBefore(int64_t offset) {
  if (text_ == nullptr) {
    return std::nullopt;
  }

  auto prevCodeUnit = text_->codeUnitAt(offset - 1);

  return isLowSurrogate(prevCodeUnit) ? offset - 2 : offset - 1;
}
}  // namespace keels
