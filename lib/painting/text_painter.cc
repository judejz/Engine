#include "text_painter.h"
#include <functional>
#include <iostream>
#include <limits>
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/foundation/capabilities.h"
#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/foundation/memory_allocations.h"
#include "flutter/lib/ui/text_glyphinfo.h"
#include "text_style.h"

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

const LineCaretMetrics& _TextLayout::getEndOfTextCaretMetrics() const {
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
      case TextDirection::UNSET:
        // [TODO] unreachable
      case TextDirection::LTR:
        dx = glyphBounds.right;
        break;
      case TextDirection::RTL:
        dx = glyphBounds.left;
        break;
    }
  } else {
    switch (writingDirection) {
      case TextDirection::UNSET:
        // [TODO] unreachable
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
                                    const TextWidthBasis& widthBasis) const {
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
                                                   const TextWidthBasis& widthBasis) {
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
      // Same input max width so relayout is unnecessary.
      (maxWidth == layoutMaxWidth) ||
      ((getParagraph()->width() - maxIntrinsicWidth) >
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

TextPainter::TextPainter(std::shared_ptr<InlineSpan> text,
                         TextAlign textAlign,
                         TextDirection textDirection,
                         double textScaleFactor,
                         std::shared_ptr<TextScaler> textScaler,
                         int64_t maxLines,
                         std::shared_ptr<std::string> ellipsis,
                         std::shared_ptr<Locale> locale,
                         std::shared_ptr<StrutStyle> strutStyle,
                         const TextWidthBasis& textWidthBasis,
                         std::shared_ptr<TextHeightBehavior> textHeightBehavior,
                         const std::optional<std::vector<PlaceholderDimensions>>
                             placeholderDimensions,
                         std::shared_ptr<LineCaretMetrics> caretMetrics)
    : text_(text),
      textAlign_(textAlign),
      textDirection_(textDirection),
      textScaler_(textScaleFactor == 1.0
                      ? textScaler
                      : TextScaler::linear(textScaleFactor)),
      maxLines_(maxLines),
      ellipsis_(ellipsis),
      locale_(locale),
      strutStyle_(strutStyle),
      textWidthBasis_(textWidthBasis),
      textHeightBehavior_(textHeightBehavior),
      placeholderDimensions_(placeholderDimensions),
      _caretMetrics(caretMetrics) {
  assert((text_ == nullptr) || text_->debugAssertIsValid());
  assert((maxLines_ == -1) || (maxLines_ > 0));
  assert((textScaleFactor == 1.0) || !textScaler_->noScaling());

  if (kFlutterMemoryAllocationsEnabled) {
    // TODO 待适配 foundation/memoty_allocations.h 的 class
    // FlutterMemoryAllocations dispatchObjectCreated(_flutterPaintingLibrary,
    // typeid(TextPainter).name(), this);
  }
}

bool TextPainter::_debugAssertTextLayoutIsValid() {
  assert(!debugDisposed());
  if (layoutCache_ == nullptr) {
    // TODO error 待实现
    // throw FlutterError.fromParts(<DiagnosticsNode>[
    //     ErrorSummary('Text layout not available'),
    //     if (_debugMarkNeedsLayoutCallStack != null)
    //     DiagnosticsStackTrace('The calls that first invalidated the text
    //     layout were', _debugMarkNeedsLayoutCallStack) else
    //     ErrorDescription('The TextPainter has never been laid out.')
    // ]);
    return false;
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

const std::string& TextPainter::getPlainText() {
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

TextDirection TextPainter::getTextDirection() const {
  return textDirection_;
}

void TextPainter::setTextDirection(
    TextDirection value) {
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
  return textScaler_->getTextScaleFactor();
}

void TextPainter::setTextScaleFactor(double value) {
  textScaler_ = TextScaler::linear(value);
}

const std::shared_ptr<TextScaler> TextPainter::getTextScaler() const {
  return textScaler_;
}

void TextPainter::setTextScaler(std::shared_ptr<TextScaler> value) {
  if (value.get() == textScaler_.get()) {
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

int64_t TextPainter::getMaxLines() const {
  return maxLines_;
}

void TextPainter::setMaxLines(int64_t value) {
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

const TextWidthBasis& TextPainter::getTextWidthBasis() const {
  return textWidthBasis_;
}

void TextPainter::setTextWidthBasis(const TextWidthBasis& value) {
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
    const std::optional<std::vector<PlaceholderDimensions>>& value) {
  const std::optional<std::vector<PlaceholderDimensions>>& constValueRef =
      value;
  const std::optional<std::vector<PlaceholderDimensions>>&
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

WordBoundary::WordBoundary(const InlineSpan& text, Paragraph& paragraph)
    : _text(text), _paragraph(paragraph) {}

std::shared_ptr<TextRange> WordBoundary::getTextBoundaryAt(int64_t position) {
  return std::make_shared<TextRange>(_paragraph.getWordBoundary3(std::max(static_cast<int>(position), 0)));
}

int64_t WordBoundary::_codePointFromSurrogates(int64_t highSurrogate,
                                               int64_t lowSurrogate) {
  // Combine two UTF-16 code units (high surrogate + low surrogate) into a
  // single code point that represents a supplementary character.
  assert(TextPainter::isHighSurrogate(highSurrogate));
  assert(TextPainter::isLowSurrogate(lowSurrogate));
  const int64_t base = 0x010000 - (0xD800 << 10) - 0xDC00;
  return (highSurrogate << 10) + lowSurrogate + base;
}

int64_t WordBoundary::_codePointAt(int64_t index) const {
  int64_t codeUnitAtIndex = _text.codeUnitAt(index);
  if (codeUnitAtIndex == -1) {
    return -1;  // Dart returns null; C++ uses -1 for invalid
  }
  switch (codeUnitAtIndex & 0xFC00) {
    case 0xD800:
      return _codePointFromSurrogates(codeUnitAtIndex,
                                      _text.codeUnitAt(index + 1));
    case 0xDC00:
      return _codePointFromSurrogates(_text.codeUnitAt(index - 1),
                                      codeUnitAtIndex);
    default:
      return codeUnitAtIndex;
  }
}

bool WordBoundary::_isNewline(int64_t codePoint) {
  // Carriage Return is not treated as a hard line break.
  switch (codePoint) {
    case 0x000A:  // Line Feed
    case 0x0085:  // New Line
    case 0x000B:  // Form Feed
    case 0x000C:  // Vertical Feed
    case 0x2028:  // Line Separator
    case 0x2029:  // Paragraph Separator
      return true;
    default:
      return false;
  }
}

bool WordBoundary::_skipSpacesAndPunctuations(int64_t offset, bool forward) {
  // Use code point since some punctuations are supplementary characters.
  // "inner" here refers to the code unit that's before the break in the
  // search direction (`forward`).
  int64_t innerCodePoint = _codePointAt(forward ? offset - 1 : offset);
  int64_t outerCodeUnit = _text.codeUnitAt(forward ? offset : offset - 1);
  // Make sure the hard break rules in UAX#29 take precedence over the ones we
  // add below. Luckily there're only 4 hard break rules for word breaks, and
  // dictionary based breaking does not introduce new hard breaks:
  // https://unicode-org.github.io/icu/userguide/boundaryanalysis/break-rules.html#word-dictionaries
  //
  // WB1 & WB2: always break at the start or the end of the text.
  bool hardBreakRulesApply =
      innerCodePoint == -1 ||
      outerCodeUnit == -1
      // WB3a & WB3b: always break before and after newlines.
      || _isNewline(innerCodePoint) || _isNewline(outerCodeUnit);
  return hardBreakRulesApply ||
         !std::regex_search(
             std::string(1, innerCodePoint),
             std::regex(R"([\p{Space_Separator}\p{Punctuation}])"));
}

const std::shared_ptr<TextBoundary> WordBoundary::moveByWordBoundary() {
  if (!_moveByWordBoundary) {
    UntilPredicate foo = [this](int64_t a1, bool a2) {
      return this->_skipSpacesAndPunctuations(a1, a2);
    };
    _moveByWordBoundary = std::make_shared<_UntilTextBoundary>(foo, *this);
  }
  return _moveByWordBoundary;
}

_UntilTextBoundary::_UntilTextBoundary(const UntilPredicate& predicate,
                                       const TextBoundary& textBoundary)
    : _predicate(predicate), _textBoundary(textBoundary) {}

std::optional<int64_t> _UntilTextBoundary::getLeadingTextBoundaryAt(int64_t position) {
  if (position < 0) {
    return -1;  // Indicates null in C++
  }
  auto offset = _textBoundary.getLeadingTextBoundaryAt(position);
  return (!offset.has_value() || _predicate(offset.value(), false))
             ? offset
             : getLeadingTextBoundaryAt(offset.value() - 1);
}

std::optional<int64_t> _UntilTextBoundary::getTrailingTextBoundaryAt(int64_t position) {
  auto offset =
      _textBoundary.getTrailingTextBoundaryAt(std::max<int64_t>(position, 0));
  return (!offset.has_value() || _predicate(offset.value(), true))
             ? offset
             : getTrailingTextBoundaryAt(offset.value());
}

void TextPainter::disposeLayoutTemplate() {
  if (layoutTemplate_) {
    layoutTemplate_->dispose();
    layoutTemplate_ = nullptr;
  }
}

ParagraphStyle TextPainter::_createParagraphStyle(
    std::shared_ptr<TextAlign> textAlignOverride) {
  TextStyle baseStyle{};
  if (text_ && text_->style()) {
    baseStyle = *(text_->style().value());
  }

  TextAlign textAlign = textAlignOverride ? *textAlignOverride : textAlign_;

  return baseStyle.getParagraphStyle(
      textAlign,
      textDirection_,
      textScaler_,
      ellipsis_ == nullptr ? std::nullopt : std::optional<std::string>{*ellipsis_}, // [TODO] do NOT use optional or shared_ptr
      maxLines_,
      textHeightBehavior_ == nullptr ? std::nullopt : std::optional<TextHeightBehavior>{*textHeightBehavior_}, // [TODO] do NOT use optional or shared_ptr
      locale_ == nullptr ? std::nullopt : std::optional<Locale>{*locale_}, // [TODO] do NOT use optional or shared_ptr
      std::nullopt, std::nullopt, std::nullopt,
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
      paraStylePara.encoded(),
      encodedStrutStyle.has_value() ? encodedStrutStyle->getBuffer() : std::vector<uint8_t>{}, // [TODO] optimize, remove optional
      paraStylePara._fontFamily.value_or(""), strutFontFamilies,
      paraStylePara._fontSize.value_or(0.0),
      paraStylePara._height.value_or(0.0), ellipsisU16Str,
      paraStylePara._locale.has_value() ? paraStylePara._locale->toString() : ""); // [TODO] optimize, try to remove optional
}

fml::RefPtr<Paragraph> TextPainter::_createLayoutTemplate() {
  ParagraphStyle paraStylePara =
      _createParagraphStyle(std::make_shared<TextAlign>(TextAlign::LEFT));

  fml::RefPtr<ParagraphBuilder> builder =
      getBuilderByParagraphStyle(paraStylePara);

  std::optional<UITextStyle> textStyle;
  if (text_ && text_->style()) {
    textStyle = text_->style().value()->getTextStyle(*textScaler_);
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
  bool disposed = false;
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

fml::RefPtr<Paragraph> TextPainter::_createParagraph(InlineSpan& text) {
  fml::RefPtr<ParagraphBuilder> builder =
      getBuilderByParagraphStyle(_createParagraphStyle(nullptr));

  assert(getTextScaler() != nullptr);
  text.build(*builder, *getTextScaler(), placeholderDimensions_.value_or(std::vector<PlaceholderDimensions>{}));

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

  if (textDirection_ == TextDirection::UNSET) {
    // TODO 待解决error
    // throw std::runtime_error(
    //     "TextPainter.textDirection must be set to a non-null value before "
    //     "using the TextPainter.");
  }

  double paintOffsetAlignment =
      _computePaintOffsetFraction(textAlign_, textDirection_);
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

  _TextLayout layout(paragraph, textDirection_, getPlainText());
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

void TextPainter::paint(flutter::Canvas& canvas, const Offset& offset) {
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
  canvas.drawParagraph(*(layoutCache->getParagraph()),
                       offset + layoutCache->getPaintOffset());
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

double TextPainter::getFullHeightForCaret(const TextPosition& position,
                                          const Rect& caretPrototype) {
  unsigned int heightStyle = static_cast<unsigned int>(BoxWidthStyle::TIGHT);
  std::vector<TextBox> boxes =
      _decodeTextBoxes(_getOrCreateLayoutTemplate()->getRectsForRange2(
          0, 1, static_cast<unsigned int>(BoxHeightStyle::STRUT),
          static_cast<unsigned int>(BoxWidthStyle::TIGHT)));
  assert(boxes.size() == 1);
  TextBox textBox = boxes[0];
  return (textBox.toRect().bottom - textBox.toRect().top);
}

bool TextPainter::isNewlineAtOffset(int64_t offset) {
  return 0 <= offset &&
         offset < static_cast<int64_t>(getPlainText().length()) &&
         WordBoundary::_isNewline(
             static_cast<uint16_t>(getPlainText().at(offset)));
}

Offset TextPainter::getOffsetForCaret(const TextPosition& position,
                                      const Rect& caretPrototype) {
  assert(layoutCache_ != nullptr);
  TextPainterLayoutCacheWithOffset& layoutCache = *layoutCache_;
  std::shared_ptr<LineCaretMetrics> caretMetrics =
      _computeCaretMetrics(position);
  if (caretMetrics == nullptr) {
    double paintOffsetAlignment =
        _computePaintOffsetFraction(textAlign_, textDirection_);
    // The full width is not (width - caretPrototype.width), because
    // RenderEditable reserves cursor width on the right. Ideally this
    // should be handled by RenderEditable instead.
    double dx = paintOffsetAlignment == 0
                    ? 0
                    : paintOffsetAlignment * layoutCache.contentWidth;
    return Offset{dx, 0.0};
  }

  Offset rawOffset;
  switch (caretMetrics->writingDirection) {
    case TextDirection::UNSET:
      // [TODO] unreachable
    case TextDirection::LTR:
      rawOffset = caretMetrics->offset;
      break;
    case TextDirection::RTL:
      rawOffset = Offset{caretMetrics->offset.dx() - caretPrototype.width(),
                         caretMetrics->offset.dy()};
      break;
  }

  // If offset.dx is outside of the advertised content area, then the associated
  // glyph belongs to a trailing whitespace character. Ideally the behavior
  // should be handled by higher-level implementations (for instance,
  // RenderEditable reserves width for showing the caret, it's best to handle
  // the clamping there).
  double adjustedDx =
      clampDouble(rawOffset.dx() + layoutCache.getPaintOffset().dx(), 0,
                  layoutCache.contentWidth);
  return Offset{adjustedDx, rawOffset.dy() + layoutCache.getPaintOffset().dy()};
}

std::shared_ptr<LineCaretMetrics> TextPainter::_computeCaretMetrics(
    const TextPosition& position) {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  assert(!layoutCache_);
  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;

  // If nothing is laid out, top start is the only reasonable place to place
  // the cursor.
  // The HTML renderer reports numberOfLines == 1 when the text is empty:
  // https://github.com/flutter/flutter/issues/143331
  if (cachedLayout.getParagraph()->getNumberOfLines() < 1 ||
      getPlainText().empty()) {
    // TODO(LongCatIsLooong): assert when an invalid position is given.
    return nullptr;
  }

  int64_t offset = 0;
  bool anchorToLeadingEdge = true;

  // Special case handling similar to Dart's switch statement
  if (position.getOffset() == 0) {
    anchorToLeadingEdge =
        true;  // As a special case, always anchor to the leading edge of the
               // first grapheme regardless of the affinity.
  } else if (position.getAffinity() == TextAffinity::DOWNSTREAM) {
    anchorToLeadingEdge = true;
  } else if (position.getAffinity() == TextAffinity::UPSTREAM) {
    if (isNewlineAtOffset(position.getOffset() - 1)) {
      anchorToLeadingEdge = true;
    } else {
      offset = position.getOffset() - 1;
      anchorToLeadingEdge = false;
    }
  } else {
    offset = position.getOffset();
  }

  int64_t caretPositionCacheKey = anchorToLeadingEdge ? offset : -offset - 1;
  if (caretPositionCacheKey == cachedLayout.previousCaretPositionKey) {
    return _caretMetrics;
  }

  std::shared_ptr<keels::GlyphInfo> glyphInfo =
      cachedLayout.getParagraph()->getGlyphInfoAt2(offset);

  if (glyphInfo == nullptr) {
    // If the glyph isn't laid out, then the position points to a character
    // that is not laid out. Use the EOT caret.
    // TODO(LongCatIsLooong): assert when an invalid position is given.
    fml::RefPtr<Paragraph> templateParagraph = _getOrCreateLayoutTemplate();
    assert(templateParagraph->getNumberOfLines() == 1);
    std::shared_ptr<keels::LineMetrics> lineMs =
        templateParagraph->getLineMetricsAt2(0);
    assert(lineMs != nullptr);
    double baselineOffset = lineMs->baseline;

    return std::make_shared<LineCaretMetrics>(
        cachedLayout.layout->getEndOfTextCaretMetrics().shift(
            Offset(0.0, -baselineOffset)));
  }

  TextRange graphemeRange = glyphInfo->graphemeClusterCodeUnitRange;
  // Works around a SkParagraph bug
  //  (https://github.com/flutter/flutter/issues/120836#issuecomment-1937343854):
  // placeholders with a size of (0, 0) always have a rect of Rect.zero and a
  // range of (0, 0).
  if (graphemeRange.isCollapsed()) {
    assert(graphemeRange.getStart() == 0);
    return _computeCaretMetrics(
        TextPosition({(offset + 1), TextAffinity::DOWNSTREAM}));
  }

  if (anchorToLeadingEdge && graphemeRange.getStart() != offset) {
    assert(graphemeRange.getEnd() > graphemeRange.getStart() + 1);
    // Addresses the case where `offset` points to a multi-code-unit grapheme
    // that doesn't start at `offset`.
    return _computeCaretMetrics(
        TextPosition({static_cast<int64_t>(graphemeRange.getEnd()),
                      TextAffinity::DOWNSTREAM}));
  }

  LineCaretMetrics metrics(Offset(0.0, 0.0), TextDirection::LTR);

  _decodeTextBoxes(_getOrCreateLayoutTemplate()->getRectsForRange2(
      0, 1, static_cast<unsigned int>(BoxHeightStyle::STRUT),
      static_cast<unsigned int>(BoxWidthStyle::TIGHT)));

  std::vector<TextBox> boxes =
      _decodeTextBoxes(cachedLayout.getParagraph()->getRectsForRange2(
          graphemeRange.getStart(), graphemeRange.getEnd(),
          static_cast<unsigned int>(BoxHeightStyle::STRUT),
          static_cast<unsigned int>(BoxWidthStyle::TIGHT)));
  if (!boxes.empty()) {
    bool anchorToLeft = (glyphInfo->writingDirection == TextDirection::LTR)
                            ? anchorToLeadingEdge
                            : !anchorToLeadingEdge;
    const TextBox& box = anchorToLeft ? boxes.front() : boxes.back();
    metrics = LineCaretMetrics{
        Offset(anchorToLeft ? box.left : box.right, box.top), box.direction};
  } else {
    // Fall back to glyphInfo. This should only happen when using the HTML
    // renderer.
    assert(kIsWeb && !isCanvasKit());
    Rect graphemeBounds = glyphInfo->graphemeClusterLayoutBounds;
    double dx =
        (glyphInfo->writingDirection == TextDirection::LTR)
            ? (anchorToLeadingEdge ? graphemeBounds.left : graphemeBounds.right)
            : (anchorToLeadingEdge ? graphemeBounds.right
                                   : graphemeBounds.left);
    metrics = LineCaretMetrics{Offset(dx, graphemeBounds.top),
                               glyphInfo->writingDirection};
  }

  cachedLayout.previousCaretPositionKey = caretPositionCacheKey;
  return std::make_shared<LineCaretMetrics>(metrics);
}

std::vector<TextBox> TextPainter::getBoxesForSelection(
    const TextSelection& selection,
    BoxHeightStyle boxHeightStyle,
    BoxWidthStyle boxWidthStyle) {
  assert(_debugAssertTextLayoutIsValid());
  assert((selection.start >= 0 && selection.end >= 0));
  assert(!debugNeedsRelayout_);
  assert(layoutCache_ != nullptr);

  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;
  Offset offset = cachedLayout.getPaintOffset();

  if (!std::isfinite(offset.dx()) || !std::isfinite(offset.dy())) {
    return {};
  }

  std::vector<TextBox> boxes =
      _decodeTextBoxes(cachedLayout.getParagraph()->getRectsForRange2(
          selection.start, selection.end,
          static_cast<unsigned int>(boxHeightStyle),
          static_cast<unsigned int>(boxWidthStyle)));

  // If the offset is zero, return the boxes directly.
  if (offset == Offset::zero) {
    return boxes;
  }

  // Shift the TextBoxes by the offset.
  std::vector<TextBox> shiftedBoxes;
  shiftedBoxes.reserve(boxes.size());
  for (const auto& box : boxes) {
    shiftedBoxes.push_back(_shiftTextBox(box, offset));
  }
  return shiftedBoxes;
}

std::shared_ptr<GlyphInfo> TextPainter::getClosestGlyphForOffset(
    const Offset& offset) {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  assert(layoutCache_ != nullptr);

  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;
  Offset adjustedOffset = offset - cachedLayout.getPaintOffset();
  std::shared_ptr<GlyphInfo> rawGlyphInfo =
      cachedLayout.getParagraph()->getClosestGlyphInfo2(adjustedOffset.dx(),
                                                        adjustedOffset.dy());
  if (!rawGlyphInfo || cachedLayout.getPaintOffset() == Offset::zero) {
    return rawGlyphInfo;
  }

  Rect shiftedBounds = rawGlyphInfo->graphemeClusterLayoutBounds.shift(
      cachedLayout.getPaintOffset());
  return std::make_shared<GlyphInfo>(shiftedBounds,
                                     rawGlyphInfo->graphemeClusterCodeUnitRange,
                                     rawGlyphInfo->writingDirection);
}

TextPosition TextPainter::getPositionForOffset(const Offset& offset) {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  assert(layoutCache_ != nullptr);

  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;

  Offset relativeOffset = offset - cachedLayout.getPaintOffset();

  std::vector<size_t> encoded =
      cachedLayout.getParagraph()->getPositionForOffset2(relativeOffset.dx(),
                                                         relativeOffset.dy());
  return TextPosition(encoded[0], static_cast<TextAffinity>(encoded[1]));
}

TextRange TextPainter::getWordBoundary(const TextPosition& position) {
  assert(_debugAssertTextLayoutIsValid());
  assert(layoutCache_ != nullptr);

  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;

  std::vector<size_t> wordBoundary =
      cachedLayout.getParagraph()->getWordBoundary2(
          static_cast<unsigned int>(position.getOffset()));

  return TextRange(wordBoundary[0], wordBoundary[1]);
}

WordBoundary TextPainter::getWordBoundaries() const {
  assert(layoutCache_ && text_);
  return WordBoundary(*text_, *(layoutCache_->getParagraph()));
}

TextRange TextPainter::getLineBoundary(const TextPosition& position) {
  assert(_debugAssertTextLayoutIsValid());
  assert(layoutCache_ != nullptr);

  std::vector<int> lineBoundary =
      layoutCache_->getParagraph()->getLineBoundary2(position.getOffset());
  return TextRange(lineBoundary[0], lineBoundary[1]);
}

LineMetrics TextPainter::_shiftLineMetrics(const LineMetrics& metrics,
                                           const Offset& offset) {
  assert(isfinite(offset.dx()));
  assert(isfinite(offset.dy()));
  return LineMetrics(metrics.hardBreak, metrics.ascent, metrics.descent,
                     metrics.unscaledAscent, metrics.height, metrics.width,
                     metrics.left + offset.dx(), metrics.baseline + offset.dy(),
                     metrics.lineNumber);
}

std::vector<LineMetrics> TextPainter::computeLineMetrics() {
  assert(_debugAssertTextLayoutIsValid());
  assert(!debugNeedsRelayout_);
  assert(layoutCache_ != nullptr);

  TextPainterLayoutCacheWithOffset& cachedLayout = *layoutCache_;

  Offset offset = cachedLayout.getPaintOffset();

  if (!offset.isFinite()) {
    return std::vector<LineMetrics>();
  }

  const std::vector<LineMetrics>& rawMetrics = cachedLayout.getLineMetrics();

  if (offset == Offset::zero) {
    return rawMetrics;
  } else {
    std::vector<LineMetrics> shiftedMetrics;
    shiftedMetrics.reserve(rawMetrics.size());

    for (const auto& metrics : rawMetrics) {
      shiftedMetrics.push_back(_shiftLineMetrics(metrics, offset));
    }

    return shiftedMetrics;
  }
}

void TextPainter::dispose() {
  assert(!debugDisposed());

  assert([&]() {
    _disposed = true;
    return true;
  }());

  if (kFlutterMemoryAllocationsEnabled) {
    // TODO 待实现
    // FlutterMemoryAllocations::getInstance()->dispatchObjectDisposed(this);
  }

  if (layoutTemplate_) {
    layoutTemplate_->dispose();
    layoutTemplate_ = nullptr;
  }

  if (layoutCache_ && layoutCache_->getParagraph()) {
    layoutCache_->getParagraph()->dispose();
    layoutCache_ = nullptr;
  }

  text_ = nullptr;
}

double TextPainter::computeWidth(
    const std::shared_ptr<InlineSpan> text,
    const TextDirection& textDirection,
    const TextAlign& textAlign,
    double textScaleFactor,
    std::shared_ptr<TextScaler> textScaler,
    int64_t maxLines,
    std::shared_ptr<std::string> ellipsis,
    std::shared_ptr<Locale> locale,
    std::shared_ptr<StrutStyle> strutStyle,
    const TextWidthBasis& textWidthBasis,
    std::shared_ptr<TextHeightBehavior> textHeightBehavior,
    double minWidth,
    double maxWidth) {
  assert(textScaleFactor == 1.0 || *textScaler == *TextScaler::noScaling());

  TextPainter painter(text, textAlign,
                      textDirection, 1.0,
                      (*textScaler == *TextScaler::noScaling()
                           ? TextScaler::linear(textScaleFactor)
                           : textScaler),
                      maxLines, ellipsis, locale, strutStyle, textWidthBasis,
                      textHeightBehavior);

  // Layout the painter
  painter.layout(minWidth, maxWidth);

  auto res = painter.width();
  painter.dispose();
  return res;
  // TODO 暂时不能用try catch finally in C++
  // try {
  // return painter.width();
  // } catch (...) {
  // throw;
  // } finally {
  // painter.dispose();
  // }
}

double TextPainter::computeMaxIntrinsicWidth(
    const std::shared_ptr<InlineSpan> text,
    const TextDirection& textDirection,
    const TextAlign& textAlign,
    double textScaleFactor,
    std::shared_ptr<TextScaler> textScaler,
    int64_t maxLines,
    std::shared_ptr<std::string> ellipsis,
    std::shared_ptr<Locale> locale,
    std::shared_ptr<StrutStyle> strutStyle,
    const TextWidthBasis& textWidthBasis,
    std::shared_ptr<TextHeightBehavior> textHeightBehavior,
    double minWidth,
    double maxWidth) {
  assert(textScaleFactor == 1.0 || *textScaler == *(TextScaler::noScaling()));

  TextPainter painter(text, textAlign,
                      textDirection, 1.0,
                      (*textScaler == *TextScaler::noScaling()
                           ? TextScaler::linear(textScaleFactor)
                           : textScaler),
                      maxLines, ellipsis, locale, strutStyle, textWidthBasis,
                      textHeightBehavior);

  // Layout the painter
  painter.layout(minWidth, maxWidth);

  auto res = painter.maxIntrinsicWidth();
  painter.dispose();
  return res;
  // TODO 暂时不能用try catch finally in C++
  // try {
  // return painter.maxIntrinsicWidth();
  // } catch (...) {
  // throw;
  // } finally {
  // painter.dispose();
  // }
}

}  // namespace keels
