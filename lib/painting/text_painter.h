#ifndef TEXT_PAINTER_H
#define TEXT_PAINTER_H

#include <cmath>
#include <cstdint>
#include <functional>
#include <string>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/foundation/collections.h"
#include "flutter/lib/foundation/constants.h"
#include "flutter/lib/foundation/utils.h"
#include "flutter/lib/services/text_editing.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/text.h"
#include "flutter/lib/ui/uilocale.h"
#include "inline_span.h"
#include "placeholder_span.h"
#include "text_scaler.h"

namespace keels {
class StrutStyle;

class PlaceholderDimensions {
 public:
  PlaceholderDimensions(Size size,
                        PlaceholderAlignment alignment,
                        double baselineOffset = 0.0,
                        TextBaseline baseline = TextBaseline::ALPHABETIC);

  static const PlaceholderDimensions empty;
  Size size;
  PlaceholderAlignment alignment;
  double baselineOffset;
  TextBaseline baseline;
  bool operator==(const PlaceholderDimensions& other) const;
  bool operator!=(const PlaceholderDimensions& other) const;
  // PlaceholderDimensions& operator=(const PlaceholderDimensions& other) {
  //   if (this != &other) {
  //     size = other.size;
  //     alignment = other.alignment;
  //     baselineOffset = other.baselineOffset;
  //     baseline = other.baseline;
  //   }
  //   return *this;
  // }
  size_t hash() const;
  std::string toString() const;
};

// TODO 适配services/text_buondary后删除
using UntilPredicate = std::function<bool(int64_t, bool)>;
// TODO 适配services/text_buondary后删除
class TextBoundary {
 public:
  virtual ~TextBoundary() = default;
  virtual TextRange getTextBoundaryAt(int position) { return TextRange(0, 0); }
  virtual int64_t getLeadingTextBoundaryAt(int64_t position) const { return 0; }
  virtual int64_t getTrailingTextBoundaryAt(int64_t position) const {
    return 0;
  }
};

class WordBoundary : public TextBoundary {
 public:
  /// Creates a WordBoundary with the text and layout information.
  WordBoundary(const InlineSpan& text, Paragraph& paragraph);

  TextRange getTextBoundaryAt(int position) override;

  // Combines two UTF-16 code units (high surrogate + low surrogate) into a
  // single code point that represents a supplementary character.
  static int64_t _codePointFromSurrogates(int64_t highSurrogate,
                                          int64_t lowSurrogate);

  // The Runes class does not provide random access with a code unit offset.
  int64_t _codePointAt(int64_t index) const;

  static bool _isNewline(int64_t codePoint);

  bool _skipSpacesAndPunctuations(int64_t offset, bool forward);

  /// Returns a TextBoundary suitable for handling keyboard navigation
  /// commands that change the current selection word by word.
  ///
  /// This TextBoundary is used by text widgets in the flutter framework to
  /// provide default implementation for text editing shortcuts, for example,
  /// "delete to the previous word".
  ///
  /// The implementation applies the same set of rules WordBoundary uses,
  /// except that word breaks end on a space separator or a punctuation will be
  /// skipped, to match the behavior of most platforms. Additional rules may be
  /// added in the future to better match platform behaviors.
  const std::shared_ptr<TextBoundary> moveByWordBoundary();

 private:
  const InlineSpan& _text;
  Paragraph& _paragraph;

  mutable std::shared_ptr<TextBoundary> _moveByWordBoundary;
};

class _UntilTextBoundary : public TextBoundary {
 public:
  // Constructor
  _UntilTextBoundary(const UntilPredicate& predicate,
                     const TextBoundary& textBoundary);

  // Method to get leading text boundary at a given position
  int64_t getLeadingTextBoundaryAt(int64_t position) const override;

  // Method to get trailing text boundary at a given position
  int64_t getTrailingTextBoundaryAt(int64_t position) const override;

