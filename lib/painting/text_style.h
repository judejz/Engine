#ifndef TEXT_STYLE_H
#define TEXT_STYLE_H

#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <unordered_map>
#include <algorithm>
#include "flutter/lib/ui/painting.h"
#include "basic_types.h"

namespace keels {

class TextDecoration {
public:
    enum Decoration {
        none, underline, overline, lineThrough
    };
    TextDecoration(Decoration decoration);
    Decoration decoration;
};

class TextDecorationStyle {
public:
    enum DecorationStyle {
        solid, double_, dotted, dashed, wavy
    };
    TextDecorationStyle(DecorationStyle style);
    DecorationStyle style;
};

class TextStyle {
public:
    TextStyle(
        bool inherit = true,
        std::optional<Color> color = std::nullopt,
        std::optional<Color> backgroundColor = std::nullopt,
        std::optional<double> fontSize = std::nullopt,
        std::optional<FontWeight> fontWeight = std::nullopt,
        std::optional<FontStyle> fontStyle = std::nullopt,
        std::optional<double> letterSpacing = std::nullopt,
        std::optional<double> wordSpacing = std::nullopt,
        std::optional<double> height = std::nullopt,
        std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
        std::optional<std::string> fontFamily = std::nullopt,
        std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
        std::optional<TextDecoration> decoration = std::nullopt,
        std::optional<Color> decorationColor = std::nullopt,
        std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
        std::optional<double> decorationThickness = std::nullopt,
        std::optional<std::string> debugLabel = std::nullopt
    );

    // Copy constructor
    TextStyle(const TextStyle& other) = default;

    // Move constructor
    TextStyle(TextStyle&& other) = default;

    // Copy assignment operator
    TextStyle& operator=(const TextStyle& other) = default;

    // Move assignment operator
    TextStyle& operator=(TextStyle&& other) = default;

    // Getters
    bool getInherit() const;
    std::optional<Color> getColor() const;
    std::optional<Color> getBackgroundColor() const;
    std::optional<double> getFontSize() const;
    std::optional<FontWeight> getFontWeight() const;
    std::optional<FontStyle> getFontStyle() const;
    std::optional<double> getLetterSpacing() const;
    std::optional<double> getWordSpacing() const;
    std::optional<double> getHeight() const;
    std::optional<TextLeadingDistribution> getLeadingDistribution() const;
    std::optional<std::string> getFontFamily() const;
    std::optional<std::vector<std::string>> getFontFamilyFallback() const;
    std::optional<TextDecoration> getDecoration() const;
    std::optional<Color> getDecorationColor() const;
    std::optional<TextDecorationStyle> getDecorationStyle() const;
    std::optional<double> getDecorationThickness() const;
    std::optional<std::string> getDebugLabel() const;

    // Setters
    void setInherit(bool inherit);
    void setColor(std::optional<Color> color);
    void setBackgroundColor(std::optional<Color> backgroundColor);
    void setFontSize(std::optional<double> fontSize);
    void setFontWeight(std::optional<FontWeight> fontWeight);
    void setFontStyle(std::optional<FontStyle> fontStyle);
    void setLetterSpacing(std::optional<double> letterSpacing);
    void setWordSpacing(std::optional<double> wordSpacing);
    void setHeight(std::optional<double> height);
    void setLeadingDistribution(std::optional<TextLeadingDistribution> leadingDistribution);
    void setFontFamily(std::optional<std::string> fontFamily);
    void setFontFamilyFallback(std::optional<std::vector<std::string>> fontFamilyFallback);
    void setDecoration(std::optional<TextDecoration> decoration);
    void setDecorationColor(std::optional<Color> decorationColor);
    void setDecorationStyle(std::optional<TextDecorationStyle> decorationStyle);
    void setDecorationThickness(std::optional<double> decorationThickness);
    void setDebugLabel(std::optional<std::string> debugLabel);

    // CopyWith method
    TextStyle copyWith(
    std::optional<bool> inherit = std::nullopt,
    std::optional<Color> color = std::nullopt,
    std::optional<Color> backgroundColor = std::nullopt,
    std::optional<double> fontSize = std::nullopt,
    std::optional<FontWeight> fontWeight = std::nullopt,
    std::optional<FontStyle> fontStyle = std::nullopt,
    std::optional<double> letterSpacing = std::nullopt,
    std::optional<double> wordSpacing = std::nullopt,
    std::optional<double> height = std::nullopt,
    std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
    std::optional<std::string> fontFamily = std::nullopt,
    std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
    std::optional<TextDecoration> decoration = std::nullopt,
    std::optional<Color> decorationColor = std::nullopt,
    std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
    std::optional<double> decorationThickness = std::nullopt,
    std::optional<std::string> debugLabel = std::nullopt
) const;

private:
    bool inherit;
    std::optional<Color> color;
    std::optional<Color> backgroundColor;
    std::optional<double> fontSize;
    std::optional<FontWeight> fontWeight;
    std::optional<FontStyle> fontStyle;
    std::optional<double> letterSpacing;
    std::optional<double> wordSpacing;
    std::optional<double> height;
    std::optional<TextLeadingDistribution> leadingDistribution;
    std::optional<std::string> fontFamily;
    std::optional<std::vector<std::string>> fontFamilyFallback;
    std::optional<TextDecoration> decoration;
    std::optional<Color> decorationColor;
    std::optional<TextDecorationStyle> decorationStyle;
    std::optional<double> decorationThickness;
    std::optional<std::string> debugLabel;
};
} // namespace keels
#endif // TEXT_STYLE_H