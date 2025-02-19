#include "text_style.h"
namespace keels {

// TextDecoration implementation
TextDecoration::TextDecoration(Decoration decoration) : decoration(decoration) {}

// TextDecorationStyle implementation
TextDecorationStyle::TextDecorationStyle(DecorationStyle style) : style(style) {}

// TextStyle implementation
TextStyle::TextStyle(
    bool inherit,
    std::optional<Color> color,
    std::optional<Color> backgroundColor,
    std::optional<double> fontSize,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<double> letterSpacing,
    std::optional<double> wordSpacing,
    std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<TextDecoration> decoration,
    std::optional<Color> decorationColor,
    std::optional<TextDecorationStyle> decorationStyle,
    std::optional<double> decorationThickness,
    std::optional<std::string> debugLabel
) : inherit(inherit),
    color(color),
    backgroundColor(backgroundColor),
    fontSize(fontSize),
    fontWeight(fontWeight),
    fontStyle(fontStyle),
    letterSpacing(letterSpacing),
    wordSpacing(wordSpacing),
    height(height),
    leadingDistribution(leadingDistribution),
    fontFamily(fontFamily),
    fontFamilyFallback(fontFamilyFallback),
    decoration(decoration),
    decorationColor(decorationColor),
    decorationStyle(decorationStyle),
    decorationThickness(decorationThickness),
    debugLabel(debugLabel) {}

// Getters
bool TextStyle::getInherit() const { return inherit; }
std::optional<Color> TextStyle::getColor() const { return color; }
std::optional<Color> TextStyle::getBackgroundColor() const { return backgroundColor; }
std::optional<double> TextStyle::getFontSize() const { return fontSize; }
std::optional<FontWeight> TextStyle::getFontWeight() const { return fontWeight; }
std::optional<FontStyle> TextStyle::getFontStyle() const { return fontStyle; }
std::optional<double> TextStyle::getLetterSpacing() const { return letterSpacing; }
std::optional<double> TextStyle::getWordSpacing() const { return wordSpacing; }
std::optional<double> TextStyle::getHeight() const { return height; }
std::optional<TextLeadingDistribution> TextStyle::getLeadingDistribution() const { return leadingDistribution; }
std::optional<std::string> TextStyle::getFontFamily() const { return fontFamily; }
std::optional<std::vector<std::string>> TextStyle::getFontFamilyFallback() const { return fontFamilyFallback; }
std::optional<TextDecoration> TextStyle::getDecoration() const { return decoration; }
std::optional<Color> TextStyle::getDecorationColor() const { return decorationColor; }
std::optional<TextDecorationStyle> TextStyle::getDecorationStyle() const { return decorationStyle; }
std::optional<double> TextStyle::getDecorationThickness() const { return decorationThickness; }
std::optional<std::string> TextStyle::getDebugLabel() const { return debugLabel; }

// Setters
void TextStyle::setInherit(bool inherit) { this->inherit = inherit; }
void TextStyle::setColor(std::optional<Color> color) { this->color = color; }
void TextStyle::setBackgroundColor(std::optional<Color> backgroundColor) { this->backgroundColor = backgroundColor; }
void TextStyle::setFontSize(std::optional<double> fontSize) { this->fontSize = fontSize; }
void TextStyle::setFontWeight(std::optional<FontWeight> fontWeight) { this->fontWeight = fontWeight; }
void TextStyle::setFontStyle(std::optional<FontStyle> fontStyle) { this->fontStyle = fontStyle; }
void TextStyle::setLetterSpacing(std::optional<double> letterSpacing) { this->letterSpacing = letterSpacing; }
void TextStyle::setWordSpacing(std::optional<double> wordSpacing) { this->wordSpacing = wordSpacing; }
void TextStyle::setHeight(std::optional<double> height) { this->height = height; }
void TextStyle::setFontFamily(std::optional<std::string> fontFamily) { this->fontFamily = fontFamily; }
void TextStyle::setFontFamilyFallback(std::optional<std::vector<std::string>> fontFamilyFallback) { this->fontFamilyFallback = fontFamilyFallback; }
void TextStyle::setDecoration(std::optional<TextDecoration> decoration) { this->decoration = decoration; }
void TextStyle::setDecorationColor(std::optional<Color> decorationColor) { this->decorationColor = decorationColor; }
void TextStyle::setDecorationStyle(std::optional<TextDecorationStyle> decorationStyle) { this->decorationStyle = decorationStyle; }
void TextStyle::setDecorationThickness(std::optional<double> decorationThickness) { this->decorationThickness = decorationThickness; }
void TextStyle::setDebugLabel(std::optional<std::string> debugLabel) { this->debugLabel = debugLabel; }

// CopyWith method
TextStyle TextStyle::copyWith(
    std::optional<bool> inherit,
    std::optional<Color> color,
    std::optional<Color> backgroundColor,
    std::optional<double> fontSize,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<double> letterSpacing,
    std::optional<double> wordSpacing,
    std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<TextDecoration> decoration,
    std::optional<Color> decorationColor,
    std::optional<TextDecorationStyle> decorationStyle,
    std::optional<double> decorationThickness,
    std::optional<std::string> debugLabel
) const {
    return TextStyle(
        inherit.value_or(this->inherit),
        color.value_or(this->color.value_or(Color(255,0, 0, 0))),
        backgroundColor.value_or(this->backgroundColor.value_or(Color(255,0, 0, 0))),
        fontSize.value_or(this->fontSize.value_or(12.0)),
        fontWeight.value_or(this->fontWeight.value_or(FontWeight::w400)),
        fontStyle.value_or(this->fontStyle.value_or(FontStyle::normal)),
        letterSpacing.value_or(this->letterSpacing.value_or(0.0)),
        wordSpacing.value_or(this->wordSpacing.value_or(0.0)),
        height.value_or(this->height.value_or(1.0)),
        leadingDistribution.value_or(this->leadingDistribution.value_or(TextLeadingDistribution::proportional)),
        fontFamily.value_or(this->fontFamily.value_or("")),
        fontFamilyFallback.value_or(this->fontFamilyFallback.value_or(std::vector<std::string>())),
        decoration.value_or(this->decoration.value_or(TextDecoration::none)),
        decorationColor.value_or(this->decorationColor.value_or(Color(255,0, 0, 0))),
        decorationStyle.value_or(this->decorationStyle.value_or(TextDecorationStyle::solid)),
        decorationThickness.value_or(this->decorationThickness.value_or(1.0)),
        debugLabel.value_or(this->debugLabel.value_or(""))
    );
}
} // namespace keels