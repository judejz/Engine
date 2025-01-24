#ifndef STRUT_STYLE_H
#define STRUT_STYLE_H

#include <string>
#include <vector>
#include <optional>
#include <iostream>
namespace keels {
enum class FontWeight {
    w100,
    w200,
    w300,
    w400,
    w500,
    w600,
    w700,
    w800,
    w900
};

enum class FontStyle {
    normal,
    italic
};

class StrutStyle {
public:
    StrutStyle(
        std::optional<std::string> fontFamily = std::nullopt,
        std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
        std::optional<double> fontSize = std::nullopt,
        std::optional<double> height = std::nullopt,
        std::optional<double> leading = std::nullopt,
        std::optional<FontWeight> fontWeight = std::nullopt,
        std::optional<FontStyle> fontStyle = std::nullopt,
        std::optional<bool> forceStrutHeight = std::nullopt,
        std::optional<std::string> debugLabel = std::nullopt,
        std::optional<std::string> package = std::nullopt
    );

    std::optional<std::string> fontFamily;
    std::optional<std::vector<std::string>> fontFamilyFallback;
    std::optional<double> fontSize;
    std::optional<double> height;
    std::optional<double> leading;
    std::optional<FontWeight> fontWeight;
    std::optional<FontStyle> fontStyle;
    std::optional<bool> forceStrutHeight;
    std::optional<std::string> debugLabel;
    std::optional<std::string> package;

    static const StrutStyle disabled;

    bool operator==(const StrutStyle& other) const;
    bool operator!=(const StrutStyle& other) const;

    std::string toString() const;
};
} // namespace keels
#endif // STRUT_STYLE_H