// #ifdef ENABLE_RUN_CAPSULE

#ifndef KEELS_LIB_UI_TEXT_H_
#define KEELS_LIB_UI_TEXT_H_

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iomanip>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/base/lerp.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/ui/text/paragraph.h"
#include "flutter/lib/ui/text/paragraph_builder.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/uilocale.h"

namespace keels {

enum class FontStyle : int32_t { NORMAL, ITALIC };
enum class TextDirection : int32_t { RTL, LTR };
class FontWeight {
 public:
  FontWeight(int index, int value) : index(index), value(value) {}

  /// Thin, the least thick.
  static const FontWeight w100;

  /// Extra-light.
  static const FontWeight w200;

  /// Light.
  static const FontWeight w300;

  /// Normal / regular / plain.
  static const FontWeight w400;

  /// Medium. 
  static const FontWeight w500;

  /// Semi-bold. 
  static const FontWeight w600;

  /// Bold.
  static const FontWeight w700;

  /// Extra-bold.
  static const FontWeight w800;

  /// Black, the most thick.  
  static const FontWeight w900;

  /// The default font weight.
  static const FontWeight normal;

  /// A commonly used font weight that is heavier than normal.
  static const FontWeight bold;

  /// A list of all the font weights.  
  static const std::vector<FontWeight> values;

  int getIndex() const { return index; }
  int getValue() const { return value; }

  static FontWeight lerp(const FontWeight* a, const FontWeight* b, double t);

  bool operator==(const FontWeight& other) const;
  bool operator!=(const FontWeight& other) const;

  std::string toString() const;

 private:
  int index;  // The encoded integer value of this font weight.
  int value;  // The thickness value of this font weight.
};

class FontFeature {
 public:
  FontFeature(const std::string& feature, int value = 1)
      : feature(feature), value(value) {
    //   assert(feature.length == 4, 'Feature tag must be exactly four
    //   characters long.'),
    // assert(value >= 0, 'Feature value must be zero or a positive integer.');
  }

  static FontFeature enable(const std::string& feature);
  static FontFeature disable(const std::string& feature);
  static FontFeature characterVariant(int value);

  static FontFeature localeAware(bool enable = true);
  static FontFeature notationalForms(int value = 1);
  static FontFeature swash(int value = 1);
  static FontFeature stylisticSet(int value);
  FontFeature alternative();

#define CREATE_FONT_FEATURE_FUNCTION(function_name, feature_name) \
  static FontFeature function_name() { return FontFeature(feature_name, 1); }

  CREATE_FONT_FEATURE_FUNCTION(alternativeFractions, "afrc")
  CREATE_FONT_FEATURE_FUNCTION(contextualAlternates, "calt")
  CREATE_FONT_FEATURE_FUNCTION(caseSensitiveForms, "case")
  CREATE_FONT_FEATURE_FUNCTION(denominator, "dnom")
  CREATE_FONT_FEATURE_FUNCTION(fractions, "frac")
  CREATE_FONT_FEATURE_FUNCTION(historicalForms, "hist")
  CREATE_FONT_FEATURE_FUNCTION(historicalLigatures, "hlig")
  CREATE_FONT_FEATURE_FUNCTION(liningFigures, "lnum")
  CREATE_FONT_FEATURE_FUNCTION(numerators, "numr")
  CREATE_FONT_FEATURE_FUNCTION(oldstyleFigures, "onum")
  CREATE_FONT_FEATURE_FUNCTION(ordinalForms, "ordn")
  CREATE_FONT_FEATURE_FUNCTION(proportionalFigures, "pnum")
  CREATE_FONT_FEATURE_FUNCTION(randomize, "rand")
  CREATE_FONT_FEATURE_FUNCTION(stylisticAlternates, "salt")
  CREATE_FONT_FEATURE_FUNCTION(scientificInferiors, "sinf")
  CREATE_FONT_FEATURE_FUNCTION(subscripts, "subs")
  CREATE_FONT_FEATURE_FUNCTION(superscripts, "sups")
  CREATE_FONT_FEATURE_FUNCTION(tabularFigures, "tnum")
  CREATE_FONT_FEATURE_FUNCTION(slashedZero, "zero")

  static constexpr int _kEncodedSize = 0;

  std::string getFeature() const { return feature; }
  int getValue() { return value; }

  void _encode(std::vector<uint8_t>& byteData) const;
  bool operator==(const FontFeature& other) const;
  int hashCode() const;
  std::string toString() const;

 private:
  std::string feature;
  int value;
};

class FontVariation {
  public:
  FontVariation(const std::string& axis, double value)
      : axis(axis), value(value) {
    assert(axis.length() ==
           4);  // Axis tag must be exactly four characters long
    assert(value >= -32768.0 &&
           value < 32768.0);  // Value must be within the valid range
  }

