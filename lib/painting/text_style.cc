#include "text_style.h"
namespace keels {

// TextDecoration implementation
TextDecoration::TextDecoration(Decoration decoration)
    : decoration(decoration) {}

// TextDecorationStyle implementation
TextDecorationStyle::TextDecorationStyle(DecorationStyle style)
    : style(style) {}

// TextStyle implementation
// TextStyle::TextStyle(
//   bool inherit, std::optional<Color> color,
//   std::optional<Color> backgroundColor, std::optional<double> fontSize,
//   std::optional<FontWeight> fontWeight, std::optional<FontStyle> fontStyle,
//   std::optional<double> letterSpacing, std::optional<double> wordSpacing,
//   std::optional<TextBaseline> textBaseline, std::optional<double> height,
//   std::optional<TextLeadingDistribution> leadingDistribution,
//   std::optional<Locale> locale, std::optional<Paint> foreground,
//   std::optional<Paint> background, std::optional<std::vector<Shadow>> shadows,
//   std::optional<std::vector<FontFeature>> fontFeatures,
//   std::optional<std::vector<FontVariation>> fontVariations,
//   std::optional<TextDecoration> decoration,
//   std::optional<Color> decorationColor,
//   std::optional<TextDecorationStyle> decorationStyle,
//   std::optional<double> decorationThickness,
//   std::optional<std::string> debugLabel,
//   std::optional<std::string> fontFamily,
//   std::optional<std::vector<std::string>> fontFamilyFallback,
//   std::optional<std::string> package, std::optional<TextOverflow> overflow)
//   : inherit(inherit), color(color), backgroundColor(backgroundColor),
//     fontSize(fontSize), fontWeight(fontWeight), fontStyle(fontStyle),
//     letterSpacing(letterSpacing), wordSpacing(wordSpacing),
//     textBaseline(textBaseline), height(height),
//     leadingDistribution(leadingDistribution), locale(locale),
//     foreground(foreground), background(background), shadows(shadows),
//     fontFeatures(fontFeatures), fontVariations(fontVariations),
//     decoration(decoration), decorationColor(decorationColor),
//     decorationStyle(decorationStyle),
//     decorationThickness(decorationThickness), debugLabel(debugLabel),
//     fontFamilyFallback(fontFamilyFallback), package(package),
//     overflow(overflow) {
    TextStyle::TextStyle(
        bool inherit, std::optional<Color> color,
        std::optional<Color> backgroundColor, std::optional<double> fontSize,
        std::optional<FontWeight> fontWeight, std::optional<FontStyle> fontStyle,
        std::optional<double> letterSpacing, std::optional<double> wordSpacing,
        std::optional<TextBaseline> textBaseline, std::optional<double> height,
        std::optional<TextLeadingDistribution> leadingDistribution,
        std::optional<Locale> locale, std::optional<Paint> foreground,
        std::optional<Paint> background, std::optional<std::vector<Shadow>> shadows,
        std::optional<std::vector<FontFeature>> fontFeatures,
        std::optional<std::vector<FontVariation>> fontVariations,
        std::optional<TextDecoration> decoration,
        std::optional<Color> decorationColor,
        std::optional<TextDecorationStyle> decorationStyle,
        std::optional<double> decorationThickness,
        std::optional<std::string> debugLabel,
        std::optional<std::string> fontFamily,
        std::optional<std::vector<std::string>> fontFamilyFallback,
        std::optional<std::string> package, std::optional<TextOverflow> overflow)
    : inherit(inherit), color(color), backgroundColor(backgroundColor),
      fontSize(fontSize), fontWeight(fontWeight), fontStyle(fontStyle),
      letterSpacing(letterSpacing), wordSpacing(wordSpacing),
      textBaseline(textBaseline), height(height),
      leadingDistribution(leadingDistribution), locale(locale),
      foreground(foreground), background(background), shadows(shadows),
      fontFeatures(fontFeatures), fontVariations(fontVariations),
      decoration(decoration), decorationColor(decorationColor),
      decorationStyle(decorationStyle),
      decorationThickness(decorationThickness), debugLabel(debugLabel),
      fontFamily(fontFamily), fontFamilyFallback(fontFamilyFallback),
      package(package), overflow(overflow) {
  if (package.has_value()) {
      this->fontFamily = "packages/" + package.value() + "/" +
                         (fontFamily.has_value() ? fontFamily.value() : "");
  } else {
      this->fontFamily = fontFamily.value_or("");
  }

//   assert(!(color.has_value() && foreground.has_value()) &&
//          kColorForegroundWarning);
//   assert(!(backgroundColor.has_value() && background.has_value()) &&
//          kColorBackgroundWarning);
    assert(!(color.has_value() && foreground.has_value()) && "Font color and foreground cannot both be provided");
    assert(!(backgroundColor.has_value() && background.has_value()) && "Background color and background paint cannot both be provided");
     
}
// Getters
bool TextStyle::getInherit() const { return inherit; }
std::optional<Color> TextStyle::getColor() const { return color; }
std::optional<Color> TextStyle::getBackgroundColor() const {
    return backgroundColor;
}
std::optional<double> TextStyle::getFontSize() const { return fontSize; }
std::optional<FontWeight> TextStyle::getFontWeight() const {
    return fontWeight;
}
std::optional<FontStyle> TextStyle::getFontStyle() const { return fontStyle; }
std::optional<double> TextStyle::getLetterSpacing() const {
    return letterSpacing;
}
std::optional<double> TextStyle::getWordSpacing() const { return wordSpacing; }
std::optional<TextBaseline> TextStyle::getTextBaseline() const {
    return textBaseline;
}
std::optional<double> TextStyle::getHeight() const { return height; }
std::optional<TextLeadingDistribution>
TextStyle::getLeadingDistribution() const {
    return leadingDistribution;
}
std::optional<Locale> TextStyle::getLocale() const { return locale; }
std::optional<std::string> TextStyle::getFontFamily() const {
    return fontFamily;
}
std::optional<std::vector<std::string>>
TextStyle::getFontFamilyFallback() const {
    return fontFamilyFallback;
}
std::optional<TextDecoration> TextStyle::getDecoration() const {
    return decoration;
}
std::optional<Color> TextStyle::getDecorationColor() const {
    return decorationColor;
}
std::optional<TextDecorationStyle> TextStyle::getDecorationStyle() const {
    return decorationStyle;
}
std::optional<double> TextStyle::getDecorationThickness() const {
    return decorationThickness;
}
std::optional<std::string> TextStyle::getDebugLabel() const {
    return debugLabel;
}
std::optional<Paint> TextStyle::getForeground() const { return foreground; }

std::optional<Paint> TextStyle::getBackground() const { return background; }

std::optional<std::vector<Shadow>> TextStyle::getShadows() const {
    return shadows;
}

std::optional<std::vector<FontFeature>> TextStyle::getFontFeatures() const {
    return fontFeatures;
}

std::optional<std::vector<FontVariation>> TextStyle::getFontVariations() const {
    return fontVariations;
}

std::optional<std::string> TextStyle::getPackage() const { return package; }

std::optional<TextOverflow> TextStyle::getOverflow() const { return overflow; }

// Setters
void TextStyle::setInherit(bool inherit) { this->inherit = inherit; }
void TextStyle::setColor(std::optional<Color> color) { this->color = color; }
void TextStyle::setBackgroundColor(std::optional<Color> backgroundColor) {
    this->backgroundColor = backgroundColor;
}
void TextStyle::setFontSize(std::optional<double> fontSize) {
    this->fontSize = fontSize;
}
void TextStyle::setFontWeight(std::optional<FontWeight> fontWeight) {
    this->fontWeight = fontWeight;
}
void TextStyle::setFontStyle(std::optional<FontStyle> fontStyle) {
    this->fontStyle = fontStyle;
}
void TextStyle::setLetterSpacing(std::optional<double> letterSpacing) {
    this->letterSpacing = letterSpacing;
}
void TextStyle::setWordSpacing(std::optional<double> wordSpacing) {
    this->wordSpacing = wordSpacing;
}
void TextStyle::setTextBaseline(std::optional<TextBaseline> textBaseline) {
    this->textBaseline = textBaseline;
}
void TextStyle::setHeight(std::optional<double> height) {
    this->height = height;
}
void TextStyle::setLeadingDistribution(
    std::optional<TextLeadingDistribution> leadingDistribution) {
    this->leadingDistribution = leadingDistribution;
}
void TextStyle::setLocale(std::optional<std::string> locale) {
    this->locale = locale;
}
void TextStyle::setFontFamily(std::optional<std::string> fontFamily) {
    this->fontFamily = fontFamily;
}
void TextStyle::setFontFamilyFallback(
    std::optional<std::vector<std::string>> fontFamilyFallback) {
    this->fontFamilyFallback = fontFamilyFallback;
}
void TextStyle::setDecoration(std::optional<TextDecoration> decoration) {
    this->decoration = decoration;
}
void TextStyle::setDecorationColor(std::optional<Color> decorationColor) {
    this->decorationColor = decorationColor;
}
void TextStyle::setDecorationStyle(
    std::optional<TextDecorationStyle> decorationStyle) {
    this->decorationStyle = decorationStyle;
}
void TextStyle::setDecorationThickness(
    std::optional<double> decorationThickness) {
    this->decorationThickness = decorationThickness;
}
void TextStyle::setDebugLabel(std::optional<std::string> debugLabel) {
    this->debugLabel = debugLabel;
}
void TextStyle::setForeground(std::optional<Paint> foreground) {
    this->foreground = foreground;
}

void TextStyle::setBackground(std::optional<Paint> background) {
    this->background = background;
}

void TextStyle::setShadows(std::optional<std::vector<Shadow>> shadows) {
    this->shadows = shadows;
}

void TextStyle::setFontFeatures(
    std::optional<std::vector<FontFeature>> fontFeatures) {
    this->fontFeatures = fontFeatures;
}

void TextStyle::setFontVariations(
    std::optional<std::vector<FontVariation>> fontVariations) {
    this->fontVariations = fontVariations;
}

void TextStyle::setPackage(std::optional<std::string> package) {
    this->package = package;
}

void TextStyle::setOverflow(std::optional<TextOverflow> overflow) {
    this->overflow = overflow;
}

TextStyle TextStyle::copyWith(
    std::optional<bool> inherit,
    std::optional<Color> color,
    std::optional<Color> backgroundColor,
    std::optional<double> fontSize,
    std::optional<FontWeight> fontWeight,
    std::optional<FontStyle> fontStyle,
    std::optional<double> letterSpacing,
    std::optional<double> wordSpacing,
    std::optional<TextBaseline> textBaseline,
    std::optional<double> height,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<Locale> locale,
    std::optional<Paint> foreground,
    std::optional<Paint> background,
    std::optional<std::vector<Shadow>> shadows,
    std::optional<std::vector<FontFeature>> fontFeatures,
    std::optional<std::vector<FontVariation>> fontVariations,
    std::optional<TextDecoration> decoration,
    std::optional<Color> decorationColor,
    std::optional<TextDecorationStyle> decorationStyle,
    std::optional<double> decorationThickness,
    std::optional<std::string> debugLabel,
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    std::optional<std::string> package,
    std::optional<TextOverflow> overflow) const {
  assert(!(color.has_value() && foreground.has_value()));
  assert(!(backgroundColor.has_value() && background.has_value()));
  std::optional<std::string> newDebugLabel;
  if (debugLabel.has_value()) {
      newDebugLabel = debugLabel;
  } else if (this->debugLabel.has_value()) {
      newDebugLabel = this->debugLabel.value() + ".copyWith";
  }
  
  return TextStyle(
    inherit.value_or(this->inherit),
    color.value_or(this->color.value_or(Color(0, 0, 0, 0))),
    backgroundColor.value_or(this->backgroundColor.value_or(Color(0, 0, 0, 0))),
    fontSize.value_or(this->fontSize.value_or(12.0)),
    fontWeight.value_or(this->fontWeight.value_or(FontWeight::w400)),
    fontStyle.value_or(this->fontStyle.value_or(FontStyle::normal)),
    letterSpacing.value_or(this->letterSpacing.value_or(0.0)),
    wordSpacing.value_or(this->wordSpacing.value_or(0.0)),
    textBaseline.value_or(this->textBaseline.value_or(TextBaseline::alphabetic)),
    height.value_or(this->height.value_or(1.0)),
    leadingDistribution.value_or(this->leadingDistribution.value_or(TextLeadingDistribution::proportional)),
    locale.value_or(this->locale.value_or(Locale("en", std::nullopt))),
    foreground.value_or(this->foreground.value_or(Paint())),
    background.value_or(this->background.value_or(Paint())),
    shadows.value_or(this->shadows.value_or(std::vector<Shadow>{})),
    fontFeatures.value_or(this->fontFeatures.value_or(std::vector<FontFeature>())),
    fontVariations.value_or(this->fontVariations.value_or(std::vector<FontVariation>())),
    decoration.value_or(this->decoration.value_or(TextDecoration(TextDecoration::none))),
    decorationColor.value_or(this->decorationColor.value_or(Color(0, 0, 0, 0))),
    decorationStyle.value_or(this->decorationStyle.value_or(TextDecorationStyle::solid)),
    decorationThickness.value_or(this->decorationThickness.value_or(1.0)),
    debugLabel.value_or(this->debugLabel.value_or("")),
    fontFamily.value_or(this->fontFamily.value_or("")),
    fontFamilyFallback.value_or(this->fontFamilyFallback.value_or(std::vector<std::string>())),
    package.value_or(this->package.value_or("")),
    overflow.value_or(this->overflow.value_or(TextOverflow::clip))
);


}

} // namespace keels