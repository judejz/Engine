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
#include <sstream>
#include <string>
#include <vector>
#include "../base/geometry.h"
#include "text/font_collection.h"

namespace keels {

static std::string _kFakeHostEndian = "LITTLE_ENDIAN";

enum class FontStyle : int32_t { normal, italic };

enum class TextDirection : int32_t { rtl, ltr };

enum class TextLeadingDistribution : int32_t { proportional, even };

enum class TextAlign { left, right, center, justify, start, end };
class FontWeight {
 public:
  FontWeight(int index, int value) : index(index), value(value) {}

  static const FontWeight w100;
  static const FontWeight w200;
  static const FontWeight w300;
  static const FontWeight w400;
  static const FontWeight w500;
  static const FontWeight w600;
  static const FontWeight w700;
  static const FontWeight w800;
  static const FontWeight w900;

  static const FontWeight normal;
  static const FontWeight bold;

  static const std::vector<FontWeight> values;

  int getIndex() const { return index; }
  int getValue() const { return value; }

  static FontWeight lerp(const FontWeight* a, const FontWeight* b, double t);

  std::string toString() const;

 private:
  int index;  // The encoded integer value of this font weight.
  int value;  // The thickness value of this font weight.
};

class ParagraphConstraints {
 public:
  ParagraphConstraints(double w) : width(w) {}
  double width;
};

class FontFeature {
 public:
  FontFeature(std::string feature, int value = 1)
      : feature(feature), value(value) {
    //   assert(feature.length == 4, 'Feature tag must be exactly four
    //   characters long.'),
    // assert(value >= 0, 'Feature value must be zero or a positive integer.');
  }

  static FontFeature enable(const std::string& feature) {
    return FontFeature(feature, 1);
  }

  static FontFeature disable(const std::string& feature) {
    return FontFeature(feature, 0);
  }

  static FontFeature characterVariant(int value) {
    assert(value >= 1);
    assert(value <= 99);
    std::ostringstream oss;
    oss << "cv" << std::setw(2) << std::setfill('0') << value;
    return FontFeature(oss.str());
  }

  static FontFeature localeAware(bool enable = true) {
    return FontFeature("locl", enable ? 1 : 0);
  }

  static FontFeature notationalForms(int value = 1) {
    assert(value >= 0);
    return FontFeature("nalt", value);
  }

  static FontFeature swash(int value = 1) {
    assert(value >= 0);
    return FontFeature("swsh", value);
  }

  static FontFeature stylisticSet(int value) {
    assert(value >= 1);
    assert(value <= 20);
    std::ostringstream oss;
    oss << "ss" << std::setw(2) << std::setfill('0') << value;
    return FontFeature(oss.str());
  }

  FontFeature alternative() { return FontFeature("aalt", value); }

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

  static const int _kEncodedSize = 0;

  std::string getFeature() { return feature; }
  int getValue() { return value; }

  void _encode(std::vector<uint8_t>& byteData) const {
    for (size_t i = 0; i < feature.size(); i++) {
      assert(feature[i] >= 0x20 && feature[i] <= 0x7F);
    }
    byteData.clear();
    byteData.resize(8);

    // Copy first 4 bytes from feature (assuming feature has at least 4
    // characters)
    for (size_t i = 0; i < 4 && i < feature.size(); i++) {
      byteData[i] = static_cast<uint8_t>(feature[i]);
    }

    if (keels::_kFakeHostEndian == "LITTLE_ENDIAN") {
      // Encoding the value (4 bytes, assuming little-endian format)
      byteData[4] = value & 0xFF;
      byteData[5] = (value >> 8) & 0xFF;
      byteData[6] = (value >> 16) & 0xFF;
      byteData[7] = (value >> 24) & 0xFF;  // Most significant byte
    } else {
      byteData[4] = (value >> 24) & 0xFF;  // Most significant byte
      byteData[5] = (value >> 16) & 0xFF;
      byteData[6] = (value >> 8) & 0xFF;
      byteData[7] = value & 0xFF;
    }
  }

  bool operator==(const FontFeature& other) const {
    return feature == other.feature && value == other.value;
  }

  int hashCode() const {
    return std::hash<std::string>()(feature) ^ std::hash<int>()(value);
  }

  std::string toString() const {
    return "FontFeature('" + feature + "', " + std::to_string(value) + ")";
  }

 private:
  std::string feature;
  int value;
};

class FontVariation {
  FontVariation(const std::string& axis, double value)
      : axis(axis), value(value) {
    assert(axis.length() ==
           4);  // Axis tag must be exactly four characters long
    assert(value >= -32768.0 &&
           value < 32768.0);  // Value must be within the valid range
  }

  // Constructor for FontVariation class with specific axis tags
  static FontVariation italic(double value) {
    assert(value >= 0.0 && value <= 1.0);
    return FontVariation("ital", value);
  }

  static FontVariation opticalSize(double value) {
    assert(value > 0.0);
    return FontVariation("opsz", value);
  }

  static FontVariation slant(double value) {
    assert(value > -90.0 && value < 90.0);
    return FontVariation("slnt", value);
  }

  static FontVariation width(double value) {
    assert(value >= 0.0);
    return FontVariation("wdth", value);
  }

  static FontVariation weight(double value) {
    assert(value >= 1 && value <= 1000);
    return FontVariation("wght", value);
  }

  static const int _kEncodedSize = 0;

  void _encode(std::vector<uint8_t>& byteData) const {
    assert(axis.length() == 4);

    // Clear and resize byte data to accommodate the encoded values (4 bytes for
    // axis + 4 bytes for value)
    byteData.clear();
    byteData.resize(8);

    // Encode the axis string (4 characters)
    for (int i = 0; i < 4; ++i) {
      byteData[i] = static_cast<uint8_t>(axis[i]);
    }

    float floatValue = static_cast<float>(value);
    uint32_t tempValue = *reinterpret_cast<uint32_t*>(&floatValue);

    if (keels::_kFakeHostEndian == "LITTLE_ENDIAN") {
      byteData[4] = tempValue & 0xFF;
      byteData[5] = (tempValue >> 8) & 0xFF;
      byteData[6] = (tempValue >> 16) & 0xFF;
      byteData[7] = (tempValue >> 24) & 0xFF;  // Most significant byte
    } else {
      byteData[4] = (tempValue >> 24) & 0xFF;  // Most significant byte
      byteData[5] = (tempValue >> 16) & 0xFF;
      byteData[6] = (tempValue >> 8) & 0xFF;
      byteData[7] = tempValue & 0xFF;
    }
  }

