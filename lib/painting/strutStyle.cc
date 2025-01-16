#include "strutStyle.h"
namespace keels {
StrutStyle::StrutStyle(
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<double> fontSize,
    std::optional<double> height,
    std::optional<double> leading,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<bool> forceStrutHeight,
    std::optional<std::string> debugLabel,
    std::optional<std::string> package
) : fontFamily(fontFamily), fontFamilyFallback(fontFamilyFallback), fontSize(fontSize), height(height), leading(leading), fontWeight(fontWeight), fontStyle(fontStyle), forceStrutHeight(forceStrutHeight), debugLabel(debugLabel), package(package) {}

const StrutStyle StrutStyle::disabled = StrutStyle(
    std::nullopt,
    std::nullopt,
    std::nullopt,
    0.0,
    0.0,
    std::nullopt,
    std::nullopt,
    std::nullopt,
    std::nullopt,
    std::nullopt
);

bool StrutStyle::operator==(const StrutStyle& other) const {
    return fontFamily == other.fontFamily &&
           fontFamilyFallback == other.fontFamilyFallback &&
           fontSize == other.fontSize &&
           height == other.height &&
           leading == other.leading &&
           fontWeight == other.fontWeight &&
           fontStyle == other.fontStyle &&
           forceStrutHeight == other.forceStrutHeight &&
           debugLabel == other.debugLabel &&
           package == other.package;
}

bool StrutStyle::operator!=(const StrutStyle& other) const {
    return !(*this == other);
}

std::string StrutStyle::toString() const {
    std::string result = "StrutStyle(";
    if (fontFamily) result += "fontFamily: " + *fontFamily + ", ";
    if (fontFamilyFallback) {
        result += "fontFamilyFallback: [";
        for (const auto& family : *fontFamilyFallback) {
            result += family + ", ";
        }
        result.pop_back(); // Remove trailing comma
        result += "], ";
    }
    if (fontSize) result += "fontSize: " + std::to_string(*fontSize) + ", ";
    if (height) result += "height: " + std::to_string(*height) + ", ";
    if (leading) result += "leading: " + std::to_string(*leading) + ", ";
    if (fontWeight) result += "fontWeight: " + std::to_string(static_cast<int>(*fontWeight)) + ", ";
    if (fontStyle) result += "fontStyle: " + std::to_string(static_cast<int>(*fontStyle)) + ", ";
    if (forceStrutHeight) result += "forceStrutHeight: " + std::to_string(*forceStrutHeight) + ", ";
    if (debugLabel) result += "debugLabel: " + *debugLabel + ", ";
    if (package) result += "package: " + *package + ", ";
    if (!result.empty()) result.pop_back(); // Remove trailing comma
    result += ")";
    return result;
}
} // namespace keels