 private:
  UntilPredicate _predicate;
  const TextBoundary& _textBoundary;
};

/// How overflowing text should be handled.
///
/// A [TextOverflow] can be passed to [Text] and [RichText] via their
/// [Text.overflow] and [RichText.overflow] properties respectively.
enum class TextOverflow {
  /// Clip the overflowing text to fix its container.
  CLIP,

  /// Fade the overflowing text to transparent.
  FADE,

  /// Use an ellipsis to indicate that the text has overflowed.
  ELLIPSIS,

  /// Render overflowing text outside of its container.
  VISIBLE,
};

enum class TextWidthBasis {
  /// multiline text will take up the full width given by the parent. For single
  /// line text, only the minimum amount of width needed to contain the text
  /// will be used. A common use case for this is a standard series of
  /// paragraphs.
  PARENT,

  /// The width will be exactly enough to contain the longest line and no
  /// longer. A common use case for this is chat bubbles.
  LONGEST_LINE,
};

class LineCaretMetrics {
 public:
  Offset offset;
  TextDirection writingDirection;

  LineCaretMetrics(Offset off, TextDirection dir);

  LineCaretMetrics shift(const Offset& delta) const;
};

class _TextLayout {
 public:
  _TextLayout(fml::RefPtr<Paragraph> paragraph,
              TextDirection writingDirection,
              const std::string& rawString);

  bool getDebugDisposed() const { return paragraph->debugDisposed; }
  double getWidth() const { return paragraph->width(); }
  double getHeight() const { return paragraph->height(); }
  double getMinIntrinsicLineExtent() const {
    return paragraph->minIntrinsicWidth();
  }
  double getMaxIntrinsicLineExtent() const {
    return paragraph->maxIntrinsicWidth();
  }
  double getLongestLine() const { return paragraph->longestLine(); }

  double getDistanceToBaseline(TextBaseline baseline) const;

  LineCaretMetrics getEndOfTextCaretMetrics() const;

  void setParagraph(fml::RefPtr<Paragraph> paragraph);

  fml::RefPtr<Paragraph> paragraph;
  LineCaretMetrics computeEndOfTextCaretAnchorOffset() const;
  double contentWidthFor(double minWidth,
                         double maxWidth,
                         TextWidthBasis widthBasis) const;

 private:
  TextDirection writingDirection;
  std::string rawString;

  mutable std::optional<LineCaretMetrics> originalEndOfTextCaretMetrics;
};

class TextPainterLayoutCacheWithOffset {
 public:
  TextPainterLayoutCacheWithOffset(std::shared_ptr<_TextLayout> layout,
                                   double textAlignment,
                                   double layoutMaxWidth,
                                   double contentWidth);

  std::shared_ptr<_TextLayout> layout;
  double textAlignment;
  double layoutMaxWidth;
  double contentWidth;
  int64_t previousCaretPositionKey;

  Offset getPaintOffset() const;

  fml::RefPtr<Paragraph> getParagraph() const;

  bool resizeToFit(double minWidth, double maxWidth, TextWidthBasis widthBasis);

  // ---- Cached Values ----
  std::vector<TextBox> getInlinePlaceholderBoxes();
  std::vector<LineMetrics> getLineMetrics();

 private:
  std::optional<std::vector<TextBox>> cachedInlinePlaceholderBoxes;
  std::optional<std::vector<LineMetrics>> cachedLineMetrics;
};

class TextPainter {
 public:
  TextPainter(std::shared_ptr<InlineSpan> text = nullptr,
              TextAlign textAlign = TextAlign::START,
              std::shared_ptr<TextDirection> textDirection = nullptr,
              double textScaleFactor = 1.0,
              TextScaler* textScaler = TextScaler::noScaling,
              std::shared_ptr<int64_t> maxLines = nullptr,
              std::shared_ptr<std::string> ellipsis = nullptr,
              std::shared_ptr<Locale> locale = nullptr,
              std::shared_ptr<StrutStyle> strutStyle = nullptr,
              TextWidthBasis textWidthBasis = TextWidthBasis::PARENT,
              std::shared_ptr<TextHeightBehavior> textHeightBehavior = nullptr,
              std::optional<std::vector<PlaceholderDimensions>>
                  placeholderDimensions = std::nullopt,
              std::shared_ptr<LineCaretMetrics> caretMetrics = nullptr);