  bool operator==(const FontVariation& other) const {
    return axis == other.axis && value == other.value;
  }

  int hashCode() const {
    return std::hash<std::string>()(axis) ^ static_cast<int>(value);
  }

  std::string toString() const {
    return "FontVariation('" + axis + "', " + std::to_string(value) + ")";
  }

  static FontVariation lerp(const FontVariation* a,
                            const FontVariation* b,
                            double t) {
    if (a == nullptr || b == nullptr || a->axis != b->axis) {
      return t < 0.5 ? *a : *b;
    }
    double lerpedValue = lerpDouble(a->value, b->value, t);
    return FontVariation(a->axis,
                         clampValue(lerpedValue, -32768.0, 32767.999985));
  }

 private:
  std::string axis;
  double value;

  // future delete
  static double lerpDouble(double a, double b, double t) {
    return a + (b - a) * t;
  }

  // future delete
  static double clampValue(double value, double min, double max) {
    return std::max(min, std::min(value, max));
  }
};

// in sementics.h, future delete
struct TextRange {
 public:
  int start;
  int end;

  TextRange(int start = 0, int end = 0) : start(start), end(end) {}

  bool operator==(const TextRange& other) const {
    return start == other.start && end == other.end;
  }

  std::string toString();
};

class GlyphInfo {
 public:
  // Public members
  Rect graphemeClusterLayoutBounds;
  TextRange graphemeClusterCodeUnitRange;
  TextDirection writingDirection;

  // Constructor
  GlyphInfo(const Rect& bounds,
            const TextRange& codeUnitRange,
            TextDirection direction)
      : graphemeClusterLayoutBounds(bounds),
        graphemeClusterCodeUnitRange(codeUnitRange),
        writingDirection(direction) {}

  // Static constructor for creating GlyphInfo with specific arguments (similar
  // to Dart's private constructor)
  static GlyphInfo create(double left,
                          double top,
                          double right,
                          double bottom,
                          int graphemeStart,
                          int graphemeEnd,
                          bool isLTR) {
    Rect bounds(left, top, right, bottom);
    TextRange range(graphemeStart, graphemeEnd);
    TextDirection direction = isLTR ? TextDirection::ltr : TextDirection::rtl;
    return GlyphInfo(bounds, range, direction);
  }

  // Equality operator (==) for GlyphInfo
  bool operator==(const GlyphInfo& other) const {
    return graphemeClusterLayoutBounds == other.graphemeClusterLayoutBounds &&
           graphemeClusterCodeUnitRange == other.graphemeClusterCodeUnitRange &&
           writingDirection == other.writingDirection;
  }

  // TODO: hashCode()
  int hashCode() {
    size_t hash1 =
        std::hash<std::string>{}(graphemeClusterLayoutBounds.toString());
    size_t hash2 =
        std::hash<std::string>{}(graphemeClusterCodeUnitRange.toString());
    size_t hash3 = std::hash<int>{}(static_cast<int>(writingDirection));
    return hash1 ^ (hash2 << 1) ^ (hash3 << 2);
  }

  // TODO: toString()
  // std::string toString() const {
  //   return "Glyph(" + graphemeClusterLayoutBounds.toString() +
  //          ", textRange: " + graphemeClusterCodeUnitRange.toString() +
  //          ", direction: " +
  //          (writingDirection == TextDirection::ltr ? "ltr" : "rtl") + ")";
  // }
};

enum class TextAlign {
  left,     // Align the text on the left edge of the container.
  right,    // Align the text on the right edge of the container.
  center,   // Align the text in the center of the container.
  justify,  // Stretch lines of text to fill the width of the container.
  start,    // Align the text on the leading edge of the container.
  end       // Align the text on the trailing edge of the container.
};

enum class TextBaseline {
  alphabetic,  // The horizontal line used to align the bottom of glyphs for
               // alphabetic characters.
  ideographic  // The horizontal line used to align ideographic characters.
};

class TextDecoration {
 public:
  explicit TextDecoration(int mask) : _mask(mask) {}
  static TextDecoration combine(
      const std::vector<TextDecoration>& decorations) {
    int mask = 0;
    for (const auto& decoration : decorations) {
      mask |= decoration._mask;
    }
    return TextDecoration(mask);
  }

  bool contains(const TextDecoration& other) const {
    return (_mask | other._mask) == _mask;
  }

  static const TextDecoration none;
  static const TextDecoration underline;
  static const TextDecoration overline;
  static const TextDecoration lineThrough;

  bool operator==(const TextDecoration& other) const {
    return _mask == other._mask;
  }

  int hashCode() const { return _mask; }

  int getMask() const { return _mask; }

  std::string toString() const {
    if (_mask == 0) {
      return "TextDecoration.none";
    }

    std::vector<std::string> values;
    if (_mask & TextDecoration::underline.getMask()) {
      values.push_back("underline");
    }
    if (_mask & TextDecoration::overline.getMask()) {
      values.push_back("overline");
    }
    if (_mask & TextDecoration::lineThrough.getMask()) {
      values.push_back("lineThrough");
    }

    std::ostringstream oss;
    if (values.size() == 1) {
      oss << "TextDecoration." << values[0];
    } else {
      oss << "TextDecoration.combine([";
      for (size_t i = 0; i < values.size(); ++i) {
        oss << values[i];
        if (i < values.size() - 1) {
          oss << ", ";
        }
      }
      oss << "])";
    }

    return oss.str();
  }