  // Constructor for FontVariation class with specific axis tags
  static FontVariation italic(double value);
  static FontVariation opticalSize(double value);
  static FontVariation slant(double value);
  static FontVariation width(double value);
  static FontVariation weight(double value);

  static constexpr int _kEncodedSize = 0;

  void _encode(std::vector<uint8_t>& byteData) const;

  bool operator==(const FontVariation& other) const;

  int hashCode() const;

  std::string toString() const;

  static FontVariation lerp(const FontVariation* a,
                            const FontVariation* b,
                            double t);

 private:
  std::string axis;
  double value;
};

/// A range of characters in a string of text.
class TextRange {
 public:
  TextRange(int start, int end) ;

  static TextRange collapsed(int offset) ;

  static const TextRange empty;

  int getStart() const;
  int getEnd() const;
  bool isValid() const ;
  bool isCollapsed() const ;
  bool isNormalized() const ;

  std::string textBefore(const std::string& text) const ;
  std::string textAfter(const std::string& text) const ;

  std::string textInside(const std::string& text) const;

  bool operator==(const TextRange& other) const ;
  size_t hashCode() const ;
  std::string toString() const;

 private:
  int start;
  int end;
};

class GlyphInfo {
 public:
  Rect graphemeClusterLayoutBounds;
  TextRange graphemeClusterCodeUnitRange;
  TextDirection writingDirection;

  GlyphInfo(const Rect& bounds,
            const TextRange& codeUnitRange,
            TextDirection direction);

  // Static constructor for creating GlyphInfo with specific arguments (similar
  // to Dart's private constructor)
  static GlyphInfo create(double left,
                          double top,
                          double right,
                          double bottom,
                          int graphemeStart,
                          int graphemeEnd,
                          bool isLTR) ;

  bool operator==(const GlyphInfo& other) const;
  size_t hashCode() ;
  std::string toString() const ;
};

enum class TextAlign {
  LEFT,     // Align the text on the left edge of the container.
  RIGHT,    // Align the text on the right edge of the container.
  CENTER,   // Align the text in the center of the container.
  JUSTIFY,  // Stretch lines of text to fill the width of the container.
  START,    // Align the text on the leading edge of the container.
  END       // Align the text on the trailing edge of the container.
};

enum class TextBaseline {
  ALPHABETIC,  // The horizontal line used to align the bottom of glyphs for
               // alphabetic characters.
  IDEOGRAPHIC  // The horizontal line used to align ideographic characters.
};

class TextDecoration {
 public:
  explicit TextDecoration(int mask);

  static TextDecoration combine(
      const std::vector<TextDecoration>& decorations);
  bool contains(const TextDecoration& other) const ;

    /// Do not draw a decoration
  static const TextDecoration none ;

    /// Draw a line underneath each line of text
  static const TextDecoration underline;

    /// Draw a line above each line of text
  static const TextDecoration overline;

    /// Draw a line through each line of text
  static const TextDecoration lineThrough;

  bool operator==(const TextDecoration& other) const ;

  int hashCode() const ;

  int getMask() const ;

  std::string toString() const ;

 private:
  int _mask;
};

enum class TextDecorationStyle {
  SOLID,    // Draw a solid line
  DOUBLE_,  // Draw two lines
  DOTTED,   // Draw a dotted line
  DASHED,   // Draw a dashed line
  WAVY      // Draw a sinusoidal line
};

enum class TextLeadingDistribution {
  PROPORTIONAL,  // Distributes leading proportionally above and below the text
  EVEN           // Distributes leading evenly above and below the text
};

class TextHeightBehavior {
 public:
  TextHeightBehavior(bool applyHeightToFirstAscent = true,
                     bool applyHeightToLastDescent = true,
                     TextLeadingDistribution leadingDistribution =
                         TextLeadingDistribution::PROPORTIONAL);

  TextHeightBehavior(int encoded, TextLeadingDistribution leadingDistribution);

  int _encode() const ;

  bool operator==(const TextHeightBehavior& other) const ;
  size_t hashCode() const ;
  std::string toString() const ;

