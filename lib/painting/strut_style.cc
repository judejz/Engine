#include "strut_style.h"
#include "gradient.cc"

namespace keels {
StrutStyle::StrutStyle(
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize, std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<double> leading, std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle, std::optional<bool> forceStrutHeight,
    std::optional<std::string> debugLabel, std::optional<std::string> package)
    : fontFamily(fontFamily), fontSize(fontSize), height(height),
      leadingDistribution(leadingDistribution), leading(leading),
      fontWeight(fontWeight), fontStyle(fontStyle),
      forceStrutHeight(forceStrutHeight), debugLabel(debugLabel),
      fontFamilyFallback_(fontFamilyFallback), package_(package) {}
    // : fontFamily(fontFamily), fontSize(fontSize), height(height),
    //   leadingDistribution(leadingDistribution), leading(leading),
    //   fontWeight(fontWeight), fontStyle(fontStyle),
    //   forceStrutHeight(forceStrutHeight), debugLabel(debugLabel),
    //   fontFamilyFallback_(fontFamilyFallback), package_(package) {}

const StrutStyle StrutStyle::disabled = StrutStyle(
    std::nullopt, std::nullopt,  std::nullopt, 0.0, std::nullopt, 0.0, std::nullopt,
    std::nullopt, std::nullopt,  std::nullopt, std::nullopt);

bool StrutStyle::operator==(const StrutStyle &other) const {
    return fontFamily == other.fontFamily &&
           fontFamilyFallback_ == other.fontFamilyFallback_ &&
           fontSize == other.fontSize && height == other.height &&
           leading == other.leading && fontWeight == other.fontWeight &&
           fontStyle == other.fontStyle &&
           forceStrutHeight == other.forceStrutHeight &&
           debugLabel == other.debugLabel && package_ == other.package_;
}

bool StrutStyle::operator!=(const StrutStyle &other) const {
    return !(*this == other);
}

int64_t StrutStyle::hashCode(const std::string &fontFamily, double fontSize,
                             int64_t fontWeight, int64_t fontStyle,
                             double height, double leading,
                             bool forceStrutHeight) {
    std::size_t seed = 0;
    hash_combine(seed, fontFamily);
    hash_combine(seed, fontSize);
    hash_combine(seed, fontWeight);
    hash_combine(seed, fontStyle);
    hash_combine(seed, height);
    hash_combine(seed, leading);
    hash_combine(seed, forceStrutHeight);
    return static_cast<int64_t>(seed);
}

std::string StrutStyle::toStringShort() {
    // TODO 待适配为 foundation/object.dart中的 objectRuntimeType
    return toString();
}

std::string StrutStyle::toString() const {
    std::string result = "StrutStyle(";
    if (fontFamily)
        result += "fontFamily: " + *fontFamily + ", ";
    if (fontFamilyFallback_) {
        result += "fontFamilyFallback_: [";
        for (const auto &family : *fontFamilyFallback_) {
            result += family + ", ";
        }
        result.pop_back(); // Remove trailing comma
        result += "], ";
    }
    if (fontSize)
        result += "fontSize: " + std::to_string(*fontSize) + ", ";
    if (height)
        result += "height: " + std::to_string(*height) + ", ";
    if (leading)
        result += "leading: " + std::to_string(*leading) + ", ";
    if (fontWeight)
        result +=
            "fontWeight: " + std::to_string(static_cast<int>(*fontWeight)) +
            ", ";
    if (fontStyle)
        result +=
            "fontStyle: " + std::to_string(static_cast<int>(*fontStyle)) + ", ";
    if (forceStrutHeight)
        result +=
            "forceStrutHeight: " + std::to_string(*forceStrutHeight) + ", ";
    if (debugLabel)
        result += "debugLabel: " + *debugLabel + ", ";
    if (package_)
        result += "package: " + *package_ + ", ";
    if (!result.empty())
        result.pop_back(); // Remove trailing comma
    result += ")";
    return result;
}
} // namespace keels