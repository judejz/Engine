// #ifdef ENABLE_RUN_CAPSULE

#include "flutter/lib/ui/text.h"
#include <sstream>
#include "lerp.h"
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

FontFeature FontFeature::localeAware(bool enable = true) {
  return FontFeature("locl", enable ? 1 : 0);
}

FontFeature FontFeature::notationalForms(int value = 1) {
  assert(value >= 0);
  return FontFeature("nalt", value);
}

FontFeature FontFeature::swash(int value = 1) {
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

bool FontVariation::operator==(const FontVariation& other) const {
  return axis == other.axis && value == other.value;
}

int FontVariation::hashCode() const {
  return std::hash<std::string>()(axis) ^ static_cast<int>(value);
}

std::string FontVariation::toString() const {
  return "FontVariation('" + axis + "', " + std::to_string(value) + ")";
}

static FontVariation FontVariation::lerp(const FontVariation* a,
                                         const FontVariation* b,
                                         double t) {
  if (a == nullptr || b == nullptr || a->axis != b->axis) {
    return t < 0.5 ? *a : *b;
  }
  double lerpedValue = lerpDouble(a->value, b->value, t);
  return FontVariation(a->axis,
                       clampDouble(lerpedValue, -32768.0, 32767.999985));
}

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

// TODO
ParagraphStyle::ParagraphStyle(
    const std::optional<TextAlign>& textAlign,
    const std::optional<TextDirection>& textDirection,
    const std::optional<double>& fontSize)
    : encoded_(encodeParagraphStyle(textAlign, textDirection, fontSize)),
      fontSize_(fontSize),
      leadingDistribution_(TextLeadingDistribution::proportional) {}

// TODO
std::vector<int32_t> ParagraphStyle::encodeParagraphStyle(
    const std::optional<TextAlign>& textAlign,
    const std::optional<TextDirection>& textDirection,
    const std::optional<double>& fontSize) {
  std::vector<int32_t> result;
  result.resize(7, 0);

  if (textAlign.has_value()) {
    result[0] |= 1 << 1;
    result[1] = static_cast<int32_t>(textAlign.value());
  }

  if (textDirection.has_value()) {
    result[0] |= 1 << 2;
    result[2] = static_cast<int32_t>(textDirection.value());
  }

  if (fontSize.has_value()) {
    result[0] |= 1 << 8;
  }

  return result;
}

NativeParagraphBuilder::NativeParagraphBuilder(const ParagraphStyle& style)
    : defaultLeadingDistribution_(style.leadingDistribution()) {}

}  // namespace keels

// #endif