  bool applyHeightToFirstAscent;  // Whether to apply the height modifier to the
                                  // ascent of the first line
  bool applyHeightToLastDescent;  // Whether to apply the height modifier to the
                                  // descent of the last line
  TextLeadingDistribution leadingDistribution; 
  std::string textLeadingDistributionToString(
    TextLeadingDistribution distribution) const;
};

std::vector<int32_t> _encodeTextStyle(
    const std::optional<Color>& color,
    const std::optional<TextDecoration>& decoration,
    const std::optional<Color>& decorationColor,
    const std::optional<TextDecorationStyle>& decorationStyle,
    const std::optional<double>& decorationThickness,
    const std::optional<FontWeight>& fontWeight,
    const std::optional<FontStyle>& fontStyle,
    const std::optional<TextBaseline>& textBaseline,
    const std::optional<std::string>& fontFamily,
    const std::optional<std::vector<std::string>>& fontFamilyFallback,
    const std::optional<double>& fontSize,
    const std::optional<double>& letterSpacing,
    const std::optional<double>& wordSpacing,
    const std::optional<double>& height,
    const std::optional<Locale>& locale,
    const std::optional<Paint>& background,
    const std::optional<Paint>& foreground,
    const std::optional<std::vector<UIShadow>>& shadows,
    const std::optional<std::vector<FontFeature>>& fontFeatures,
    const std::optional<std::vector<FontVariation>>& fontVariations) ;

class UITextStyle {
 public:
 UITextStyle(
      std::optional<Color> color = std::nullopt,
      std::optional<TextDecoration> decoration = std::nullopt,
      std::optional<Color> decorationColor = std::nullopt,
      std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
      std::optional<double> decorationThickness = std::nullopt,
      std::optional<FontWeight> fontWeight = std::nullopt,
      std::optional<FontStyle> fontStyle = std::nullopt,
      std::optional<TextBaseline> textBaseline = std::nullopt,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
      std::optional<double> fontSize = std::nullopt,
      std::optional<double> letterSpacing = std::nullopt,
      std::optional<double> wordSpacing = std::nullopt,
      std::optional<double> height = std::nullopt,
      std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
      std::optional<Locale> locale = std::nullopt,
      std::optional<Paint> background = std::nullopt,
      std::optional<Paint> foreground = std::nullopt,
      std::optional<std::vector<UIShadow>> shadows = std::nullopt,
      std::optional<std::vector<FontFeature>> fontFeatures = std::nullopt,
      std::optional<std::vector<FontVariation>> fontVariations = std::nullopt);

  bool operator==(const UITextStyle& other) const ;
  size_t hashCode() ;
  std::string toString() const ;

 private:
  std::vector<int32_t> _encoded;
  std::string _fontFamily;
  std::optional<std::vector<std::string>> _fontFamilyFallback;
  std::optional<double> _fontSize;
  std::optional<double> _letterSpacing;
  std::optional<double> _wordSpacing;
  std::optional<double> _height;
  std::optional<double> _decorationThickness;
  std::optional<Locale> _locale;
  std::optional<Paint> _background;
  std::optional<Paint> _foreground;
  std::optional<std::vector<UIShadow>> _shadows;
  std::optional<std::vector<FontFeature>> _fontFeatures;
  std::optional<std::vector<FontVariation>> _fontVariations;
  std::optional<TextLeadingDistribution> _leadingDistribution;

  template <typename T>
  std::string toString(const std::optional<T>& opt) const ;
};

class UIStrutStyle {
  public:
  UIStrutStyle(std::optional<std::string> fontFamily = std::nullopt ,
              std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
              std::optional<double> fontSize = std::nullopt,
              std::optional<double> height = std::nullopt,
              std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
              std::optional<double> leading = std::nullopt,
              std::optional<FontWeight> fontWeight = std::nullopt,
              std::optional<FontStyle> fontStyle = std::nullopt,
              std::optional<bool> forceStrutHeight = std::nullopt);
 
   bool enabled() const;
 
   bool operator==(const UIStrutStyle& other) const ;
 
   size_t hashCode() const ;
 
  private:
   ByteData _encoded; 
   std::optional<std::string> _fontFamily;
   std::optional<std::vector<std::string>> _fontFamilyFallback;
   std::optional<TextLeadingDistribution> _leadingDistribution;
 };

std::vector<int32_t> _encodeParagraphStyle(
    std::optional<TextAlign> textAlign,
    std::optional<TextDirection> textDirection,
    std::optional<int> maxLines,
    std::optional<std::string> fontFamily,
    std::optional<double> fontSize,
    std::optional<double> height,
    std::optional<TextHeightBehavior> textHeightBehavior,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<UIStrutStyle> strutStyle,
    std::optional<std::string> ellipsis,    
    std::optional<Locale> locale) ;

class ParagraphStyle {
 public:
  ParagraphStyle(
      std::optional<TextAlign> textAlign = std::nullopt,
      std::optional<TextDirection> textDirection = std::nullopt,
      std::optional<int64_t> maxLines = std::nullopt,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<double> fontSize = std::nullopt,
      std::optional<double> height = std::nullopt,
      std::optional<TextHeightBehavior> textHeightBehavior = std::nullopt,
      std::optional<FontWeight> fontWeight = std::nullopt,
      std::optional<FontStyle> fontStyle = std::nullopt,
      std::optional<UIStrutStyle> strutStyle = std::nullopt,
      std::optional<std::string> ellipsis = std::nullopt,
      std::optional<Locale> locale = std::nullopt);