  bool _debugAssertTextLayoutIsValid();

  /// The (potentially styled) text to paint.
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  /// This and [textDirection] must be non-null before you call [layout].
  ///
  /// The [InlineSpan] this provides is in the form of a tree that may contain
  /// multiple instances of [TextSpan]s and [WidgetSpan]s. To obtain a plain
  /// text representation of the contents of this [TextPainter], use
  /// [plainText].
  std::shared_ptr<InlineSpan> getText() const;
  void setText(const std::shared_ptr<InlineSpan>& value);

  /// Returns a plain text version of the text to paint.
  ///
  /// This uses [InlineSpan.toPlainText] to get the full contents of all nodes
  /// in the tree.
  std::string getPlainText();

  /// How the text should be aligned horizontally.
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  ///
  /// The [textAlign] property defaults to [TextAlign.start].
  TextAlign getTextAlign() const;
  void setTextAlign(TextAlign value);

  /// The default directionality of the text.
  ///
  /// This controls how the [TextAlign.start], [TextAlign.end], and
  /// [TextAlign.justify] values of [textAlign] are resolved.
  ///
  /// This is also used to disambiguate how to render bidirectional text. For
  /// example, if the [text] is an English phrase followed by a Hebrew phrase,
  /// in a [TextDirection.ltr] context the English phrase will be on the left
  /// and the Hebrew phrase to its right, while in a [TextDirection.rtl]
  /// context, the English phrase will be on the right and the Hebrew phrase on
  /// its left.
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  ///
  /// This and [text] must be non-null before you call [layout].
  std::shared_ptr<TextDirection> getTextDirection() const;
  void setTextDirection(const std::shared_ptr<TextDirection>& value);

  /// Marks this text painter's layout information as dirty and removes cached
  /// information.
  ///
  /// Uses this method to notify text painter to relayout in the case of
  /// layout changes in engine. In most cases, updating text painter properties
  /// in framework will automatically invoke this method.
  void markNeedsLayout();

  /// Deprecated. Will be removed in a future version of Flutter. Use
  /// [textScaler] instead.
  ///
  /// The number of font pixels for each logical pixel.
  ///
  /// For example, if the text scale factor is 1.5, text will be 50% larger than
  /// the specified font size.
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  void setTextScaleFactor(double value);
  double getTextScaleFactor();

  /// {@template flutter.painting.textPainter.textScaler}
  /// The font scaling strategy to use when laying out and rendering the text.
  ///
  /// The value usually comes from [MediaQuery.textScalerOf], which typically
  /// reflects the user-specified text scaling value in the platform's
  /// accessibility settings. The [TextStyle.fontSize] of the text will be
  /// adjusted by the [TextScaler] before the text is laid out and rendered.
  /// {@endtemplate}
  ///
  /// The [layout] method must be called after [textScaler] changes as it
  /// affects the text layout.
  TextScaler* getTextScaler() const;
  void setTextScaler(TextScaler* value);

  /// The string used to ellipsize overflowing text. Setting this to a non-empty
  /// string will cause this string to be substituted for the remaining text
  /// if the text can not fit within the specified maximum width.
  ///
  /// Specifically, the ellipsis is applied to the last line before the line
  /// truncated by [maxLines], if [maxLines] is non-null and that line overflows
  /// the width constraint, or to the first line that is wider than the width
  /// constraint, if [maxLines] is null. The width constraint is the `maxWidth`
  /// passed to [layout].
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  ///
  /// The higher layers of the system, such as the [Text] widget, represent
  /// overflow effects using the [TextOverflow] enum. The
  /// [TextOverflow.ellipsis] value corresponds to setting this property to
  /// U+2026 HORIZONTAL ELLIPSIS (…).
  std::shared_ptr<std::string> getEllipsis() const;
  void setEllipsis(std::shared_ptr<std::string> value);