 private:
  int _mask;
};

enum class TextDecorationStyle {
  solid,    // Draw a solid line
  double_,  // Draw two lines
  dotted,   // Draw a dotted line
  dashed,   // Draw a dashed line
  wavy      // Draw a sinusoidal line
};

enum class TextLeadingDistribution {
  proportional,  // Distributes leading proportionally above and below the text
  even           // Distributes leading evenly above and below the text
};

std::string textLeadingDistributionToString(
    TextLeadingDistribution distribution) {
  switch (distribution) {
    case TextLeadingDistribution::proportional:
      return "proportional";
    case TextLeadingDistribution::even:
      return "even";
    default:
      return "unknown";
  }
}

class TextHeightBehavior {
 public:
  TextHeightBehavior(bool applyHeightToFirstAscent = true,
                     bool applyHeightToLastDescent = true,
                     TextLeadingDistribution leadingDistribution =
                         TextLeadingDistribution::proportional)
      : applyHeightToFirstAscent(applyHeightToFirstAscent),
        applyHeightToLastDescent(applyHeightToLastDescent),
        leadingDistribution(leadingDistribution) {}

  TextHeightBehavior(int encoded, TextLeadingDistribution leadingDistribution)
      : applyHeightToFirstAscent((encoded & 0x1) == 0),
        applyHeightToLastDescent((encoded & 0x2) == 0),
        leadingDistribution(leadingDistribution) {}

  int _encode() const {
    return (applyHeightToFirstAscent ? 0 : (1 << 0)) |
           (applyHeightToLastDescent ? 0 : (1 << 1));
  }

  bool operator==(const TextHeightBehavior& other) const {
    return applyHeightToFirstAscent == other.applyHeightToFirstAscent &&
           applyHeightToLastDescent == other.applyHeightToLastDescent &&
           leadingDistribution == other.leadingDistribution;
  }

  size_t hashCode() const {
    return std::hash<bool>()(applyHeightToFirstAscent) ^
           std::hash<bool>()(applyHeightToLastDescent) ^
           std::hash<int>()(static_cast<int>(leadingDistribution));
  }

  std::string toString() const {
    std::ostringstream oss;
    oss << "TextHeightBehavior(applyHeightToFirstAscent: "
        << applyHeightToFirstAscent
        << ", applyHeightToLastDescent: " << applyHeightToLastDescent
        << ", leadingDistribution: "
        << textLeadingDistributionToString(leadingDistribution) << ")";
    return oss.str();
  }

 private:
  bool applyHeightToFirstAscent;  // Whether to apply the height modifier to the
                                  // ascent of the first line
  bool applyHeightToLastDescent;  // Whether to apply the height modifier to the
                                  // descent of the last line
  TextLeadingDistribution leadingDistribution;  // How leading is distributed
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
    const std::optional<std::string>& locale,
    const std::optional<Paint>& background,
    const std::optional<Paint>& foreground,
    const std::optional<std::vector<Shadow>>& shadows,
    const std::optional<std::vector<FontFeature>>& fontFeatures,
    const std::optional<std::vector<FontVariation>>& fontVariations) {
  std::vector<int32_t> result(9, 0);  // Equivalent to Int32List(9)

  if (color) {
    result[0] |= 1 << 1;
    result[1] = color->value;
  }
  if (decoration) {
    result[0] |= 1 << 2;
    // Assuming decoration value is an integer (e.g., a mask).
    result[2] = static_cast<int32_t>(decoration.value().getMask());
  }
  if (decorationColor) {
    result[0] |= 1 << 3;
    result[3] = decorationColor->value;
  }
  if (decorationStyle) {
    result[0] |= 1 << 4;
    result[4] = static_cast<int32_t>(decorationStyle.value());
  }
  if (fontWeight) {
    result[0] |= 1 << 5;
    result[5] = static_cast<int32_t>(fontWeight.value().getIndex());
  }
  if (fontStyle) {
    result[0] |= 1 << 6;
    result[6] = static_cast<int32_t>(fontStyle.value());
  }
  if (textBaseline) {
    result[0] |= 1 << 7;
    result[7] = static_cast<int32_t>(textBaseline.value());
  }
  if (decorationThickness) {
    result[0] |= 1 << 8;
    // Pass separately if needed
  }
  if (fontFamily || (fontFamilyFallback && !fontFamilyFallback->empty())) {
    result[0] |= 1 << 9;
    // Passed separately to native.
  }
  if (fontSize) {
    result[0] |= 1 << 10;
    // Passed separately to native.
  }
  if (letterSpacing) {
    result[0] |= 1 << 11;
    // Passed separately to native.
  }
  if (wordSpacing) {
    result[0] |= 1 << 12;
    // Passed separately to native.
  }
  if (height) {
    result[0] |= 1 << 13;
    // Passed separately to native.
  }
  if (locale) {
    result[0] |= 1 << 14;
    // Passed separately to native.
  }
  if (background) {
    result[0] |= 1 << 15;
    // Passed separately to native.
  }
  if (foreground) {
    result[0] |= 1 << 16;
    // Passed separately to native.
  }
  if (shadows) {
    result[0] |= 1 << 17;
    // Passed separately to native.
  }
  if (fontFeatures) {
    result[0] |= 1 << 18;
    // Passed separately to native.
  }
  if (fontVariations) {
    result[0] |= 1 << 19;
    // Passed separately to native.
  }

  return result;
}

class TextStyle {
 public:
  TextStyle(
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
      std::optional<std::locale> locale = std::nullopt,
      std::optional<Paint> background = std::nullopt,
      std::optional<Paint> foreground = std::nullopt,
      std::optional<std::vector<Shadow>> shadows = std::nullopt,
      std::optional<std::vector<FontFeature>> fontFeatures = std::nullopt,
      std::optional<std::vector<FontVariation>> fontVariations = std::nullopt)
      : _color(color),
        _decoration(decoration),
        _decorationColor(decorationColor),
        _decorationStyle(decorationStyle),
        _decorationThickness(decorationThickness),
        _fontWeight(fontWeight),
        _fontStyle(fontStyle),
        _textBaseline(textBaseline),
        _fontFamily(fontFamily.value_or("")),
        _fontFamilyFallback(fontFamilyFallback),
        _fontSize(fontSize),
        _letterSpacing(letterSpacing),
        _wordSpacing(wordSpacing),
        _height(height),
        _leadingDistribution(leadingDistribution),
        _locale(locale),
        _background(background),
        _foreground(foreground),
        _shadows(shadows),
        _fontFeatures(fontFeatures),
        _fontVariations(fontVariations),
        _encoded(_encodeTextStyle(color,
                                  decoration,
                                  decorationColor,
                                  decorationStyle,
                                  decorationThickness,
                                  fontWeight,
                                  fontStyle,
                                  textBaseline,
                                  fontFamily,
                                  fontFamilyFallback,
                                  fontSize,
                                  letterSpacing,
                                  wordSpacing,
                                  height,
                                  locale,
                                  background,
                                  foreground,
                                  shadows,
                                  fontFeatures,
                                  fontVariations)) {
    // assert(color == null || foreground == null,
    //        "Cannot provide both a color and a foreground\n The color argument
    //        " "is just a shorthand for 'foreground: Paint()..color = color'.")
  }

