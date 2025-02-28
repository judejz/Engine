#include "text_style.h"
#include <algorithm>
namespace keels {
TextStyle::TextStyle(bool inherit,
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
                     std::optional<std::vector<UIShadow>> shadows,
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
                     std::optional<TextOverflow> overflow)
    : inherit(inherit),
      color(color),
      backgroundColor(backgroundColor),
      fontSize(fontSize),
      fontWeight(fontWeight),
      fontStyle(fontStyle),
      letterSpacing(letterSpacing),
      wordSpacing(wordSpacing),
      textBaseline(textBaseline),
      height(height),
      leadingDistribution(leadingDistribution),
      locale(locale),
      foreground(foreground),
      background(background),
      shadows(shadows),
      fontFeatures(fontFeatures),
      fontVariations(fontVariations),
      decoration(decoration),
      decorationColor(decorationColor),
      decorationStyle(decorationStyle),
      decorationThickness(decorationThickness),
      debugLabel(debugLabel),
      fontFamily(fontFamily),
      fontFamilyFallback(fontFamilyFallback),
      package(package),
      overflow(overflow) {
  if (package.has_value()) {
    this->fontFamily = "packages/" + package.value() + "/" +
                       (fontFamily.has_value() ? fontFamily.value() : "");
  } else {
    this->fontFamily = fontFamily.value_or("");
  }

  assert(!(color.has_value() && foreground.has_value()) &&
         "Font color and foreground cannot both be provided");
  assert(!(backgroundColor.has_value() && background.has_value()) &&
         "Background color and background paint cannot both be provided");
}

// Getters
bool TextStyle::getInherit() const {
  return inherit;
}
std::optional<Color> TextStyle::getColor() const {
  return color;
}
std::optional<Color> TextStyle::getBackgroundColor() const {
  return backgroundColor;
}
std::optional<double> TextStyle::getFontSize() const {
  return fontSize;
}
std::optional<FontWeight> TextStyle::getFontWeight() const {
  return fontWeight;
}
std::optional<FontStyle> TextStyle::getFontStyle() const {
  return fontStyle;
}
std::optional<double> TextStyle::getLetterSpacing() const {
  return letterSpacing;
}
std::optional<double> TextStyle::getWordSpacing() const {
  return wordSpacing;
}
std::optional<TextBaseline> TextStyle::getTextBaseline() const {
  return textBaseline;
}
std::optional<double> TextStyle::getHeight() const {
  return height;
}
std::optional<TextLeadingDistribution> TextStyle::getLeadingDistribution()
    const {
  return leadingDistribution;
}
std::optional<Locale> TextStyle::getLocale() const {
  return locale;
}
std::optional<std::string> TextStyle::getFontFamily() const {
  if (package) {
    const std::string fontFamilyPrefix = "packages/" + *package + "/";
    assert(!fontFamily || fontFamily->find(fontFamilyPrefix) == 0);
    if (fontFamily && fontFamily->find(fontFamilyPrefix) == 0) {
      return fontFamily->substr(fontFamilyPrefix.length());
    }
  }
  return fontFamily;
}
std::optional<std::vector<std::string>> TextStyle::getFontFamilyFallback()
    const {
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
std::optional<Paint> TextStyle::getForeground() const {
  return foreground;
}

std::optional<Paint> TextStyle::getBackground() const {
  return background;
}

std::optional<std::vector<UIShadow>> TextStyle::getShadows() const {
  return shadows;
}

std::optional<std::vector<FontFeature>> TextStyle::getFontFeatures() const {
  return fontFeatures;
}

std::optional<std::vector<FontVariation>> TextStyle::getFontVariations() const {
  return fontVariations;
}

std::optional<std::string> TextStyle::getPackage() const {
  return package;
}

std::optional<TextOverflow> TextStyle::getOverflow() const {
  return overflow;
}

// Setters
void TextStyle::setInherit(bool inheritFlag) {
  this->inherit = inheritFlag;
}

void TextStyle::setColor(std::optional<Color> colorValue) {
  this->color = colorValue;
}

void TextStyle::setBackgroundColor(std::optional<Color> backgroundColorValue) {
  this->backgroundColor = backgroundColorValue;
}

void TextStyle::setFontSize(std::optional<double> fontSizeValue) {
  this->fontSize = fontSizeValue;
}

void TextStyle::setFontWeight(std::optional<FontWeight> fontWeightValue) {
  this->fontWeight = fontWeightValue;
}

void TextStyle::setFontStyle(std::optional<FontStyle> fontStyleValue) {
  this->fontStyle = fontStyleValue;
}

void TextStyle::setLetterSpacing(std::optional<double> letterSpacingValue) {
  this->letterSpacing = letterSpacingValue;
}

void TextStyle::setWordSpacing(std::optional<double> wordSpacingValue) {
  this->wordSpacing = wordSpacingValue;
}

void TextStyle::setTextBaseline(std::optional<TextBaseline> textBaselineValue) {
  this->textBaseline = textBaselineValue;
}

void TextStyle::setHeight(std::optional<double> heightValue) {
  this->height = heightValue;
}

void TextStyle::setLeadingDistribution(
    std::optional<TextLeadingDistribution> leadingDistributionValue) {
  this->leadingDistribution = leadingDistributionValue;
}

void TextStyle::setLocale(std::optional<Locale> localeValue) {
  this->locale = localeValue;
}

void TextStyle::setFontFamily(std::optional<std::string> fontFamilyValue) {
  this->fontFamily = fontFamilyValue;
}

void TextStyle::setFontFamilyFallback(
    std::optional<std::vector<std::string>> fontFamilyFallbackValue) {
  this->fontFamilyFallback = fontFamilyFallbackValue;
}

void TextStyle::setDecoration(std::optional<TextDecoration> decorationValue) {
  this->decoration = decorationValue;
}

void TextStyle::setDecorationColor(std::optional<Color> decorationColorValue) {
  this->decorationColor = decorationColorValue;
}

void TextStyle::setDecorationStyle(
    std::optional<TextDecorationStyle> decorationStyleValue) {
  this->decorationStyle = decorationStyleValue;
}

void TextStyle::setDecorationThickness(
    std::optional<double> decorationThicknessValue) {
  this->decorationThickness = decorationThicknessValue;
}

void TextStyle::setDebugLabel(std::optional<std::string> debugLabelValue) {
  this->debugLabel = debugLabelValue;
}

void TextStyle::setForeground(std::optional<Paint> foregroundValue) {
  this->foreground = foregroundValue;
}

void TextStyle::setBackground(std::optional<Paint> backgroundValue) {
  this->background = backgroundValue;
}

void TextStyle::setShadows(std::optional<std::vector<UIShadow>> shadowsValue) {
  this->shadows = shadowsValue;
}

void TextStyle::setFontFeatures(
    std::optional<std::vector<FontFeature>> fontFeaturesValue) {
  this->fontFeatures = fontFeaturesValue;
}

void TextStyle::setFontVariations(
    std::optional<std::vector<FontVariation>> fontVariationsValue) {
  this->fontVariations = fontVariationsValue;
}

void TextStyle::setPackage(std::optional<std::string> packageValue) {
  this->package = packageValue;
}

void TextStyle::setOverflow(std::optional<TextOverflow> overflowValue) {
  this->overflow = overflowValue;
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
    std::optional<std::vector<UIShadow>> shadows,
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
      backgroundColor.value_or(
          this->backgroundColor.value_or(Color(0, 0, 0, 0))),
      fontSize.value_or(this->fontSize.value_or(12.0)),
      fontWeight.value_or(this->fontWeight.value_or(FontWeight::w400)),
      fontStyle.value_or(this->fontStyle.value_or(FontStyle::NORMAL)),
      letterSpacing.value_or(this->letterSpacing.value_or(0.0)),
      wordSpacing.value_or(this->wordSpacing.value_or(0.0)),
      textBaseline.value_or(
          this->textBaseline.value_or(TextBaseline::ALPHABETIC)),
      height.value_or(this->height.value_or(1.0)),
      leadingDistribution.value_or(this->leadingDistribution.value_or(
          TextLeadingDistribution::PROPORTIONAL)),
      locale.value_or(this->locale.value_or(Locale("en", std::nullopt))),
      foreground.value_or(this->foreground.value_or(Paint())),
      background.value_or(this->background.value_or(Paint())),
      shadows.value_or(this->shadows.value_or(std::vector<UIShadow>{})),
      fontFeatures.value_or(
          this->fontFeatures.value_or(std::vector<FontFeature>())),
      fontVariations.value_or(
          this->fontVariations.value_or(std::vector<FontVariation>())),
      decoration.value_or(
          this->decoration.value_or(TextDecoration(TextDecoration::none))),
      decorationColor.value_or(
          this->decorationColor.value_or(Color(0, 0, 0, 0))),
      decorationStyle.value_or(
          this->decorationStyle.value_or(TextDecorationStyle::SOLID)),
      decorationThickness.value_or(this->decorationThickness.value_or(1.0)),
      debugLabel.value_or(this->debugLabel.value_or("")),
      fontFamily.value_or(this->fontFamily.value_or("")),
      fontFamilyFallback.value_or(
          this->fontFamilyFallback.value_or(std::vector<std::string>())),
      package.value_or(this->package.value_or("")),
      overflow.value_or(this->overflow.value_or(TextOverflow::CLIP)));
}

TextStyle TextStyle::apply(
    std::optional<Color> color,
    std::optional<Color> backgroundColor,
    std::optional<TextDecoration> decoration,
    std::optional<Color> decorationColor,
    std::optional<TextDecorationStyle> decorationStyle,
    double decorationThicknessFactor,
    double decorationThicknessDelta,
    std::optional<std::string> fontFamily,
    std::optional<std::vector<std::string>> fontFamilyFallback,
    double fontSizeFactor,
    double fontSizeDelta,
    int64_t fontWeightDelta,
    std::optional<FontStyle> fontStyle,
    double letterSpacingFactor,
    double letterSpacingDelta,
    double wordSpacingFactor,
    double wordSpacingDelta,
    double heightFactor,
    double heightDelta,
    std::optional<TextBaseline> textBaseline,
    std::optional<TextLeadingDistribution> leadingDistribution,
    std::optional<Locale> locale,
    std::optional<std::vector<UIShadow>> shadows,
    std::optional<std::vector<FontFeature>> fontFeatures,
    std::optional<std::vector<FontVariation>> fontVariations,
    std::optional<std::string> package,
    std::optional<TextOverflow> overflow) const {
  assert(!(fontSize && (fontSizeFactor != 1.0 || fontSizeDelta != 0.0)) &&
         "FontSize is already set, cannot apply factor or delta.");
  assert(!(fontWeight && fontWeightDelta != 0) &&
         "FontWeight is already set, cannot apply delta.");
  assert(!(letterSpacing &&
           (letterSpacingFactor != 1.0 || letterSpacingDelta != 0.0)) &&
         "LetterSpacing is already set, cannot apply factor or delta.");
  assert(
      !(wordSpacing && (wordSpacingFactor != 1.0 || wordSpacingDelta != 0.0)) &&
      "WordSpacing is already set, cannot apply factor or delta.");
  assert(!(decorationThickness && (decorationThicknessFactor != 1.0 ||
                                   decorationThicknessDelta != 0.0)) &&
         "DecorationThickness is already set, cannot apply factor or delta.");

  std::optional<std::string> modifiedDebugLabel;
  if (debugLabel) {
    modifiedDebugLabel = *debugLabel + ".apply";
  }

  return TextStyle(
      inherit, foreground ? std::nullopt : (color ? color : this->color),
      background ? std::nullopt
                 : (backgroundColor ? backgroundColor : this->backgroundColor),
      fontSize ? std::nullopt
               : std::optional<double>(
                     fontSizeFactor * (this->fontSize ? *this->fontSize : 1.0) +
                     fontSizeDelta),
      !fontWeight.has_value() ? std::nullopt
                 : std::make_optional<FontWeight>(FontWeight::values[std::clamp<int64_t>(fontWeight.value().getIndex() + fontWeightDelta, 0, static_cast<int64_t>(FontWeight::values.size() - 1))]),
      fontStyle ? fontStyle : this->fontStyle,
      letterSpacing
          ? std::nullopt
          : std::optional<double>(
                letterSpacingFactor *
                    (this->letterSpacing ? *this->letterSpacing : 0.0) +
                letterSpacingDelta),
      wordSpacing ? std::nullopt
                  : std::optional<double>(
                        wordSpacingFactor *
                            (this->wordSpacing ? *this->wordSpacing : 0.0) +
                        wordSpacingDelta),
      textBaseline ? textBaseline : this->textBaseline,
      height ? std::nullopt
             : std::optional<double>(heightFactor *
                                         (this->height ? *this->height : 1.0) +
                                     heightDelta),
      leadingDistribution ? leadingDistribution : this->leadingDistribution,
      locale ? locale : this->locale, foreground, background,
      shadows ? shadows : this->shadows,
      fontFeatures ? fontFeatures : this->fontFeatures,
      fontVariations ? fontVariations : this->fontVariations,
      decoration ? decoration : this->decoration,
      decorationColor ? decorationColor : this->decorationColor,
      decorationStyle ? decorationStyle : this->decorationStyle,
      decorationThickness
          ? std::nullopt
          : std::optional<double>(decorationThicknessFactor *
                                      (this->decorationThickness
                                           ? *this->decorationThickness
                                           : 1.0) +
                                  decorationThicknessDelta),
      modifiedDebugLabel ? *modifiedDebugLabel : "",
      fontFamily ? fontFamily : this->fontFamily,
      fontFamilyFallback ? fontFamilyFallback : this->fontFamilyFallback,
      package ? package : this->package, overflow ? overflow : this->overflow);
}

TextStyle TextStyle::merge(const std::optional<TextStyle>& other) const {
  if (!other) {
    return *this;
  }
  if (!other->inherit) {
    return *other;
  }

  std::optional<std::string> mergedDebugLabel;
  assert([&]() {
    if (other->debugLabel || debugLabel) {
      mergedDebugLabel =
          (debugLabel ? *debugLabel : "_kDefaultDebugLabel") + ".merge(" +
          (other->debugLabel ? *other->debugLabel : "_kDefaultDebugLabel") +
          ")";
    }
    return true;
  }());

  return copyWith(
      std::optional<bool>(true), other->color, other->backgroundColor,
      other->fontSize, other->fontWeight, other->fontStyle,
      other->letterSpacing, other->wordSpacing, other->textBaseline,
      other->height, other->leadingDistribution, other->locale,
      other->foreground, other->background, other->shadows, other->fontFeatures,
      other->fontVariations, other->decoration, other->decorationColor,
      other->decorationStyle, other->decorationThickness, mergedDebugLabel,
      other->fontFamily, other->fontFamilyFallback, other->package,
      other->overflow);
}

static std::optional<std::vector<FontVariation>> lerpFontVariations(
    const std::optional<std::vector<FontVariation>>& a,
    const std::optional<std::vector<FontVariation>>& b,
    double t) {
  if (t == 0.0) {
    return a;
  }
  if (t == 1.0) {
    return b;
  }
  if (!a || a->empty() || !b || b->empty()) {
    // If one side is empty, that means anything on the other side will use the
    // null-to-something lerp, which is to say, a step function at t=0.5.
    return t < 0.5 ? a : b;
  }

  assert(!a->empty() && !b->empty());
  std::vector<FontVariation> result;

  // First, try the efficient O(N) solution in the event that the lists are
  // compatible.
  int index = 0;
  const int minLength = a->size() < b->size() ? a->size() : b->size();
  // for (; index < minLength; index += 1) {
  //   if (a->at(index).axis != b->at(index).axis) {
  //     // The lists aren't compatible.
  //     break;
  //   }
  //   result.push_back(
  //       FontVariation::lerp(a->at(index), b->at(index), t).value());
  // }
  const int maxLength = a->size() > b->size() ? a->size() : b->size();
  if (index < maxLength) {
    // If we get here, we have found some case where we cannot use the efficient
    // approach.

    // std::unordered_set<std::string> axes;
    // std::unordered_map<std::string, FontVariation> aVariations;
    // for (int indexA = index; indexA < a->size(); indexA += 1) {
    //   aVariations[a->at(indexA).axis] = a->at(indexA);
    //   axes.insert(a->at(indexA).axis);
    // }
    // std::unordered_map<std::string, FontVariation> bVariations;
    // for (int indexB = index; indexB < b->size(); indexB += 1) {
    //   bVariations[b->at(indexB).axis] = b->at(indexB);
    //   axes.insert(b->at(indexB).axis);
    // }
    // for (const std::string& axis : axes) {
    //   auto aIter = aVariations.find(axis);
    //   auto bIter = bVariations.find(axis);

    //   std::optional<FontVariation> variation;
    //   if (aIter != aVariations.end() && bIter != bVariations.end()) {
    //     variation = FontVariation::lerp(aIter->second, bIter->second, t);
    //   } else if (aIter != aVariations.end()) {
    //     variation =
    //         aIter->second;  // Assuming step function for null-to-something
    //   } else if (bIter != bVariations.end()) {
    //     variation =
    //         bIter->second;  // Assuming step function for null-to-something
    //   }

    //   if (variation) {
    //     result.push_back(variation.value());
    //   }
    // }
  }
  // Return the result vector wrapped in optional
  return result;
}

std::optional<TextStyle> TextStyle::lerp(const std::optional<TextStyle>& a,
                                         const std::optional<TextStyle>& b,
                                         double t) {
  if (a == b) {
    return a;
  }

  std::string lerpDebugLabel =
      "lerp(" + (a ? a->debugLabel.value_or("default") : "default") + " ⎯" +
      std::to_string(t) + "→ " +
      (b ? b->debugLabel.value_or("default") : "default") + ")";

  if (!a) {
    assert(b.has_value());
    return TextStyle{
        b->inherit,
        (b->color.has_value() ? Color::lerp(nullptr, &b->color.value(), t)
                              : std::nullopt),
        (b->backgroundColor.has_value()
             ? Color::lerp(nullptr, &b->backgroundColor.value(), t)
             : std::nullopt),
        (t < 0.5 ? std::nullopt : b->fontSize),
        FontWeight::lerp(nullptr, &b->fontWeight.value(), t),
        (t < 0.5 ? std::nullopt : b->fontStyle),
        (t < 0.5 ? std::nullopt : b->letterSpacing),
        (t < 0.5 ? std::nullopt : b->wordSpacing),
        (t < 0.5 ? std::nullopt : b->textBaseline),
        (t < 0.5 ? std::nullopt : b->height),
        (t < 0.5 ? std::nullopt : b->leadingDistribution),
        (t < 0.5 ? std::nullopt : b->locale),
        (t < 0.5 ? std::nullopt : b->foreground),
        (t < 0.5 ? std::nullopt : b->background),
        (t < 0.5 ? std::nullopt : b->shadows),
        (t < 0.5 ? std::nullopt : b->fontFeatures),
        lerpFontVariations(std::nullopt, b->fontVariations, t),
        (t < 0.5 ? std::nullopt : b->decoration),
        (b->decorationColor.has_value()
             ? Color::lerp(nullptr, &b->decorationColor.value(), t)
             : std::nullopt),
        (t < 0.5 ? std::nullopt : b->decorationStyle),
        (t < 0.5 ? std::nullopt : b->decorationThickness),
        lerpDebugLabel,
        (t < 0.5 ? std::nullopt : b->fontFamily),
        (t < 0.5 ? std::nullopt : b->fontFamilyFallback),
        (t < 0.5 ? std::nullopt : b->package),
        (t < 0.5 ? std::nullopt : b->overflow)};
  }
  if (!b) {
    assert(a.has_value());
    return TextStyle{
        a->inherit,
        (a->color.has_value() ? Color::lerp(&a->color.value(), nullptr, t)
                              : std::nullopt),
        (a->backgroundColor.has_value()
             ? Color::lerp(&a->backgroundColor.value(), nullptr, t)
             : std::nullopt),
        (t < 0.5) ? a->fontSize : std::nullopt,
        FontWeight::lerp(&a->fontWeight.value(), nullptr, t),
        (t < 0.5) ? a->fontStyle : std::nullopt,
        (t < 0.5) ? a->letterSpacing : std::nullopt,
        (t < 0.5) ? a->wordSpacing : std::nullopt,
        (t < 0.5) ? a->textBaseline : std::nullopt,
        (t < 0.5) ? a->height : std::nullopt,
        (t < 0.5) ? a->leadingDistribution : std::nullopt,
        (t < 0.5) ? a->locale : std::nullopt,
        (t < 0.5) ? a->foreground : std::nullopt,
        (t < 0.5) ? a->background : std::nullopt,
        (t < 0.5) ? a->shadows : std::nullopt,
        (t < 0.5) ? a->fontFeatures : std::nullopt,
        lerpFontVariations(a->fontVariations, std::nullopt, t),
        (t < 0.5) ? a->decoration : std::nullopt,
        (a->decorationColor.has_value()
             ? Color::lerp(&a->decorationColor.value(), nullptr, t)
             : std::nullopt),
        (t < 0.5) ? a->decorationStyle : std::nullopt,
        (t < 0.5) ? a->decorationThickness : std::nullopt,
        lerpDebugLabel,
        (t < 0.5) ? a->fontFamily : std::nullopt,
        (t < 0.5) ? a->fontFamilyFallback : std::nullopt,
        (t < 0.5) ? a->package : std::nullopt,
        (t < 0.5) ? a->overflow : std::nullopt,
    };
  }

  if (a->inherit != b->inherit) {
    std::vector<std::string> nullFields;
    if (!a->foreground && !b->foreground && !a->color && !b->color) {
      nullFields.push_back("color");
    }
    if (!a->background && !b->background && !a->backgroundColor &&
        !b->backgroundColor) {
      nullFields.push_back("backgroundColor");
    }
    if (!a->fontSize && !b->fontSize) {
      nullFields.push_back("fontSize");
    }
    if (!a->letterSpacing && !b->letterSpacing) {
      nullFields.push_back("letterSpacing");
    }
    if (!a->wordSpacing && !b->wordSpacing) {
      nullFields.push_back("wordSpacing");
    }
    if (!a->height && !b->height) {
      nullFields.push_back("height");
    }
    if (!a->decorationColor && !b->decorationColor) {
      nullFields.push_back("decorationColor");
    }
    if (!a->decorationThickness && !b->decorationThickness) {
      nullFields.push_back("decorationThickness");
    }

    if (!nullFields.empty()) {
      std::string errorMessage =
          "Failed to interpolate TextStyle with different inherit "
          "values.\n"
          "The TextStyles being interpolated were: " +
          (a ? a->debugLabel.value_or("default") : "default") + " and " +
          (b ? b->debugLabel.value_or("default") : "default") +
          "\n"
          "The following fields are unspecified in both TextStyles:\n" +
          "";
      for (const auto& field : nullFields) {
        errorMessage += "\"" + field + "\", ";
      }
      errorMessage.resize(errorMessage.size() - 2);
      errorMessage +=
          "\nWhen \"inherit\" changes during the transition, these "
          "fields may "
          "observe abrupt value changes as a result, causing \"jump\"s "
          "in the "
          "transition.\n"
          "In general, TextStyle.lerp only works well when both "
          "TextStyles have "
          "the same \"inherit\" value, and specify the same fields.\n"
          "If the TextStyles were directly created by you, consider "
          "bringing "
          "them to parity to ensure a smooth transition.\n"
          "If one of the TextStyles being lerped is significantly more "
          "elaborate "
          "than the other, and has \"inherit\" set to false, it is often "
          "because "
          "it is merged with another TextStyle before being lerped. "
          "Comparing "
          "the \"debugLabel\"s of the two TextStyles may help identify "
          "if that was "
          "the case.\n"
          "For example, you may see this error message when trying to "
          "lerp "
          "between \"ThemeData()\" and \"Theme.of(context)\". This is "
          "because "
          "TextStyles from \"Theme.of(context)\" are merged with "
          "TextStyles from "
          "another theme and thus are more elaborate than the TextStyles "
          "from "
          "\"ThemeData()\" (which is reflected in their \"debugLabel\"s "
          "-- "
          "TextStyles from \"Theme.of(context)\" should have labels in "
          "the form of "
          "\"(<A TextStyle>).merge(<Another TextStyle>)\"). It is "
          "recommended to "
          "only lerp ThemeData with matching TextStyles.";

      // TODO
      // throw std::runtime_error(errorMessage);
    }
  }

  return TextStyle{
      (t < 0.5) ? a->inherit : b->inherit,
      (!a->foreground && !b->foreground && a->color.has_value() &&
       b->color.has_value())
          ? Color::lerp(&a->color.value(), &b->color.value(), t)
          : std::nullopt,
      (!a->background && !b->background && a->backgroundColor.has_value() &&
       b->backgroundColor.has_value())
          ? Color::lerp(&a->backgroundColor.value(),
                        &b->backgroundColor.value(), t)
          : std::nullopt,
      lerpDouble(a->fontSize.value_or(b->fontSize.value()),
                 b->fontSize.value_or(a->fontSize.value()), t),
      FontWeight::lerp(&a->fontWeight.value(), &b->fontWeight.value(), t),
      (t < 0.5) ? a->fontStyle : b->fontStyle,
      lerpDouble(a->letterSpacing.value_or(b->letterSpacing.value()),
                 b->letterSpacing.value_or(a->letterSpacing.value()), t),
      lerpDouble(a->wordSpacing.value_or(b->wordSpacing.value()),
                 b->wordSpacing.value_or(a->wordSpacing.value()), t),
      (t < 0.5) ? a->textBaseline : b->textBaseline,
      lerpDouble(a->height.value_or(b->height.value()),
                 b->height.value_or(a->height.value()), t),
      (t < 0.5) ? a->leadingDistribution : b->leadingDistribution,
      (t < 0.5) ? a->locale : b->locale,
      (!a->foreground && !b->foreground)
          ? (t < 0.5 ? a->foreground : b->foreground)
          : std::nullopt,
      (!a->background && !b->background)
          ? (t < 0.5 ? a->background : b->background)
          : std::nullopt,
      (t < 0.5) ? a->shadows : b->shadows,
      (t < 0.5) ? a->fontFeatures : b->fontFeatures,
      lerpFontVariations(a->fontVariations, b->fontVariations, t),
      (t < 0.5) ? a->decoration : b->decoration,
      Color::lerp(&a->decorationColor.value(), &b->decorationColor.value(), t),
      (t < 0.5) ? a->decorationStyle : b->decorationStyle,
      lerpDouble(
          a->decorationThickness.value_or(b->decorationThickness.value()),
          b->decorationThickness.value_or(a->decorationThickness.value()), t),
      lerpDebugLabel,
      (t < 0.5) ? a->fontFamily : b->fontFamily,
      (t < 0.5) ? a->fontFamilyFallback : b->fontFamilyFallback,
      (t < 0.5) ? a->package : b->package,
      (t < 0.5) ? a->overflow : b->overflow,
  };
}

template <typename T>
bool listEquals(const std::optional<std::vector<T>>& a,
                const std::optional<std::vector<T>>& b) {
  if (!a && !b)
    return true;
  if (!a || !b)
    return false;

  // Ensure both have same size and elements at each position are equal
  return a->size() == b->size() && std::equal(a->begin(), a->end(), b->begin());
}

bool TextStyle::operator==(const TextStyle& other) const {
  return (inherit == other.inherit) && (color == other.color) &&
         (backgroundColor == other.backgroundColor) &&
         (fontSize == other.fontSize) && (fontWeight == other.fontWeight) &&
         (fontStyle == other.fontStyle) &&
         (letterSpacing == other.letterSpacing) &&
         (wordSpacing == other.wordSpacing) &&
         (textBaseline == other.textBaseline) && (height == other.height) &&
         (leadingDistribution == other.leadingDistribution) &&
         (locale == other.locale) &&
         listEquals(shadows, other.shadows)
         // TODO == 方法待实现,待适配其他包的class
         // && (foreground == other.foreground)
         // && (background == other.background)
         // && listEquals(fontFeatures, other.fontFeatures)
         // && listEquals(fontVariations, other.fontVariations)
         // && (decoration == other.decoration)
         && (decorationColor == other.decorationColor) &&
         (decorationStyle == other.decorationStyle) &&
         (decorationThickness == other.decorationThickness) &&
         (fontFamily == other.fontFamily) &&
         listEquals(fontFamilyFallback, other.fontFamilyFallback) &&
         (package == other.package) && (overflow == other.overflow);
}

// UITextStyle TextStyle::getTextStyle(std::optional<double> textScaleFactor,
//                                     const TextScaler& textScaler) {
UITextStyle TextStyle::getTextStyle(std::optional<double> textScaleFactor,
                                    std::shared_ptr<TextScaler> textScaler) {
  assert((std::addressof(textScaler) == std::addressof(TextScaler::noScaling) ||
          !textScaleFactor.has_value() || textScaleFactor.value() == 1.0));
  std::optional<double> fontSize = std::nullopt;
  if (this->fontSize) {
    fontSize = (textScaler == TextScaler::noScaling)
                   ? (*this->fontSize * (*textScaleFactor))
                  //  : textScaler.scale(*this->fontSize);
                    : textScaler->scale(*this->fontSize);
  }
  std::optional<Paint> background = std::nullopt;
  if (this->background) {
    background = *this->background;
  } else if (backgroundColor) {
    Paint paint;
    paint.setColor(std::make_shared<Color>(*backgroundColor));
    background = paint;
  }
  return UITextStyle(
      color, decoration, decorationColor, decorationStyle, decorationThickness,
      fontWeight, fontStyle, textBaseline, fontFamily, fontFamilyFallback,
      fontSize, letterSpacing, wordSpacing, height, leadingDistribution, locale,
      background, foreground, shadows, fontFeatures, fontVariations);
}

ParagraphStyle TextStyle::getParagraphStyle(
    const std::optional<TextAlign>& textAlign,
    const std::optional<TextDirection>& textDirection,
    // const TextScaler& textScaler,
    std::shared_ptr<TextScaler> textScaler,
    const std::optional<std::string>& ellipsis,
    const std::optional<int64_t>& maxLines,
    const std::optional<TextHeightBehavior>& textHeightBehavior,
    const std::optional<Locale>& locale,
    const std::optional<std::string>& fontFamily,
    const std::optional<double>& fontSize,
    const std::optional<FontWeight>& fontWeight,
    const std::optional<FontStyle>& fontStyle,
    const std::optional<double>& height,
    const std::shared_ptr<StrutStyle> strutStyle
) const {
  assert(!maxLines || *maxLines > 0);

  std::optional<TextHeightBehavior> effectiveTextHeightBehavior;
  if (textHeightBehavior) {
    effectiveTextHeightBehavior = textHeightBehavior.value();
  } else if (leadingDistribution) {
    effectiveTextHeightBehavior =
        TextHeightBehavior(true, true, leadingDistribution.value());
  } else {
    effectiveTextHeightBehavior = std::nullopt;
  }

  std::optional<UIStrutStyle> scaledStrutStyle;
  // if (strutStyle) {
  //     scaledStrutStyle = UIStrutStyle{
  //         strutStyle->fontFamily,
  //         strutStyle->fontFamilyFallback,
  //         strutStyle->fontSize ?
  //         std::optional<double>{textScaler.scale(*strutStyle->fontSize)} :
  //         std::nullopt, strutStyle->height, strutStyle->leading,
  //         strutStyle->leadingDistribution,
  //         strutStyle->fontWeight,
  //         strutStyle->fontStyle,
  //         strutStyle->forceStrutHeight};
  // }

  // Scale fontSize appropriately
  // double finalFontSize = textScaler.scale(
    double finalFontSize = textScaler->scale(
      fontSize.value_or(this->fontSize.value_or(kDefaultFontSize)));

  return ParagraphStyle(
      textAlign, textDirection, maxLines,
      fontFamily.value_or(this->fontFamily.value_or("")), finalFontSize,
      height.value_or(this->height.value_or(1.0)), effectiveTextHeightBehavior,
      fontWeight.value_or(
          this->fontWeight.value_or(FontWeight(FontWeight::w100))),
      fontStyle.value_or(this->fontStyle.value_or(FontStyle{})),
      scaledStrutStyle,
      ellipsis, locale);
}

RenderComparison TextStyle::compareTo(const TextStyle& other) const {
  if (this == &other) {
    return RenderComparison::IDENTICAL;
  }

  if (inherit != other.inherit || fontFamily != other.fontFamily ||
      fontSize != other.fontSize || fontWeight != other.fontWeight ||
      fontStyle != other.fontStyle || letterSpacing != other.letterSpacing ||
      wordSpacing != other.wordSpacing || textBaseline != other.textBaseline ||
      height != other.height ||
      leadingDistribution != other.leadingDistribution ||
      // locale != other.locale ||
      // foreground != other.foreground ||
      // background != other.background ||
      !listEquals(shadows, other.shadows) ||
      // !listEquals(fontFeatures, other.fontFeatures) ||
      // !listEquals(fontVariations, other.fontVariations) ||
      !listEquals(fontFamilyFallback, other.fontFamilyFallback) ||
      overflow != other.overflow) {
    return RenderComparison::LAYOUT;
  }

  if (color != other.color || backgroundColor != other.backgroundColor ||
      // decoration != other.decoration ||
      decorationColor != other.decorationColor ||
      decorationStyle != other.decorationStyle ||
      decorationThickness != other.decorationThickness) {
    return RenderComparison::PAINT;
  }

  return RenderComparison::IDENTICAL;
}

size_t TextStyle::getHashCode() const {
  size_t fontHash = 0;
  if (decorationStyle)
    hash_combine(fontHash, *decorationStyle);
  if (decorationThickness)
    hash_combine(fontHash, *decorationThickness);
  if (fontFamily)
    hash_combine(fontHash, *fontFamily);
  if (fontFamilyFallback) {
    hash_combine(fontHash, hash_all(*fontFamilyFallback));
  }
  if (package)
    hash_combine(fontHash, *package);
  if (overflow)
    hash_combine(fontHash, *overflow);

  size_t hash = 0;
  hash_combine(hash, inherit);
  if (color)
    hash_combine(hash, *color);
  if (backgroundColor)
    hash_combine(hash, *backgroundColor);
  if (fontSize)
    hash_combine(hash, *fontSize);
  // if (fontWeight) hash_combine(hash, *fontWeight);
  if (fontStyle)
    hash_combine(hash, *fontStyle);
  if (letterSpacing)
    hash_combine(hash, *letterSpacing);
  if (wordSpacing)
    hash_combine(hash, *wordSpacing);
  if (textBaseline)
    hash_combine(hash, *textBaseline);
  if (height)
    hash_combine(hash, *height);
  if (leadingDistribution)
    hash_combine(hash, *leadingDistribution);
  if (locale)
    hash_combine(hash, *locale);
  // if (foreground) hash_combine(hash, *foreground);
  // if (background) hash_combine(hash, *background);
  // if (shadows) {
  //     hash_combine(hash, hash_all(*shadows));
  // }
  // if (fontFeatures) {
  //     hash_combine(hash, hash_all(*fontFeatures));
  // }
  // if (fontVariations) {
  //     hash_combine(hash, hash_all(*fontVariations));
  // }
  // if (decoration) hash_combine(hash, *decoration);
  if (decorationColor)
    hash_combine(hash, *decorationColor);
  hash_combine(hash, fontHash);
  return hash;
}

std::string TextStyle::toStringShort() const {
  // TODO 待适配  objectRuntimeType(this, 'TextStyle');
  return "";
}

// TODO 待适配 DiagnosticPropertiesBuilder，foundation/diagnostics.h中定义
void TextStyle::debugFillProperties(DiagnosticPropertiesBuilder& properties,
                                    const std::string &prefix) {}

}  // namespace keels