  /// The locale used to select region-specific glyphs.
  std::shared_ptr<Locale> getLocale() const;
  void setLocale(std::shared_ptr<Locale> value);

  /// An optional maximum number of lines for the text to span, wrapping if
  /// necessary.
  ///
  /// If the text exceeds the given number of lines, it is truncated such that
  /// subsequent lines are dropped.
  ///
  /// After this is set, you must call [layout] before the next call to [paint].
  std::shared_ptr<int64_t> getMaxLines() const;
  void setMaxLines(std::shared_ptr<int64_t> value);

  /// {@template flutter.painting.textPainter.strutStyle}
  /// The strut style to use. Strut style defines the strut, which sets minimum
  /// vertical layout metrics.
  ///
  /// Omitting or providing null will disable strut.
  ///
  /// Omitting or providing null for any properties of [StrutStyle] will result
  /// in default values being used. It is highly recommended to at least specify
  /// a [StrutStyle.fontSize].
  ///
  /// See [StrutStyle] for details.
  /// {@endtemplate}
  std::shared_ptr<StrutStyle> getStrutStyle() const;
  void setStrutStyle(std::shared_ptr<StrutStyle> value);

  TextWidthBasis getTextWidthBasis() const;
  void setTextWidthBasis(TextWidthBasis value);

  std::shared_ptr<TextHeightBehavior> getTextHeightBehavior() const;
  void setTextHeightBehavior(std::shared_ptr<TextHeightBehavior> value);

  /// An ordered list of [TextBox]es that bound the positions of the
  /// placeholders
  /// in the paragraph.
  ///
  /// Each box corresponds to a [PlaceholderSpan] in the order they were defined
  /// in the [InlineSpan] tree.
  std::vector<TextBox> getInlinePlaceholderBoxes();

  /// Sets the dimensions of each placeholder in [text].
  ///
  /// The number of [PlaceholderDimensions] provided should be the same as the
  /// number of [PlaceholderSpan]s in text. Passing in an empty or null `value`
  /// will do nothing.
  ///
  /// If [layout] is attempted without setting the placeholder dimensions, the
  /// placeholders will be ignored in the text layout and no valid
  /// [inlinePlaceholderBoxes] will be returned.
  void setPlaceholderDimensions(
      const std::optional<std::vector<PlaceholderDimensions>>& value);

  ParagraphStyle _createParagraphStyle(
      std::shared_ptr<TextAlign> textAlignOverride);

  fml::RefPtr<Paragraph> _createLayoutTemplate();

  fml::RefPtr<Paragraph> _getOrCreateLayoutTemplate();

  /// The height of a space in [text] in logical pixels.
  ///
  /// Not every line of text in [text] will have this height, but this height
  /// is "typical" for text in [text] and useful for sizing other objects
  /// relative a typical line of text.
  ///
  /// Obtaining this value does not require calling [layout].
  ///
  /// The style of the [text] property is used to determine the font settings
  /// that contribute to the [preferredLineHeight]. If [text] is null or if it
  /// specifies no styles, the default [TextStyle] values are used (a 10 pixel
  /// sans-serif font).
  double getPreferredLineHeight();

  // Constructors, destructors, and other methods should be defined as needed

  /// The width at which decreasing the width of the text would prevent it from
  /// painting itself completely within its bounds.
  ///
  /// Valid only after [layout] has been called.
  double minIntrinsicWidth();

  /// The width at which increasing the width of the text no longer decreases
  /// the height.
  ///
  /// Valid only after [layout] has been called.
  double maxIntrinsicWidth();

  /// The horizontal space required to paint this text.
  ///
  /// Valid only after [layout] has been called.
  double width();

  /// The vertical space required to paint this text.
  ///
  /// Valid only after [layout] has been called.
  double height();

  /// The amount of space required to paint this text.
  ///
  /// Valid only after [layout] has been called.
  Size size();