  bool operator==(const TextStyle& other) const {
    return _leadingDistribution == other._leadingDistribution &&
           _fontFamily == other._fontFamily && _fontSize == other._fontSize &&
           _letterSpacing == other._letterSpacing &&
           _wordSpacing == other._wordSpacing && _height == other._height &&
           _decorationThickness == other._decorationThickness &&
           _locale == other._locale && _background == other._background &&
           _foreground == other._foreground && _encoded == other._encoded &&
           _shadows == other._shadows &&
           _fontFamilyFallback == other._fontFamilyFallback &&
           _fontFeatures == other._fontFeatures &&
           _fontVariations == other._fontVariations;
  }

  int hashCode() {
    size_t hashValue = 0;
    if (!_encoded.empty()) {
      for (int e : _encoded) {
        hashValue ^= std::hash<int>{}(e);
      }
    }
    if (_leadingDistribution) {
      hashValue ^=
          std::hash<int>{}(static_cast<int>(_leadingDistribution.value()));
    }
    if (!_fontFamily.empty()) {
      hashValue ^= std::hash<std::string>{}(_fontFamily);
    }
    if (_fontFamilyFallback) {
      for (const std::string& family : _fontFamilyFallback.value()) {
        hashValue ^= std::hash<std::string>{}(family);
      }
    }
    if (_fontSize) {
      hashValue ^= std::hash<double>{}(_fontSize.value());
    }
    if (_letterSpacing) {
      hashValue ^= std::hash<double>{}(_letterSpacing.value());
    }
    if (_wordSpacing) {
      hashValue ^= std::hash<double>{}(_wordSpacing.value());
    }
    if (_height) {
      hashValue ^= std::hash<double>{}(_height.value());
    }
    if (_locale) {
      hashValue ^= std::hash<std::string>{}(_locale->name());
    }
    if (_background) {
      // We can hash pointers for now (assuming background is a pointer to
      // Paint)
      hashValue ^= std::hash<void*>{}(_background.value().get());
    }
    if (_foreground) {
      // We can hash pointers for now (assuming foreground is a pointer to
      // Paint)
      hashValue ^= std::hash<void*>{}(_foreground.value().get());
    }
    if (_shadows) {
      for (const Shadow& shadow : _shadows.value()) {
        // Hashing Shadow objects
        hashValue ^= std::hash<Shadow*>{}(const_cast<Shadow*>(&shadow));
      }
    }
    if (_decorationThickness) {
      hashValue ^= std::hash<double>{}(_decorationThickness.value());
    }
    if (_fontFeatures) {
      for (const FontFeature& feature : _fontFeatures.value()) {
        // Hashing FontFeature objects
        hashValue ^=
            std::hash<FontFeature*>{}(const_cast<FontFeature*>(&feature));
      }
    }
    if (_fontVariations) {
      for (const FontVariation& variation : _fontVariations.value()) {
        // Hashing FontVariation objects
        hashValue ^=
            std::hash<FontVariation*>{}(const_cast<FontVariation*>(&variation));
      }
    }
    return hashValue;
  }

  std::string toString() const {
    std::ostringstream oss;
    oss << "TextStyle("
        << "color: "
        << (_encoded[0] & 0x00002 ? Color(_encoded[1]).toString()
                                  : "unspecified")
        << ", "
        << "decoration: "
        << (_encoded[0] & 0x00004 ? TextDecoration::_(_encoded[2]).toString()
                                  : "unspecified")
        << ", "
        << "decorationColor: "
        << (_encoded[0] & 0x00008 ? Color(_encoded[3]).toString()
                                  : "unspecified")
        << ", "
        << "decorationStyle: "
        << (_encoded[0] & 0x00010
                ? "TextDecorationStyle(" + std::to_string(_encoded[4]) + ")"
                : "unspecified")
        << ", "
        << "decorationThickness: "
        << (_encoded[0] & 0x00100 ? std::to_string(*_decorationThickness)
                                  : "unspecified")
        << ", "
        << "fontWeight: "
        << (_encoded[0] & 0x00020
                ? "FontWeight(" + std::to_string(_encoded[5]) + ")"
                : "unspecified")
        << ", "
        << "fontStyle: "
        << (_encoded[0] & 0x00040
                ? "FontStyle(" + std::to_string(_encoded[6]) + ")"
                : "unspecified")
        << ", "
        << "textBaseline: "
        << (_encoded[0] & 0x00080
                ? "TextBaseline(" + std::to_string(_encoded[7]) + ")"
                : "unspecified")
        << ", "
        << "fontFamily: "
        << (_encoded[0] & 0x00200 && _fontFamily != "" ? _fontFamily
                                                       : "unspecified")
        << ", "
        << "fontFamilyFallback: "
        << (_encoded[0] & 0x00200 && _fontFamilyFallback &&
                    !_fontFamilyFallback->empty()
                ? toString<std::vector<std::string>>(
                      _fontFamilyFallback.value())
                : "unspecified")
        << ", "
        << "fontSize: "
        << (_encoded[0] & 0x00400 ? std::to_string(*_fontSize) : "unspecified")
        << ", "
        << "letterSpacing: "
        << (_encoded[0] & 0x00800 ? std::to_string(*_letterSpacing) + "x"
                                  : "unspecified")
        << ", "
        << "wordSpacing: "
        << (_encoded[0] & 0x01000 ? std::to_string(*_wordSpacing) + "x"
                                  : "unspecified")
        << ", "
        << "height: "
        << (_encoded[0] & 0x02000 ? std::to_string(*_height) + "x"
                                  : "unspecified")
        << ", "
        << "leadingDistribution: "
        << (_encoded[0] & 0x04000 ? "unspecified" : "unspecified")
        << ", "  // You can customize this part
        << "locale: "
        << (_encoded[0] & 0x04000 ? _locale ? _locale->name() : "unspecified"
                                  : "unspecified")
        << ", "
        << "background: "
        << (_encoded[0] & 0x08000
                ? _background ? _background->toString() : "unspecified"
                : "unspecified")
        << ", "
        << "foreground: "
        << (_encoded[0] & 0x10000
                ? _foreground ? _foreground->toString() : "unspecified"
                : "unspecified")
        << ", "
        << "shadows: "
        << (_encoded[0] & 0x20000
                ? toString<std::vector<Shadow>>(_shadows.value())
                : "unspecified")
        << ", "
        << "fontFeatures: "
        << (_encoded[0] & 0x40000
                ? toString<std::vector<FontFeature>>(_fontFeatures.value())
                : "unspecified")
        << ", "
        << "fontVariations: "
        << (_encoded[0] & 0x80000
                ? toString<std::vector<FontVariation>>(_fontVariations.value())
                : "unspecified")
        << ")";
    return oss.str();
  }

