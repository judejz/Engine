// #ifdef ENABLE_RUN_CAPSULE

#include "flutter/lib/ui/text.h"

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