  bool debugDisposed() const;

  // Returns the distance from the top of the text to the first baseline of the
  // given type.
  //
  // Valid only after `layout` has been called.
  double computeDistanceToActualBaseline(TextBaseline baseline);

  // Whether any text was truncated or ellipsized.
  //
  // If `maxLines` is not null, this is true if there were more lines to be
  // drawn than the given `maxLines`, and thus at least one line was omitted in
  // the output; otherwise it is false.
  //
  // If `maxLines` is null, this is true if `ellipsis` is not the empty string
  // and there was a line that overflowed the `maxWidth` argument passed to
  // `layout`; otherwise it is false.
  //
  // Valid only after `layout` has been called.
  bool getDidExceedMaxLines();

  // classes are already implemented
  // Creates a ui.Paragraph using the current configurations in this class and
  // assigns it to _paragraph.
  fml::RefPtr<Paragraph> _createParagraph(const InlineSpan& text);

  /// Computes the visual position of the glyphs for painting the text.
  ///
  /// The text will layout with a width that's as close to its max intrinsic
  /// width (or its longest line, if [textWidthBasis] is set to
  /// [TextWidthBasis.parent]) as possible while still being greater than or
  /// equal to `minWidth` and less than or equal to `maxWidth`.
  ///
  /// The [text] and [textDirection] properties must be non-null before this is
  /// called.
  void layout(double minWidth = 0.0,
              double maxWidth = std::numeric_limits<double>::infinity());

  double _computePaintOffsetFraction(TextAlign textAlign,
                                     TextDirection textDirection);

  /// Paints the text onto the given canvas at the given offset.
  ///
  /// Valid only after [layout] has been called.
  ///
  /// If you cannot see the text being painted, check that your text color does
  /// not conflict with the background on which you are drawing. The default
  /// text color is white (to contrast with the default black background color),
  /// so if you are writing an application with a white background, the text
  /// will not be visible by default.
  ///
  /// To set the text style, specify a [TextStyle] when creating the [TextSpan]
  /// that you pass to the [TextPainter] constructor or to the [text] property.
  void paint(const flutter::Canvas& canvas, const Offset& offset);

  /**
   * @brief Returns true if value falls in the valid range of the UTF16
   * encoding.
   *
   * @param value The value to check.
   * @return true if value is within the valid UTF16 range, false otherwise.
   */
  static bool _isUTF16(int64_t value);

  /**
   * @brief Returns true iff the given value is a valid UTF-16 high (first)
   * surrogate. The value must be a UTF-16 code unit, meaning it must be in the
   * range 0x0000-0xFFFF.
   *
   * See also:
   *   *
   * https://en.wikipedia.org/wiki/UTF-16#Code_points_from_U+010000_to_U+10FFFF
   *   * [isLowSurrogate], which checks the same thing for low (second)
   * surrogates.
   *
   * @param value The value to check.
   * @return true if value is a high surrogate, false otherwise.
   */
  static bool isHighSurrogate(int64_t value);

  /**
   * @brief Returns true iff the given value is a valid UTF-16 low (second)
   * surrogate. The value must be a UTF-16 code unit, meaning it must be in the
   * range 0x0000-0xFFFF.
   *
   * See also:
   *   *
   * https://en.wikipedia.org/wiki/UTF-16#Code_points_from_U+010000_to_U+10FFFF
   *   * [isHighSurrogate], which checks the same thing for high (first)
   * surrogates.
   *
   * @param value The value to check.
   * @return true if value is a low surrogate, false otherwise.
   */
  static bool isLowSurrogate(int64_t value);

  std::optional<int64_t> getOffsetAfter(int64_t offset);
  std::optional<int64_t> getOffsetBefore(int64_t offset);

  /// {@template flutter.painting.textPainter.getFullHeightForCaret}
  /// Returns the strut bounded height of the glyph at the given `position`.
  /// {@endtemplate}
  ///
  /// Valid only after [layout] has been called.
  double getFullHeightForCaret(const TextPosition& position,
                               const Rect& caretPrototype);