 private:
  std::optional<Color> _color;
  std::optional<TextDecoration> _decoration;
  std::optional<Color> _decorationColor;
  std::optional<TextDecorationStyle> _decorationStyle;

  std::optional<FontWeight> _fontWeight;
  std::optional<FontStyle> _fontStyle;
  std::optional<TextBaseline> _textBaseline;

  std::vector<int32_t> _encoded;
  std::string _fontFamily;
  std::optional<std::vector<std::string>> _fontFamilyFallback;
  std::optional<double> _fontSize;
  std::optional<double> _letterSpacing;
  std::optional<double> _wordSpacing;
  std::optional<double> _height;
  std::optional<double> _decorationThickness;
  std::optional<std::locale> _locale;
  std::optional<Paint> _background;
  std::optional<Paint> _foreground;
  std::optional<std::vector<Shadow>> _shadows;
  std::optional<std::vector<FontFeature>> _fontFeatures;
  std::optional<std::vector<FontVariation>> _fontVariations;
  std::optional<TextLeadingDistribution> _leadingDistribution;

  template <typename T>
  std::string toString(const std::optional<T>& opt) const {
    if (opt) {
      std::ostringstream oss;
      oss << "{ ";
      for (const auto& item : *opt) {
        oss << item << " ";
      }
      oss << "}";
      return oss.str();
    }
    return "unspecified";
  }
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
    std::optional<StrutStyle> strutStyle,
    std::optional<std::string> ellipsis,
    std::optional<Locale> locale) {
  std::vector<int32_t> result(
      7, 0);  // Create a vector of size 7, initialized to 0

  if (textAlign) {
    result[0] |= 1 << 1;  // Set the flag
    result[1] = static_cast<int>(textAlign.value());
  }
  if (textDirection) {
    result[0] |= 1 << 2;  // Set the flag
    result[2] = static_cast<int>(textDirection.value());
  }
  if (fontWeight) {
    result[0] |= 1 << 3;  // Set the flag
    result[3] = static_cast<int>(fontWeight.value().getValue());
  }
  if (fontStyle) {
    result[0] |= 1 << 4;  // Set the flag
    result[4] = static_cast<int>(fontStyle.value());
  }
  if (maxLines) {
    result[0] |= 1 << 5;  // Set the flag
    result[5] = maxLines.value();
  }
  if (textHeightBehavior) {
    result[0] |= 1 << 6;  // Set the flag
    result[6] = static_cast<int>(textHeightBehavior.value()._encode());
  }
  if (fontFamily) {
    result[0] |= 1 << 7;
    // Passed separately to native.
  }
  if (fontSize) {
    result[0] |= 1 << 8;
    // Passed separately to native.
  }
  if (height) {
    result[0] |= 1 << 9;
    // Passed separately to native.
  }
  if (strutStyle) {
    result[0] |= 1 << 10;
    // Passed separately to native.
  }
  if (ellipsis) {
    result[0] |= 1 << 11;
    // Passed separately to native.
  }
  if (locale) {
    result[0] |= 1 << 12;
    // Passed separately to native.
  }
  return result;
}

class ParagraphStyle {
 public:
  ParagraphStyle(
      std::optional<TextAlign> textAlign = std::nullopt,
      std::optional<TextDirection> textDirection = std::nullopt,
      std::optional<int> maxLines = std::nullopt,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<double> fontSize = std::nullopt,
      std::optional<double> height = std::nullopt,
      std::optional<TextHeightBehavior> textHeightBehavior = std::nullopt,
      std::optional<FontWeight> fontWeight = std::nullopt,
      std::optional<FontStyle> fontStyle = std::nullopt,
      std::optional<StrutStyle> strutStyle = std::nullopt,
      std::optional<std::string> ellipsis = std::nullopt,
      std::optional<Locale> locale = std::nullopt)
      : _encoded(encodeParagraphStyle(textAlign,
                                      textDirection,
                                      maxLines,
                                      fontFamily,
                                      fontSize,
                                      height,
                                      textHeightBehavior,
                                      fontWeight,
                                      fontStyle,
                                      strutStyle,
                                      ellipsis,
                                      locale)),
        _fontFamily(fontFamily),
        _fontSize(fontSize),
        _height(height),
        _strutStyle(strutStyle),
        _ellipsis(ellipsis),
        _locale(locale),
        _leadingDistribution(textHeightBehavior.has_value()
                                 ? TextLeadingDistribution::proportional
                                 : TextLeadingDistribution::proportional) {}

