// #ifdef ENABLE_RUN_CAPSULE

#include "flutter/lib/ui/text.h"
#include "flutter/lib/ui/channel_buffers.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/text/font_collection.h"
#include <sstream>
#include "math.h"

namespace keels {
const FontWeight FontWeight::w100(0, 100);
const FontWeight FontWeight::w200(1, 200);
const FontWeight FontWeight::w300(2, 300);
const FontWeight FontWeight::w400(3, 400);
const FontWeight FontWeight::w500(4, 500);
const FontWeight FontWeight::w600(5, 600);
const FontWeight FontWeight::w700(6, 700);
const FontWeight FontWeight::w800(7, 800);
const FontWeight FontWeight::w900(8, 900);

const FontWeight FontWeight::normal = FontWeight::w400;
const FontWeight FontWeight::bold = FontWeight::w700;

const std::vector<FontWeight> FontWeight::values = {
    FontWeight::w100, FontWeight::w200, FontWeight::w300,
    FontWeight::w400, FontWeight::w500, FontWeight::w600,
    FontWeight::w700, FontWeight::w800, FontWeight::w900};

bool FontWeight::operator==(const FontWeight& other) const{
  return index == other.index && value == other.value;
}

bool FontWeight::operator!=(const FontWeight& other) const {
  return !(this->operator==(other));
}

FontWeight FontWeight::lerp(const FontWeight* a,
                            const FontWeight* b,
                            double t) {
  if (a == nullptr && b == nullptr) {
    return FontWeight(0, 0);
  }
  int indexA = a ? a->getIndex() : normal.getIndex();
  int indexB = b ? b->getIndex() : normal.getIndex();
  int lerpIndex = static_cast<int>(indexA + t * (indexB - indexA));
  lerpIndex = std::clamp(lerpIndex, 0, 8);
  return values[lerpIndex];
}

std::string FontWeight::toString() const {
  switch (index) {
    case 0:
      return "FontWeight.w100";
    case 1:
      return "FontWeight.w200";
    case 2:
      return "FontWeight.w300";
    case 3:
      return "FontWeight.w400";
    case 4:
      return "FontWeight.w500";
    case 5:
      return "FontWeight.w600";
    case 6:
      return "FontWeight.w700";
    case 7:
      return "FontWeight.w800";
    case 8:
      return "FontWeight.w900";
    default:
      return "Unknown FontWeight";
  }
}

FontFeature FontFeature::enable(const std::string& feature) {
  return FontFeature(feature, 1);
}

FontFeature FontFeature::disable(const std::string& feature) {
  return FontFeature(feature, 0);
}

FontFeature FontFeature::characterVariant(int value) {
  assert(value >= 1);
  assert(value <= 99);
  std::ostringstream oss;
  oss << "cv" << std::setw(2) << std::setfill('0') << value;
  return FontFeature(oss.str());
}

FontFeature FontFeature::localeAware(bool enable) {
  return FontFeature("locl", enable ? 1 : 0);
}

FontFeature FontFeature::notationalForms(int value ) {
  assert(value >= 0);
  return FontFeature("nalt", value);
}

FontFeature FontFeature::swash(int value ) {
  assert(value >= 0);
  return FontFeature("swsh", value);
}

FontFeature FontFeature::stylisticSet(int value) {
  assert(value >= 1);
  assert(value <= 20);
  std::ostringstream oss;
  oss << "ss" << std::setw(2) << std::setfill('0') << value;
  return FontFeature(oss.str());
}

FontFeature FontFeature::alternative() {
  return FontFeature("aalt", value);
}

void FontFeature::_encode(std::vector<uint8_t>& byteData) const {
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

  if (keels::_kFakeHostEndian == Endianness::LITTLE) {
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

bool FontFeature::operator==(const FontFeature& other) const {
  return feature == other.feature && value == other.value;
}

int FontFeature::hashCode() const {
  return std::hash<std::string>()(feature) ^ std::hash<int>()(value);
}

std::string FontFeature::toString() const {
  return "FontFeature('" + feature + "', " + std::to_string(value) + ")";
}

FontVariation FontVariation::italic(double value) {
  assert(value >= 0.0 && value <= 1.0);
  return FontVariation("ital", value);
}

FontVariation FontVariation::opticalSize(double value) {
  assert(value > 0.0);
  return FontVariation("opsz", value);
}

FontVariation FontVariation::slant(double value) {
  assert(value > -90.0 && value < 90.0);
  return FontVariation("slnt", value);
}

FontVariation FontVariation::width(double value) {
  assert(value >= 0.0);
  return FontVariation("wdth", value);
}

FontVariation FontVariation::weight(double value) {
  assert(value >= 1 && value <= 1000);
  return FontVariation("wght", value);
}

void FontVariation::_encode(std::vector<uint8_t>& byteData) const {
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

  if (keels::_kFakeHostEndian == Endianness::LITTLE) {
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

bool FontVariation::operator==(const FontVariation& other) const {
  return axis == other.axis && value == other.value;
}

int FontVariation::hashCode() const {
  return std::hash<std::string>()(axis) ^ static_cast<int>(value);
}

std::string FontVariation::toString() const {
  return "FontVariation('" + axis + "', " + std::to_string(value) + ")";
}

FontVariation FontVariation::lerp(const FontVariation* a,
                                         const FontVariation* b,
                                         double t) {
  if (a == nullptr || b == nullptr || a->axis != b->axis) {
    return t < 0.5 ? *a : *b;
  }
  double lerpedValue = lerpDouble(a->value, b->value, t);
  return FontVariation(a->axis,
                       clampDouble(lerpedValue, -32768.0, 32767.999985));
}

TextRange::TextRange(int start, int end) : start(start), end(end) {
  assert(start >= -1);
  assert(end >= -1);
}

 TextRange TextRange::collapsed(int offset) {
  assert(offset >= -1);
  return TextRange(offset, offset);
}


int TextRange::getStart() const { return start; }
int TextRange::getEnd() const { return end; }
bool TextRange::isValid() const { return start >= 0 && end >= 0; }
bool TextRange::isCollapsed() const { return start == end; }
bool TextRange::isNormalized() const { return end >= start; }

std::string TextRange::textBefore(const std::string& text) const {
  assert(isNormalized());
  return text.substr(0, start);
}

std::string TextRange::textAfter(const std::string& text) const {
  assert(isNormalized());
  return text.substr(end);
}

std::string TextRange::textInside(const std::string& text) const {
  assert(isNormalized());
  return text.substr(start, end - start);
}

bool TextRange::operator==(const TextRange& other) const {
  return start == other.start && end == other.end;
}

size_t TextRange::hashCode() const {
  size_t hash = 0;
  hash ^= std::hash<int>{}(start);
  hash ^= std::hash<int>{}(end);
  return hash;
}

std::string TextRange::toString() const {
  return "TextRange(start: " + std::to_string(start) +
         ", end: " + std::to_string(end) + ")";
}

const TextRange TextRange::empty = TextRange(-1, -1);

GlyphInfo::GlyphInfo(const Rect& bounds,
  const TextRange& codeUnitRange,
  TextDirection direction)
: graphemeClusterLayoutBounds(bounds),
graphemeClusterCodeUnitRange(codeUnitRange),
writingDirection(direction) {}

GlyphInfo GlyphInfo::create(double left,
  double top,
  double right,
  double bottom,
  int graphemeStart,
  int graphemeEnd,
  bool isLTR) {
Rect bounds(left, top, right, bottom);
TextRange range(graphemeStart, graphemeEnd);
TextDirection direction = isLTR ? TextDirection::LTR : TextDirection::RTL;
return GlyphInfo(bounds, range, direction);
}

bool GlyphInfo::operator==(const GlyphInfo& other) const {
  return graphemeClusterLayoutBounds == other.graphemeClusterLayoutBounds &&
         graphemeClusterCodeUnitRange == other.graphemeClusterCodeUnitRange &&
         writingDirection == other.writingDirection;
}

size_t GlyphInfo::hashCode() {
  size_t hash1 =
      std::hash<std::string>{}(graphemeClusterLayoutBounds.toString());
  size_t hash2 =
      std::hash<std::string>{}(graphemeClusterCodeUnitRange.toString());
  size_t hash3 = std::hash<int>{}(static_cast<int>(writingDirection));
  return hash1 ^ (hash2 << 1) ^ (hash3 << 2);
}

std::string GlyphInfo::toString() const {
  return "Glyph(" + graphemeClusterLayoutBounds.toString() +
         ", textRange: " + graphemeClusterCodeUnitRange.toString() +
         ", direction: " +
         (writingDirection == TextDirection::LTR ? "LTR" : "RTL") + ")";
}

TextDecoration::TextDecoration(int mask) : _mask(mask) {}
 TextDecoration TextDecoration::combine(
    const std::vector<TextDecoration>& decorations) {
  int mask = 0;
  for (const auto& decoration : decorations) {
    mask |= decoration._mask;
  }
  return TextDecoration(mask);
}

bool TextDecoration::contains(const TextDecoration& other) const {
  return (_mask | other._mask) == _mask;
}

const  TextDecoration TextDecoration::none  =  TextDecoration(0x0);
const  TextDecoration TextDecoration::underline = TextDecoration(0x1);
const  TextDecoration TextDecoration::overline = TextDecoration(0x2);
const  TextDecoration TextDecoration::lineThrough = TextDecoration(0x4);

bool  TextDecoration::operator==(const TextDecoration& other) const {
  return _mask == other._mask;
}

int TextDecoration::hashCode() const { return _mask; }

int TextDecoration::getMask() const { return _mask; }

std::string TextDecoration::toString() const {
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

  std::string TextHeightBehavior::textLeadingDistributionToString(
    TextLeadingDistribution distribution) const {
  switch (distribution) {
    case TextLeadingDistribution::PROPORTIONAL:
      return "PROPORTIONAL";
    case TextLeadingDistribution::EVEN:
      return "EVEN";
    default:
      return "unknown";
  }
}

TextHeightBehavior::TextHeightBehavior(bool applyHeightToFirstAscent,
  bool applyHeightToLastDescent,
  TextLeadingDistribution leadingDistribution)
: applyHeightToFirstAscent(applyHeightToFirstAscent),
applyHeightToLastDescent(applyHeightToLastDescent),
leadingDistribution(leadingDistribution) {}


TextHeightBehavior::TextHeightBehavior(int encoded, TextLeadingDistribution leadingDistribution)
: applyHeightToFirstAscent((encoded & 0x1) == 0),
  applyHeightToLastDescent((encoded & 0x2) == 0),
  leadingDistribution(leadingDistribution) {}

  int TextHeightBehavior::_encode() const {
    return (applyHeightToFirstAscent ? 0 : (1 << 0)) |
           (applyHeightToLastDescent ? 0 : (1 << 1));
  }

  bool TextHeightBehavior::operator==(const TextHeightBehavior& other) const {
    return applyHeightToFirstAscent == other.applyHeightToFirstAscent &&
           applyHeightToLastDescent == other.applyHeightToLastDescent &&
           leadingDistribution == other.leadingDistribution;
  }

  size_t TextHeightBehavior::hashCode() const {
    return std::hash<bool>()(applyHeightToFirstAscent) ^
           std::hash<bool>()(applyHeightToLastDescent) ^
           std::hash<int>()(static_cast<int>(leadingDistribution));
  }

  std::string TextHeightBehavior::toString() const {
    std::ostringstream oss;
    oss << "TextHeightBehavior(applyHeightToFirstAscent: "
        << applyHeightToFirstAscent
        << ", applyHeightToLastDescent: " << applyHeightToLastDescent
        << ", leadingDistribution: "
        << textLeadingDistributionToString(leadingDistribution) << ")";
    return oss.str();
  }  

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
        const std::optional<std::vector<FontVariation>>& fontVariations) {
      std::vector<int32_t> result(9, 0);  // Equivalent to Int32List(9)
    
      if (color) {
        result[0] |= 1 << 1;
        result[1] = color->getValue();
      }
      if (decoration) {
        result[0] |= 1 << 2;
        // Assuming decoration value is an integer (e.g., a mask).
        result[2] = static_cast<int32_t>(decoration.value().getMask());
      }
      if (decorationColor) {
        result[0] |= 1 << 3;
        result[3] = decorationColor->getValue();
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

    UITextStyle::UITextStyle(
      std::optional<Color> color ,
      std::optional<TextDecoration> decoration ,
      std::optional<Color> decorationColor,
      std::optional<TextDecorationStyle> decorationStyle ,
      std::optional<double> decorationThickness ,
      std::optional<FontWeight> fontWeight ,
      std::optional<FontStyle> fontStyle ,
      std::optional<TextBaseline> textBaseline ,
      std::optional<std::string> fontFamily ,
      std::optional<std::vector<std::string>> fontFamilyFallback ,
      std::optional<double> fontSize ,
      std::optional<double> letterSpacing ,
      std::optional<double> wordSpacing ,
      std::optional<double> height,
      std::optional<TextLeadingDistribution> leadingDistribution,
      std::optional<Locale> locale,
      std::optional<Paint> background,
      std::optional<Paint> foreground,
      std::optional<std::vector<UIShadow>> shadows,
      std::optional<std::vector<FontFeature>> fontFeatures,
      std::optional<std::vector<FontVariation>> fontVariations)
      : _encoded(_encodeTextStyle(color,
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
        fontVariations)),
        _fontFamily(fontFamily.value_or("")),
        _fontFamilyFallback(fontFamilyFallback),
        _fontSize(fontSize),
        _letterSpacing(letterSpacing),
        _wordSpacing(wordSpacing),
        _height(height),
        _decorationThickness(decorationThickness),
        _locale(locale),
        _background(background),
        _foreground(foreground),
        _shadows(shadows),
        _fontFeatures(fontFeatures),
        _fontVariations(fontVariations),
        _leadingDistribution(leadingDistribution)
         {
    assert(color == std::nullopt || foreground == std::nullopt );
  }

  bool UITextStyle::operator==(const UITextStyle& other) const {
    return _leadingDistribution == other._leadingDistribution &&
           _fontFamily == other._fontFamily && _fontSize == other._fontSize &&
           _letterSpacing == other._letterSpacing &&
           _wordSpacing == other._wordSpacing && _height == other._height &&
           _decorationThickness == other._decorationThickness &&
           _locale == other._locale && _background.value() == other._background.value() &&
           _foreground.value() == other._foreground.value() && _encoded == other._encoded &&
           _shadows == other._shadows &&
           _fontFamilyFallback == other._fontFamilyFallback &&
           _fontFeatures == other._fontFeatures &&
           _fontVariations == other._fontVariations;
  }

  size_t UITextStyle::hashCode() {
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
      hashValue ^= _locale.value().hashCode();
    }
    // if (_background) {
    //   hashValue ^= _background.value().hashCode();
    // }
    // if (_foreground) {
    //   hashValue ^=  _foreground.value().hashCode();
    // }
    if (_shadows) {
      for (const UIShadow& shadow : _shadows.value()) {
        hashValue ^= std::hash<UIShadow*>{}(const_cast<UIShadow*>(&shadow));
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

  std::string flattenFontFamilyFallback(const std::optional<std::vector<std::string>>& fontFamilyFallback) {
    if (fontFamilyFallback && !fontFamilyFallback->empty()) {
        std::ostringstream oss;
        for (size_t i = 0; i < fontFamilyFallback->size(); ++i) {
            oss << fontFamilyFallback->at(i);  // 添加当前字体
            if (i != fontFamilyFallback->size() - 1) {
                oss << ", ";  
            }
        }
        return oss.str();
    }
    return "";  
}

  std::string UITextStyle::toString() const {
    std::ostringstream oss;
    oss << "UITextStyle("
        << "color: "
        << (_encoded[0] & 0x00002 ? Color(_encoded[1]).toString()
                                  : "unspecified")
        << ", "
        << "decoration: "
        << (_encoded[0] & 0x00004 ? TextDecoration(_encoded[2]).toString()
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
                ? flattenFontFamilyFallback(_fontFamilyFallback.value())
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
        << (_encoded[0] & 0x04000 ? _locale ? _locale->toString() : "unspecified"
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
                ? toString<std::vector<UIShadow>>(_shadows.value())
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


  template <typename T>
  std::string UITextStyle::toString(const std::optional<T>& opt) const {
    if (opt) {
      std::ostringstream oss;
      oss << "{ ";
      for (const auto& item : *opt) {
        oss << item.toString() << " ";
      }
      oss << "}";
      return oss.str();
    }
    return "unspecified";
  }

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

ParagraphStyle::ParagraphStyle(
  std::optional<TextAlign> textAlign,
  std::optional<TextDirection> textDirection,
  std::optional<int64_t> maxLines,
  std::optional<std::string> fontFamily,
  std::optional<double> fontSize,
  std::optional<double> height,
  std::optional<TextHeightBehavior> textHeightBehavior,
  std::optional<FontWeight> fontWeight,
  std::optional<FontStyle> fontStyle,
  std::optional<UIStrutStyle> strutStyle,
  std::optional<std::string> ellipsis,
  std::optional<Locale> locale)
  : _encoded(_encodeParagraphStyle(textAlign,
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
                             ? (textHeightBehavior.value().leadingDistribution)
                             : TextLeadingDistribution::PROPORTIONAL) {}

 bool ParagraphStyle::operator==(const ParagraphStyle& other) const {
  return _fontFamily == other._fontFamily && _fontSize == other._fontSize &&
         _height == other._height && _strutStyle == other._strutStyle &&
         _ellipsis == other._ellipsis && _locale == other._locale &&
         _leadingDistribution == other._leadingDistribution &&
         _encoded == other._encoded;
}
                          
size_t ParagraphStyle::hashCode() const {
  size_t result = 17;
  result = result * 31 + std::hash<std::string>{}(_fontFamily.value_or(""));
  result = result * 31 + std::hash<double>{}(_fontSize.value_or(0.0));
  result = result * 31 + std::hash<double>{}(_height.value_or(0.0));
  result = result * 31 + std::hash<std::string>{}(_ellipsis.value_or(""));
  result = result * 31 + static_cast<int>(_leadingDistribution);
  return result;
}
                          
std::string ParagraphStyle::toString() const {
                              std::string result = "ParagraphStyle(";
                          
                              result += "textAlign: ";
                              result += ((_encoded[0] & 0x002) == 0x002) ? std::to_string(_encoded[1])
                                                                       : "unspecified";
                              result += ", textDirection: ";
                              result += ((_encoded[0] & 0x004) == 0x004) ? std::to_string(_encoded[2])
                                                                       : "unspecified";
                              result += ", fontWeight: ";
                              result += ((_encoded[0] & 0x008) == 0x008) ? std::to_string(_encoded[3])
                                                                       : "unspecified";
                              result += ", fontStyle: ";
                              result += ((_encoded[0] & 0x010) == 0x010) ? std::to_string(_encoded[4])
                                                                       : "unspecified";
                              result += ", maxLines: ";
                              result += ((_encoded[0] & 0x020 )== 0x020) ? std::to_string(_encoded[5])
                                                                       : "unspecified";
                              result += ", textHeightBehavior: ";
                              result += ((_encoded[0] & 0x040 )== 0x040) ? std::to_string(_encoded[6])
                                                                       : "unspecified";
                              result += ", fontFamily: ";
                              result += ((_encoded[0] & 0x080) == 0x080)
                                            ? _fontFamily.value_or("unspecified")
                                            : "unspecified";
                              result += ", fontSize: ";
                              result += ((_encoded[0] & 0x100 )== 0x100)
                                            ? std::to_string(_fontSize.value_or(0.0))
                                            : "unspecified";
                              result += ", height: ";
                              result += ((_encoded[0] & 0x200) == 0x200)
                                            ? std::to_string(_height.value_or(0.0))
                                            : "unspecified";
                              result += ", strutStyle: ";
                              result += ((_encoded[0] & 0x400 )== 0x400) ? "strutStyle" : "unspecified";
                              result += ", ellipsis: ";
                              result += ((_encoded[0] & 0x800) == 0x800) ? _ellipsis.value_or("unspecified")
                                                                       : "unspecified";
                              result += ", locale: ";
                              result += ((_encoded[0] & 0x1000) == 0x1000) ? _locale.value().toString()
                                                                         : "unspecified";
                              result += ")";
                          
                              return result;
}
                          
const std::vector<int32_t>& ParagraphStyle::encoded() const { return _encoded; }
TextLeadingDistribution ParagraphStyle::leadingDistribution() const {
                              return _leadingDistribution;
}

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

UIStrutStyle::UIStrutStyle(std::optional< std::string> fontFamily ,
  std::optional<std::vector<std::string>> fontFamilyFallback,
  std::optional<double> fontSize ,
  std::optional<double> height,
  std::optional<TextLeadingDistribution> leadingDistribution,
  std::optional<double> leading,
  std::optional<FontWeight> fontWeight,
  std::optional<FontStyle> fontStyle,
  std::optional<bool> forceStrutHeight )
: _encoded(_encodeStrut(fontFamily,
  fontFamilyFallback,
  fontSize,
  height,
  leadingDistribution,
  leading,
  fontWeight,
  fontStyle,
  forceStrutHeight)),
  _fontFamily(fontFamily),
_fontFamilyFallback(fontFamilyFallback),
_leadingDistribution(leadingDistribution)
 {}

bool UIStrutStyle::enabled() const { return _encoded.lengthInBytes() > 0; }

bool UIStrutStyle::operator==(const UIStrutStyle& other) const {
                     return _fontFamily == other._fontFamily &&
                            _leadingDistribution == other._leadingDistribution &&
                            _fontFamilyFallback == other._fontFamilyFallback &&
                            _encoded.getBuffer() == other._encoded.getBuffer();
}
                 
size_t UIStrutStyle::hashCode() const {
                     size_t hash = 0;
                     for (int64_t i = 0; i < _encoded.lengthInBytes(); ++i) {
                       hash ^= std::hash<uint8_t>{}(_encoded.getBuffer()[i]);
                     }
                     if (_fontFamily.has_value() && !_fontFamily.value().empty()) {
                       hash ^= std::hash<std::string>{}(_fontFamily.value());
                     }
                     if(_leadingDistribution.has_value())
                     hash ^= std::hash<int>{}(static_cast<int>(_leadingDistribution.value()));
                     return hash;
}


NativeParagraphBuilder::NativeParagraphBuilder(const ParagraphStyle& style)
    : defaultLeadingDistribution_(style.leadingDistribution()) {}


    TextBox::TextBox(double left,
      double top,
      double right,
      double bottom,
      TextDirection direction)
  : left(left),
    top(top),
    right(right),
    bottom(bottom),
    direction(direction) {}

    double TextBox::getStart() const {
      return (direction == TextDirection::LTR) ? left : right;
    }
    double TextBox::getEnd() const {
      return (direction == TextDirection::LTR) ? right : left;
    }
  
    Rect TextBox::toRect() const { return Rect::fromLTRB(left, top, right, bottom); }
  
    // Equality operator
    bool TextBox::operator==(const TextBox& other) const {
      return left == other.left && top == other.top && right == other.right &&
             bottom == other.bottom && direction == other.direction;
    }
  
    size_t TextBox::hashCode() const {
      size_t hash = 0;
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
    std::string TextBox::toString() const {
      return "TextBox.fromLTRBD(" + std::to_string(left) + ", " +
             std::to_string(top) + ", " + std::to_string(right) + ", " +
             std::to_string(bottom) + ", " +
             (direction == TextDirection::LTR ? "ltr" : "rtl") + ")";
    }


    TextPosition::TextPosition(int offset, TextAffinity affinity )
      : offset(offset), affinity(affinity) {}

      bool  TextPosition::operator==(const TextPosition& other) const {
        return offset == other.offset && affinity == other.affinity;
      }
    
      size_t  TextPosition::hashCode() const {
        size_t hash = 0;
        hash ^= std::hash<int>{}(offset);
        hash ^= std::hash<int>{}(static_cast<int>(affinity));
        return hash;
      }

      std::string  TextPosition::toString() const {
        std::string affinityStr =
            (affinity == TextAffinity::DOWNSTREAM) ? "downstream" : "upstream";
        return "TextPosition(offset: " + std::to_string(offset) +
               ", affinity: " + affinityStr + ")";
      }

      int  TextPosition::getOffset() const { return offset; }
      TextAffinity  TextPosition::getAffinity() const { return affinity; } 

      ParagraphConstraints::ParagraphConstraints(double width) : width(width) {
        assert(width >= 0);
      }
    
      double ParagraphConstraints::getWidth() const { return width; }
    
      bool ParagraphConstraints::operator==(const ParagraphConstraints& other) const {
        return width == other.width;
      }
    
      size_t ParagraphConstraints::hashCode() const { return std::hash<double>{}(width); }
    
      std::string ParagraphConstraints::toString() const {
        return "ParagraphConstraints(width: " + std::to_string(width) + ")";
      }
         

      LineMetrics::LineMetrics(bool hardBreak,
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

  bool   LineMetrics::operator==(const LineMetrics& other) const {
    return hardBreak == other.hardBreak && ascent == other.ascent &&
           descent == other.descent && unscaledAscent == other.unscaledAscent &&
           height == other.height && width == other.width &&
           left == other.left && baseline == other.baseline &&
           lineNumber == other.lineNumber;
  }

  size_t   LineMetrics::hashCode() {
    return std::hash<bool>()(hardBreak) ^ std::hash<double>()(ascent) ^
           std::hash<double>()(descent) ^ std::hash<double>()(unscaledAscent) ^
           std::hash<double>()(height) ^ std::hash<double>()(width) ^
           std::hash<double>()(left) ^ std::hash<double>()(baseline) ^
           std::hash<int>()(lineNumber);
  }

std::string  LineMetrics::toString() const {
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


std::future<void> loadFontFromList(const std::vector<uint8_t>& list,
    const std::string& fontFamily) {
    return std::async(std::launch::async, [list, fontFamily]() {
        flutter::FontCollection::LoadFontFromList2(list, []() {
            _sendFontChangeMessage();
        }, fontFamily.empty() ? "" : fontFamily);
    });
}

void _sendFontChangeMessage() {
  const std::string kSystemChannelName = "flutter/system";
  std::string jsonMessage = "{\"type\": \"fontsChange\"}";
  std::vector<uint8_t> byteMessage(jsonMessage.begin(), jsonMessage.end());
  std::optional<ByteData> _fontChangeMessage = ByteData(byteMessage);
  PlatformMessageResponseCallback fn = [](const std::optional<ByteData>&) {};
  if (PlatformDispatcher::instance().onPlatformMessage()) {

  PlatformDispatcher::instance().onPlatformMessage()(kSystemChannelName, _fontChangeMessage,
                          fn);
  } else {
  ::keels::channelBuffers.push(kSystemChannelName, _fontChangeMessage, fn);
  }
  }
}  // namespace keels

// #endif