  bool operator==(const ParagraphStyle& other) const ;
  size_t hashCode() const ;
  std::string toString() const ;
  const std::vector<int32_t>& encoded() const ;
  TextLeadingDistribution leadingDistribution() const ;

 private:
  std::vector<int32_t> _encoded;
  std::optional<std::string> _fontFamily;
  std::optional<double> _fontSize;
  std::optional<double> _height;
  std::optional<UIStrutStyle> _strutStyle;
  std::optional<std::string> _ellipsis;
  std::optional<Locale> _locale;
  TextLeadingDistribution _leadingDistribution;
};

template <typename T>
bool listEquals(const std::vector<T>* a, const std::vector<T>* b) ;

ByteData _encodeStrut(
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize,
    std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<double> leading,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<bool> forceStrutHeight) ;



// dart:ParagraphBuilder
class NativeParagraphBuilder {
 public:
  NativeParagraphBuilder(const ParagraphStyle& style);

 private:
  TextLeadingDistribution defaultLeadingDistribution_;
  int placeholderCount_ = 0;
  std::vector<double> placeholderScales_ = std::vector<double>{};
};

// TextBox class
class TextBox {
 public:
  TextBox(double left,
          double top,
          double right,
          double bottom,
          TextDirection direction);

  double getStart() const ;
  double getEnd() const ;
  Rect toRect() const;

  // Equality operator
  bool operator==(const TextBox& other) const ;
  size_t hashCode() const ;

  // To string function (similar to Dart's toString)
  std::string toString() const ;
 private:
  double left;
  double top;
  double right;
  double bottom;
  TextDirection direction;
};

enum class TextAffinity { UPSTREAM, DOWNSTREAM };

class TextPosition {
 public:
  TextPosition(int offset, TextAffinity affinity = TextAffinity::DOWNSTREAM);

  // Equality operator
  bool operator==(const TextPosition& other) const ;

  // Hash code function (mimicking Dart's hashCode)
  size_t hashCode() const;

  // To string function (similar to Dart's toString)
  std::string toString() const;

  // Getter methods for offset and affinity
  int getOffset() const;
  TextAffinity getAffinity() const;

 private:
  int offset;             // The offset in the string
  TextAffinity affinity;  // The affinity (upstream or downstream)
};

class ParagraphConstraints {
 public:
  explicit ParagraphConstraints(double width) ;
  double getWidth() const ;
  bool operator==(const ParagraphConstraints& other) const;

  size_t hashCode() const ;
  std::string toString() const ;

 private:
  double width;  // The width constraint for the paragraph
};

enum class BoxHeightStyle {
  TIGHT,  // Provide tight bounding boxes that fit heights per run.
  MAX,    // Height of boxes will be the maximum height of all runs in the line.
  INCLUDE_LINE_SPACING_MIDDLE,  // Extends the top and bottom edge of the bounds
                                // to cover line spacing.
  INCLUDE_LINE_SPACING_TOP,  // Extends the top edge of the bounds to cover line
                             // spacing.
  INCLUDE_LINE_SPACING_BOTTOM,  // Extends the bottom edge of the bounds to
                                // cover line spacing.
  STRUT,  // Boxes based on the strut with consistent heights throughout the
          // entire paragraph.
};

enum class BoxWidthStyle {
  TIGHT,  // Provide tight bounding boxes that fit widths to the runs of each
          // line independently.
  MAX,    // Adds additional boxes to match the widest line in the paragraph.
};

enum class PlaceholderAlignment {
  BASELINE,        // Match the baseline of the placeholder with the baseline.
  ABOVE_BASELINE,  // Align the bottom edge of the placeholder with the
                   // baseline.
  BELOW_BASELINE,  // Align the top edge of the placeholder with the baseline.
  TOP,  // Align the top edge of the placeholder with the top edge of the text.
  BOTTOM,  // Align the bottom edge of the placeholder with the bottom edge of
           // the text.
  MIDDLE   // Align the middle of the placeholder with the middle of the text.
};

class LineMetrics {
 public:
  LineMetrics(bool hardBreak,
              double ascent,
              double descent,
              double unscaledAscent,
              double height,
              double width,
              double left,
              double baseline,
              int lineNumber);

  // Overloaded equality operator
  bool operator==(const LineMetrics& other) const ;
  size_t hashCode() ;
  std::string toString() const ;

  bool hardBreak;
  double ascent;
  double descent;
  double unscaledAscent;
  double height;
  double width;
  double left;
  double baseline;
  int lineNumber;
};

using Paragraph = ::flutter::Paragraph;
using ParagraphBuilder = ::flutter::ParagraphBuilder;

std::future<void> loadFontFromList(const std::vector<uint8_t>& list,
                                   const std::string& fontFamily = "") ;
void _sendFontChangeMessage() ;

}  // namespace keels

#endif