  bool operator==(const ParagraphStyle& other) const {
    return _fontFamily == other._fontFamily && _fontSize == other._fontSize &&
           _height == other._height && _strutStyle == other._strutStyle &&
           _ellipsis == other._ellipsis && _locale == other._locale &&
           _leadingDistribution == other._leadingDistribution &&
           _encoded == other._encoded;
  }

  size_t hashCode() const {
    size_t result = 17;
    result = result * 31 + std::hash<std::string>{}(_fontFamily.value_or(""));
    result = result * 31 + std::hash<double>{}(_fontSize.value_or(0.0));
    result = result * 31 + std::hash<double>{}(_height.value_or(0.0));
    result = result * 31 + std::hash<std::string>{}(_ellipsis.value_or(""));
    result = result * 31 + std::hash<std::string>{}(_locale.value_or(""));
    result = result * 31 + static_cast<int>(_leadingDistribution);
    return result;
  }

  std::string toString() const {
    std::string result = "ParagraphStyle(";

    // Append the details in the same pattern as Dart
    result += "textAlign: ";
    result += (_encoded[0] & 0x002 == 0x002) ? std::to_string(_encoded[1])
                                             : "unspecified";
    result += ", textDirection: ";
    result += (_encoded[0] & 0x004 == 0x004) ? std::to_string(_encoded[2])
                                             : "unspecified";
    result += ", fontWeight: ";
    result += (_encoded[0] & 0x008 == 0x008) ? std::to_string(_encoded[3])
                                             : "unspecified";
    result += ", fontStyle: ";
    result += (_encoded[0] & 0x010 == 0x010) ? std::to_string(_encoded[4])
                                             : "unspecified";
    result += ", maxLines: ";
    result += (_encoded[0] & 0x020 == 0x020) ? std::to_string(_encoded[5])
                                             : "unspecified";
    result += ", textHeightBehavior: ";
    result += (_encoded[0] & 0x040 == 0x040) ? std::to_string(_encoded[6])
                                             : "unspecified";
    result += ", fontFamily: ";
    result += (_encoded[0] & 0x080 == 0x080)
                  ? _fontFamily.value_or("unspecified")
                  : "unspecified";
    result += ", fontSize: ";
    result += (_encoded[0] & 0x100 == 0x100)
                  ? std::to_string(_fontSize.value_or(0.0))
                  : "unspecified";
    result += ", height: ";
    result += (_encoded[0] & 0x200 == 0x200)
                  ? std::to_string(_height.value_or(0.0))
                  : "unspecified";
    result += ", strutStyle: ";
    result += (_encoded[0] & 0x400 == 0x400) ? "strutStyle" : "unspecified";
    result += ", ellipsis: ";
    result += (_encoded[0] & 0x800 == 0x800) ? _ellipsis.value_or("unspecified")
                                             : "unspecified";
    result += ", locale: ";
    result += (_encoded[0] & 0x1000 == 0x1000) ? _locale.value_or("unspecified")
                                               : "unspecified";
    result += ")";

    return result;
  }

  const std::vector<int32_t>& encoded() const { return _encoded; }
  TextLeadingDistribution leadingDistribution() const {
    return _leadingDistribution;
  }

 private:
  std::vector<int32_t> encodeParagraphStyle(
      const std::optional<TextAlign>& textAlign,
      const std::optional<TextDirection>& textDirection,
      const std::optional<double>& fontSize);

 private:
  std::vector<int32_t> _encoded;
  std::optional<std::string> _fontFamily;
  std::optional<double> _fontSize;
  std::optional<double> _height;
  std::optional<StrutStyle> _strutStyle;
  std::optional<std::string> _ellipsis;
  std::optional<Locale> _locale;
  TextLeadingDistribution _leadingDistribution;
};

template <typename T>
bool listEquals(const std::vector<T>* a, const std::vector<T>* b) {
  if (a == nullptr) {
    return b == nullptr;
  }
  if (b == nullptr || a->size() != b->size()) {
    return false;
  }
  for (size_t index = 0; index < a->size(); ++index) {
    if ((*a)[index] != (*b)[index]) {
      return false;
    }
  }
  return true;
}

class ByteData {
 public:
  ByteData(size_t size) : buffer(size, 0) {}

  void setInt8(size_t index, int value) {
    if (index < buffer.size()) {
      buffer[index] = static_cast<uint8_t>(value);
    }
  }

  void setFloat32(size_t index, float value) {
    if (index + 3 < buffer.size()) {
      std::memcpy(&buffer[index], &value, sizeof(float));
    }
  }

  const std::vector<uint8_t>& getBuffer() const { return buffer; }

  int lengthInBytes() const { return buffer.size(); }