  bool isNewlineAtOffset(int64_t offset);

  Offset getOffsetForCaret(const TextPosition& position,
                           const Rect& caretPrototype);

  std::shared_ptr<LineCaretMetrics> _computeCaretMetrics(
      const TextPosition& position);

  TextBox _shiftTextBox(const TextBox& box, const Offset& offset);

  /// Returns a list of rects that bound the given selection.
  ///
  /// The [selection] must be a valid range (with [TextSelection.isValid]
  /// true).
  ///
  /// The [boxHeightStyle] and [boxWidthStyle] arguments may be used to
  /// select the shape of the [TextBox]s. These properties default to
  /// [BoxHeightStyle::tight] and [BoxWidthStyle::tight] respectively.
  ///
  /// A given selection might have more than one rect if this text painter
  /// contains bidirectional text because logically contiguous text might
  /// not be visually contiguous.
  ///
  /// Leading or trailing newline characters will be represented by
  /// zero-width `TextBox`es.
  ///
  /// The method only returns `TextBox`es of glyphs that are entirely
  /// enclosed by the given `selection`: a multi-code-unit glyph will be
  /// excluded if only part of its code units are in `selection`.
  std::vector<TextBox> getBoxesForSelection(
      const TextSelection& selection,
      BoxHeightStyle boxHeightStyle = BoxHeightStyle::TIGHT,
      BoxWidthStyle boxWidthStyle = BoxWidthStyle::TIGHT);

  /// Returns the [GlyphInfo] of the glyph closest to the given `offset` in the
  /// paragraph coordinate system, or null if the text is empty, or is entirely
  /// clipped or ellipsized away.
  ///
  /// This method first finds the line closest to `offset.dy`, and then returns
  /// the [GlyphInfo] of the closest glyph(s) within that line.
  std::shared_ptr<GlyphInfo> getClosestGlyphForOffset(const Offset& offset);

  /// Returns the closest position within the text for the given pixel offset.
  TextPosition getPositionForOffset(const Offset& offset);

  /// {@template flutter.painting.TextPainter.getWordBoundary}
  /// Returns the text range of the word at the given offset. Characters not
  /// part of a word, such as spaces, symbols, and punctuation, have word breaks
  /// on both sides. In such cases, this method will return a text range that
  /// contains the given text position.
  ///
  /// Word boundaries are defined more precisely in Unicode Standard Annex #29
  /// <http://www.unicode.org/reports/tr29/#Word_Boundaries>.
  /// {@endtemplate}
  TextRange getWordBoundary(const TextPosition& position);

  /// {@template flutter.painting.TextPainter.wordBoundaries}
  /// Returns a [TextBoundary] that can be used to perform word boundary
  /// analysis on the current [text].
  ///
  /// This [TextBoundary] uses word boundary rules defined in [Unicode Standard
  /// Annex #29](http://www.unicode.org/reports/tr29/#Word_Boundaries).
  /// {@endtemplate}
  ///
  /// Currently word boundary analysis can only be performed after [layout]
  /// has been called.
  WordBoundary getWordBoundaries() const;

  /// Returns the text range of the line at the given offset.
  ///
  /// The newline (if any) is not returned as part of the range.
  TextRange getLineBoundary(const TextPosition& position);

  LineMetrics _shiftLineMetrics(const LineMetrics& metrics,
                                const Offset& offset);

  /// Returns the full list of [LineMetrics] that describe in detail the various
  /// metrics of each laid out line.
  ///
  /// The [LineMetrics] list is presented in the order of the lines they
  /// represent. For example, the first line is in the zeroth index.
  ///
  /// [LineMetrics] contains measurements such as ascent, descent, baseline, and
  /// width for the line as a whole, and may be useful for aligning additional
  /// widgets to a particular line.
  ///
  /// Valid only after [layout] has been called.
  std::vector<LineMetrics> computeLineMetrics();

