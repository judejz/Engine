#ifndef TEXT_STYLE_H
#define TEXT_STYLE_H

#include "basic_types.h"
#include "box_shadow.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "text_painter.h"
#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace keels {

const std::string kDefaultDebugLabel = "unknown";
std::string kColorForegroundWarning =
    "Cannot provide both a color and a foreground\n"
    "The color argument is just a shorthand for \"foreground: Paint()..color = "
    "color\".";
std::string kColorBackgroundWarning =
    "Cannot provide both a backgroundColor and a background\n"
    "The backgroundColor argument is just a shorthand for \"background: "
    "Paint()..color = color\".";

class TextDecoration {
  public:
    enum Decoration { none, underline, overline, lineThrough };
    TextDecoration(Decoration decoration);
    Decoration decoration;
};

class TextDecorationStyle {
  public:
    enum DecorationStyle { solid, double_, dotted, dashed, wavy };
    TextDecorationStyle(DecorationStyle style);
    DecorationStyle style;
};

//
class TextStyle : public Diagnosticable {
  public:
    TextStyle(bool inherit = true, std::optional<Color> color = std::nullopt,
              std::optional<Color> backgroundColor = std::nullopt,
              std::optional<double> fontSize = std::nullopt,
              std::optional<FontWeight> fontWeight = std::nullopt,
              std::optional<FontStyle> fontStyle = std::nullopt,
              std::optional<double> letterSpacing = std::nullopt,
              std::optional<double> wordSpacing = std::nullopt,
              std::optional<TextBaseline> textBaseline = std::nullopt, // 新增
              std::optional<double> height = std::nullopt,
              std::optional<TextLeadingDistribution> leadingDistribution =
                  std::nullopt,
              std::optional<std::string> locale = std::nullopt,          // 新增
              std::optional<Paint> foreground = std::nullopt,            // 新增
              std::optional<Paint> background = std::nullopt,            // 新增
              std::optional<std::vector<Shadow>> shadows = std::nullopt, // 新增
              std::optional<std::vector<FontFeature>> fontFeatures =
                  std::nullopt, // 新增
              std::optional<std::vector<FontVariation>> fontVariations =
                  std::nullopt, // 新增
              std::optional<std::string> fontFamily = std::nullopt,
              std::optional<std::vector<std::string>> fontFamilyFallback =
                  std::nullopt,
              std::optional<TextDecoration> decoration = std::nullopt,
              std::optional<Color> decorationColor = std::nullopt,
              std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
              std::optional<double> decorationThickness = std::nullopt,
              std::optional<std::string> debugLabel = std::nullopt,
              std::optional<std::string> package = std::nullopt,  // 新增
              std::optional<TextOverflow> overflow = std::nullopt // 新增
    );

    // Copy constructor
    TextStyle(const TextStyle &other) = default;

    // Move constructor
    TextStyle(TextStyle &&other) = default;

    // Copy assignment operator
    TextStyle &operator=(const TextStyle &other) = default;

    // Move assignment operator
    TextStyle &operator=(TextStyle &&other) = default;

    // Getters
    bool getInherit() const;
    std::optional<Color> getColor() const;
    std::optional<Color> getBackgroundColor() const;
    std::optional<double> getFontSize() const;
    std::optional<FontWeight> getFontWeight() const;
    std::optional<FontStyle> getFontStyle() const;
    std::optional<double> getLetterSpacing() const;
    std::optional<double> getWordSpacing() const;
    std::optional<TextBaseline> getTextBaseline() const;
    std::optional<double> getHeight() const;
    std::optional<TextLeadingDistribution> getLeadingDistribution() const;
    std::optional<std::string> getLocale() const;
    std::optional<std::string> getFontFamily() const;
    std::optional<std::vector<std::string>> getFontFamilyFallback() const;
    std::optional<TextDecoration> getDecoration() const;
    std::optional<Color> getDecorationColor() const;
    std::optional<TextDecorationStyle> getDecorationStyle() const;
    std::optional<double> getDecorationThickness() const;
    std::optional<std::string> getDebugLabel() const;
    std::optional<Paint> getForeground() const;
    std::optional<Paint> getBackground() const;
    std::optional<std::vector<Shadow>> getShadows() const;
    std::optional<std::vector<FontFeature>> getFontFeatures() const;
    std::optional<std::vector<FontVariation>> getFontVariations() const;
    std::optional<std::string> getPackage() const;
    std::optional<TextOverflow> getOverflow() const;