 private:
  std::vector<uint8_t> buffer;
};

ByteData _encodeStrut(
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize,
    std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<double> leading,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<bool> forceStrutHeight) {
  if (!fontFamily && !fontSize && !height && !leadingDistribution && !leading &&
      !fontWeight && !fontStyle && !forceStrutHeight) {
    return ByteData(0);
  }
  ByteData data(16);     // Max size is 16 bytes
  int bitmask = 0;       // 8-bit mask
  size_t byteCount = 1;  // To track how many bytes are used

  // Encode FontWeight if provided
  if (fontWeight) {
    bitmask |= 1 << 0;  // Set bit 0 for FontWeight
    data.setInt8(
        byteCount,
        static_cast<int>(
            fontWeight.value().getValue()));  // Store the index of FontWeight
    byteCount += 1;
  }

  // Encode FontStyle if provided
  if (fontStyle) {
    bitmask |= 1 << 1;  // Set bit 1 for FontStyle
    data.setInt8(
        byteCount,
        static_cast<int>(fontStyle.value()));  // Store the index of FontStyle
    byteCount += 1;
  }

  // If fontFamily or fontFamilyFallback is not null or empty, set the
  // corresponding bit
  if (fontFamily || (fontFamilyFallback && !fontFamilyFallback->empty())) {
    bitmask |= 1 << 2;  // Set bit 2
    // This would be passed separately to native code, so we don’t store the
    // value here.
  }

  // Encode TextLeadingDistribution (reserved for future usage, currently no
  // encoding) Assuming TextLeadingDistribution bitmask is set elsewhere in the
  // system

  // Encode fontSize if provided
  if (fontSize) {
    bitmask |= 1 << 4;  // Set bit 4 for fontSize
    data.setFloat32(
        byteCount, static_cast<float>(fontSize.value()));  // Store the fontSize
    byteCount += 4;
  }

  // Encode height if provided
  if (height) {
    bitmask |= 1 << 5;  // Set bit 5 for height
    data.setFloat32(byteCount,
                    static_cast<float>(height.value()));  // Store the height
    byteCount += 4;
  }

  // Encode leading if provided
  if (leading) {
    bitmask |= 1 << 6;  // Set bit 6 for leading
    data.setFloat32(
        byteCount,
        static_cast<float>(leading.value()));  // Store the leading value
    byteCount += 4;
  }

  // If forceStrutHeight is true, set the corresponding bit
  if (forceStrutHeight && forceStrutHeight.value()) {
    bitmask |= 1 << 7;  // Set bit 7 for forceStrutHeight
  }

  // Set the bitmask at the beginning of the ByteData
  data.setInt8(0, bitmask);

  // assert(byteCount <= 16);
  // assert(bitmask >> 8 == 0, 'strut bitmask overflow: $bitmask');
  return data;
}

class StrutStyle {
 public:
  StrutStyle(const std::string& fontFamily = "",
             const std::vector<std::string>& fontFamilyFallback = {},
             double fontSize = 0.0,
             double height = 0.0,
             TextLeadingDistribution leadingDistribution =
                 TextLeadingDistribution::proportional,
             double leading = 0.0,
             FontWeight fontWeight = FontWeight::normal,
             FontStyle fontStyle = FontStyle::normal,
             bool forceStrutHeight = false)
      : _fontFamily(fontFamily),
        _fontFamilyFallback(fontFamilyFallback),
        _fontSize(fontSize),
        _height(height),
        _leadingDistribution(leadingDistribution),
        _leading(leading),
        _fontWeight(fontWeight),
        _fontStyle(fontStyle),
        _forceStrutHeight(forceStrutHeight),
        _encoded(_encodeStrut(fontFamily,
                              fontFamilyFallback,
                              fontSize,
                              height,
                              leadingDistribution,
                              leading,
                              fontWeight,
                              fontStyle,
                              forceStrutHeight)) {}

  bool enabled() const { return _encoded.lengthInBytes() > 0; }

  bool operator==(const StrutStyle& other) const {
    return _fontFamily == other._fontFamily &&
           _leadingDistribution == other._leadingDistribution &&
           _fontFamilyFallback == other._fontFamilyFallback &&
           _encoded.getBuffer() == other._encoded.getBuffer();
  }

  size_t hashCode() const {
    size_t hash = 0;
    for (size_t i = 0; i < _encoded.lengthInBytes(); ++i) {
      hash ^= std::hash<uint8_t>{}(_encoded.getBuffer()[i]);
    }
    if (!_fontFamily.empty()) {
      hash ^= std::hash<std::string>{}(_fontFamily);
    }
    hash ^= std::hash<int>{}(static_cast<int>(_leadingDistribution));
    return hash;
  }

 private:
  ByteData _encoded;  // Encoded strut data
  std::string _fontFamily;
  std::vector<std::string> _fontFamilyFallback;
  TextLeadingDistribution _leadingDistribution;
  double _fontSize;
  double _height;
  double _leading;
  FontWeight _fontWeight;
  FontStyle _fontStyle;
  bool _forceStrutHeight;
};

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
  // Constructor
  TextBox(double left,
          double top,
          double right,
          double bottom,
          TextDirection direction)
      : left(left),
        top(top),
        right(right),
        bottom(bottom),
        direction(direction) {}

  double getStart() const {
    return (direction == TextDirection::ltr) ? left : right;
  }
  double getEnd() const {
    return (direction == TextDirection::ltr) ? right : left;
  }

  Rect toRect() const { return Rect::fromLTRB(left, top, right, bottom); }

  // Equality operator
  bool operator==(const TextBox& other) const {
    return left == other.left && top == other.top && right == other.right &&
           bottom == other.bottom && direction == other.direction;
  }

  size_t hashCode() const {
    size_t hash = 0;
    // Combine hash of each member variable
    hash ^= std::hash<double>{}(left) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    hash ^= std::hash<double>{}(top) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    hash ^= std::hash<double>{}(right) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    hash ^=
        std::hash<double>{}(bottom) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    hash ^= std::hash<int>{}(static_cast<int>(direction)) + 0x9e3779b9 +
            (hash << 6) + (hash >> 2);
    return hash;
  }

  // To string function (similar to Dart's toString)
  std::string toString() const {
    return "TextBox.fromLTRBD(" + std::to_string(left) + ", " +
           std::to_string(top) + ", " + std::to_string(right) + ", " +
           std::to_string(bottom) + ", " +
           (direction == TextDirection::ltr ? "ltr" : "rtl") + ")";
  }

 private:
  double left;
  double top;
  double right;
  double bottom;
  TextDirection direction;
};

enum class TextAffinity { upstream, downstream };

class TextPosition {
 public:
  // Constructor
  TextPosition(int offset, TextAffinity affinity = TextAffinity::downstream)
      : offset(offset), affinity(affinity) {}

  // Equality operator
  bool operator==(const TextPosition& other) const {
    return offset == other.offset && affinity == other.affinity;
  }

  // Hash code function (mimicking Dart's hashCode)
  size_t hashCode() const {
    size_t hash = 0;
    // Combine hash of each member variable
    hash ^= std::hash<int>{}(offset);
    hash ^= std::hash<int>{}(static_cast<int>(affinity));
    return hash;
  }

  // To string function (similar to Dart's toString)
  std::string toString() const {
    std::string affinityStr =
        (affinity == TextAffinity::downstream) ? "downstream" : "upstream";
    return "TextPosition(offset: " + std::to_string(offset) +
           ", affinity: " + affinityStr + ")";
  }

  // Getter methods for offset and affinity
  int getOffset() const { return offset; }
  TextAffinity getAffinity() const { return affinity; }