  /// Releases the resources associated with this painter.
  ///
  /// After disposal this painter is unusable.
  void dispose();

  /// Computes the width of a configured [TextPainter].
  ///
  /// This is a convenience method that creates a text painter with the supplied
  /// parameters, lays it out with the supplied [minWidth] and [maxWidth], and
  /// returns its [TextPainter.width] making sure to dispose the underlying
  /// resources. Doing this operation is expensive and should be avoided
  /// whenever it is possible to preserve the [TextPainter] to paint the
  /// text or get other information about it.
  static double computeWidth(
      const std::shared_ptr<InlineSpan> text,
      const TextDirection& textDirection,
      const TextAlign& textAlign = TextAlign::START,
      double textScaleFactor = 1.0,
      TextScaler* textScaler = TextScaler::noScaling,
      std::shared_ptr<int64_t> maxLines = nullptr,
      std::shared_ptr<std::string> ellipsis = nullptr,
      std::shared_ptr<Locale> locale = nullptr,
      std::shared_ptr<StrutStyle> strutStyle = nullptr,
      TextWidthBasis textWidthBasis = TextWidthBasis::PARENT,
      std::shared_ptr<TextHeightBehavior> textHeightBehavior = nullptr,
      double minWidth = 0.0,
      double maxWidth = std::numeric_limits<double>::infinity());

  /// Computes the max intrinsic width of a configured [TextPainter].
  ///
  /// This is a convenience method that creates a text painter with the supplied
  /// parameters, lays it out with the supplied [minWidth] and [maxWidth], and
  /// returns its [TextPainter.maxIntrinsicWidth] making sure to dispose the
  /// underlying resources. Doing this operation is expensive and should be
  /// avoided whenever it is possible to preserve the [TextPainter] to paint the
  /// text or get other information about it.
  static double computeMaxIntrinsicWidth(
      const std::shared_ptr<InlineSpan> text,
      const TextDirection& textDirection,
      const TextAlign& textAlign = TextAlign::START,
      double textScaleFactor = 1.0,
      TextScaler* textScaler = TextScaler::noScaling,
      std::shared_ptr<int64_t> maxLines = nullptr,
      std::shared_ptr<std::string> ellipsis = nullptr,
      std::shared_ptr<Locale> locale = nullptr,
      std::shared_ptr<StrutStyle> strutStyle = nullptr,
      TextWidthBasis textWidthBasis = TextWidthBasis::PARENT,
      std::shared_ptr<TextHeightBehavior> textHeightBehavior = nullptr,
      double minWidth = 0.0,
      double maxWidth = std::numeric_limits<double>::infinity());

 private:
  std::shared_ptr<InlineSpan> text_;
  TextAlign textAlign_;
  std::shared_ptr<TextDirection> textDirection_;
  TextScaler* textScaler_;
  TextScaler* textScaler;  // Deprecated
  std::shared_ptr<int64_t> maxLines_;
  std::shared_ptr<std::string> ellipsis_;
  std::shared_ptr<Locale> locale_;
  std::shared_ptr<StrutStyle> strutStyle_;
  TextWidthBasis textWidthBasis_;
  std::shared_ptr<TextHeightBehavior> textHeightBehavior_;

  std::shared_ptr<std::string> cachedPlainText_;
  fml::RefPtr<Paragraph> layoutTemplate_;
  std::shared_ptr<TextPainterLayoutCacheWithOffset> layoutCache_;
  std::shared_ptr<StackTrace> debugMarkNeedsLayoutCallStack_;

  std::optional<std::vector<PlaceholderDimensions>> placeholderDimensions_;

  std::shared_ptr<LineCaretMetrics> _caretMetrics;

  Paragraph createLayoutTemplate();

  bool debugNeedsRelayout_ = true;
  bool rebuildParagraphForPaint_ = true;
  bool _disposed = false;

  void disposeLayoutTemplate();
};

}  // namespace keels
#endif  // TEXT_PAINTER_H