    // Setters
    void setInherit(bool inherit);
    void setColor(std::optional<Color> color);
    void setBackgroundColor(std::optional<Color> backgroundColor);
    void setFontSize(std::optional<double> fontSize);
    void setFontWeight(std::optional<FontWeight> fontWeight);
    void setFontStyle(std::optional<FontStyle> fontStyle);
    void setLetterSpacing(std::optional<double> letterSpacing);
    void setWordSpacing(std::optional<double> wordSpacing);
    void setTextBaseline(std::optional<TextBaseline> textBaseline);
    void setHeight(std::optional<double> height);
    void setLeadingDistribution(
        std::optional<TextLeadingDistribution> leadingDistribution);
    void setLocale(std::optional<std::string> locale);
    void setFontFamily(std::optional<std::string> fontFamily);
    void setFontFamilyFallback(
        std::optional<std::vector<std::string>> fontFamilyFallback);
    void setDecoration(std::optional<TextDecoration> decoration);
    void setDecorationColor(std::optional<Color> decorationColor);
    void setDecorationStyle(std::optional<TextDecorationStyle> decorationStyle);
    void setDecorationThickness(std::optional<double> decorationThickness);
    void setDebugLabel(std::optional<std::string> debugLabel);
    void setForeground(std::optional<Paint> foreground);
    void setBackground(std::optional<Paint> background);
    void setShadows(std::optional<std::vector<Shadow>> shadows);
    void setFontFeatures(std::optional<std::vector<FontFeature>> fontFeatures);
    void
    setFontVariations(std::optional<std::vector<FontVariation>> fontVariations);
    void setPackage(std::optional<std::string> package);
    void setOverflow(std::optional<TextOverflow> overflow);

    TextStyle copyWith(
        std::optional<bool> inherit = std::nullopt,
        std::optional<Color> color = std::nullopt,
        std::optional<Color> backgroundColor = std::nullopt,
        std::optional<double> fontSize = std::nullopt,
        std::optional<FontWeight> fontWeight = std::nullopt,
        std::optional<FontStyle> fontStyle = std::nullopt,
        std::optional<double> letterSpacing = std::nullopt,
        std::optional<double> wordSpacing = std::nullopt,
        std::optional<TextBaseline> textBaseline = std::nullopt,
        std::optional<double> height = std::nullopt,
        std::optional<TextLeadingDistribution> leadingDistribution =
            std::nullopt,
        std::optional<std::string> locale = std::nullopt,
        std::optional<Paint> foreground = std::nullopt,
        std::optional<Paint> background = std::nullopt,
        std::optional<std::vector<Shadow>> shadows = std::nullopt,
        std::optional<std::vector<FontFeature>> fontFeatures = std::nullopt,
        std::optional<std::vector<FontVariation>> fontVariations = std::nullopt,
        std::optional<std::string> fontFamily = std::nullopt,
        std::optional<std::vector<std::string>> fontFamilyFallback =
            std::nullopt,
        std::optional<TextDecoration> decoration = std::nullopt,
        std::optional<Color> decorationColor = std::nullopt,
        std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
        std::optional<double> decorationThickness = std::nullopt,
        std::optional<std::string> debugLabel = std::nullopt,
        std::optional<std::string> package = std::nullopt,
        std::optional<TextOverflow> overflow = std::nullopt) const;

  private:
    bool inherit;
    std::optional<Color> color;
    std::optional<Color> backgroundColor;
    std::optional<double> fontSize;
    std::optional<FontWeight> fontWeight;
    std::optional<FontStyle> fontStyle;
    std::optional<double> letterSpacing;
    std::optional<double> wordSpacing;
    std::optional<TextBaseline> textBaseline;
    std::optional<double> height;
    std::optional<TextLeadingDistribution> leadingDistribution;
    std::optional<std::string> locale;
    std::optional<std::string> fontFamily;
    std::optional<std::vector<std::string>> fontFamilyFallback;
    std::optional<TextDecoration> decoration;
    std::optional<Color> decorationColor;
    std::optional<TextDecorationStyle> decorationStyle;
    std::optional<double> decorationThickness;
    std::optional<std::string> debugLabel;
    std::optional<Paint> foreground;
    std::optional<Paint> background;
    std::optional<std::vector<Shadow>> shadows;
    std::optional<std::vector<FontFeature>> fontFeatures;
    std::optional<std::vector<FontVariation>> fontVariations;
    std::optional<std::string> package;
    std::optional<TextOverflow> overflow;
};
} // namespace keels
#endif // TEXT_STYLE_H