 private:
  int offset;             // The offset in the string
  TextAffinity affinity;  // The affinity (upstream or downstream)
};

class TextRange {
 public:
  // Constructor that takes a start and end index for the range
  TextRange(int start, int end) : start(start), end(end) {
    assert(start >= -1);
    assert(end >= -1);
  }

  // Constructor that creates a collapsed range (start == end)
  static TextRange collapsed(int offset) {
    assert(offset >= -1);
    return TextRange(offset, offset);
  }

  // Static constant for an empty range
  static const TextRange empty;

  // Getter for start index
  int getStart() const { return start; }

  // Getter for end index
  int getEnd() const { return end; }

  // Whether this range is valid (both start and end must be >= 0)
  bool isValid() const { return start >= 0 && end >= 0; }

  // Whether the range is collapsed (start == end)
  bool isCollapsed() const { return start == end; }

  // Whether the range is normalized (end >= start)
  bool isNormalized() const { return end >= start; }

  // Get the text before the range (requires the range to be normalized)
  std::string textBefore(const std::string& text) const {
    assert(isNormalized());
    return text.substr(0, start);
  }

  // Get the text after the range (requires the range to be normalized)
  std::string textAfter(const std::string& text) const {
    assert(isNormalized());
    return text.substr(end);
  }

  // Get the text inside the range (requires the range to be normalized)
  std::string textInside(const std::string& text) const {
    assert(isNormalized());
    return text.substr(start, end - start);
  }

  // Equality operator
  bool operator==(const TextRange& other) const {
    return start == other.start && end == other.end;
  }

  // Hash function
  size_t hashCode() const {
    size_t hash = 0;
    hash ^= std::hash<int>{}(start);
    hash ^= std::hash<int>{}(end);
    return hash;
  }

  // To string function for easy printing
  std::string toString() const {
    return "TextRange(start: " + std::to_string(start) +
           ", end: " + std::to_string(end) + ")";
  }

 private:
  int start;  // The index of the first character in the range
  int end;    // The next index after the characters in this range
};

const TextRange TextRange::empty = TextRange(-1, -1);

class ParagraphConstraints {
 public:
  explicit ParagraphConstraints(double width) : width(width) {
    // assert(width >= 0);
  }

  double getWidth() const { return width; }

  bool operator==(const ParagraphConstraints& other) const {
    return width == other.width;
  }

  size_t hashCode() const { return std::hash<double>{}(width); }

  std::string toString() const {
    return "ParagraphConstraints(width: " + std::to_string(width) + ")";
  }

 private:
  double width;  // The width constraint for the paragraph
};

enum class BoxHeightStyle {
  tight,  // Provide tight bounding boxes that fit heights per run.
  max,    // Height of boxes will be the maximum height of all runs in the line.
  includeLineSpacingMiddle,  // Extends the top and bottom edge of the bounds to
                             // cover line spacing.
  includeLineSpacingTop,     // Extends the top edge of the bounds to cover line
                             // spacing.
  includeLineSpacingBottom,  // Extends the bottom edge of the bounds to cover
                             // line spacing.
  strut,  // Boxes based on the strut with consistent heights throughout the
          // entire paragraph.
};

enum class BoxWidthStyle {
  tight,  // Provide tight bounding boxes that fit widths to the runs of each
          // line independently.
  max,    // Adds additional boxes to match the widest line in the paragraph.
};

enum class PlaceholderAlignment {
  baseline,       // Match the baseline of the placeholder with the baseline.
  aboveBaseline,  // Align the bottom edge of the placeholder with the baseline.
  belowBaseline,  // Align the top edge of the placeholder with the baseline.
  top,  // Align the top edge of the placeholder with the top edge of the text.
  bottom,  // Align the bottom edge of the placeholder with the bottom edge of
           // the text.
  middle   // Align the middle of the placeholder with the middle of the text.
};

class LineMetrics {
 public:
  // Constructor
  LineMetrics(bool hardBreak,
              double ascent,
              double descent,
              double unscaledAscent,
              double height,
              double width,
              double left,
              double baseline,
              int lineNumber)
      : hardBreak(hardBreak),
        ascent(ascent),
        descent(descent),
        unscaledAscent(unscaledAscent),
        height(height),
        width(width),
        left(left),
        baseline(baseline),
        lineNumber(lineNumber) {}

  // Overloaded equality operator
  bool operator==(const LineMetrics& other) const {
    return hardBreak == other.hardBreak && ascent == other.ascent &&
           descent == other.descent && unscaledAscent == other.unscaledAscent &&
           height == other.height && width == other.width &&
           left == other.left && baseline == other.baseline &&
           lineNumber == other.lineNumber;
  }

  // Hash function for LineMetrics
  size_t hashCode() {
    return std::hash<bool>()(hardBreak) ^ std::hash<double>()(ascent) ^
           std::hash<double>()(descent) ^ std::hash<double>()(unscaledAscent) ^
           std::hash<double>()(height) ^ std::hash<double>()(width) ^
           std::hash<double>()(left) ^ std::hash<double>()(baseline) ^
           std::hash<int>()(lineNumber);
  }

  // To string method to print out the LineMetrics data
  std::string toString() const {
    return "LineMetrics(hardBreak: " + std::to_string(hardBreak) + ", " +
           "ascent: " + std::to_string(ascent) + ", " +
           "descent: " + std::to_string(descent) + ", " +
           "unscaledAscent: " + std::to_string(unscaledAscent) + ", " +
           "height: " + std::to_string(height) + ", " +
           "width: " + std::to_string(width) + ", " +
           "left: " + std::to_string(left) + ", " +
           "baseline: " + std::to_string(baseline) + ", " +
           "lineNumber: " + std::to_string(lineNumber) + ")";
  }

  // Member variables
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

void loadFontFromList(const std::vector<uint8_t>& list,
                      const std::string& fontFamily = "") {
  futurize([this, &list, fontFamily](std::function<void()> callback) {
    flutter::FontCollection::LoadFontFromList(list, callback, fontFamily);
  }).then([this]() { _sendFontChangeMessage(); });
}

}  // namespace keels

#endif

// #endif