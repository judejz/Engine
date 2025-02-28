#ifndef TEXT_STYLE_H
#define TEXT_STYLE_H

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
#include "basic_types.h"
#include "box_shadow.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/text.h"
#include "gradient.h"
#include "text_painter.h"
#include "text_scaler.h"
#include "flutter/lib/services/mouse_cursor.h"
#include "flutter/lib/foundation/diagnostics.h"

namespace keels {
constexpr double kDefaultFontSize = 14.0;
class StrutStyle;
class DiagnosticPropertiesBuilder;
enum class TextOverflow;

template <typename T>
bool listEquals(const std::optional<std::vector<T>>& a,
                const std::optional<std::vector<T>>& b) ;

class TextStyle : public Diagnosticable {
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
      std::optional<TextBaseline> textBaseline = std::nullopt,
      std::optional<double> height = std::nullopt,
      std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
      std::optional<Locale> locale = std::nullopt,
      std::optional<Paint> foreground = std::nullopt,
      std::optional<Paint> background = std::nullopt,
      std::optional<std::vector<UIShadow>> shadows = std::nullopt,
      std::optional<std::vector<FontFeature>> fontFeatures =
          std::nullopt,
      std::optional<std::vector<FontVariation>> fontVariations =
          std::nullopt,
      std::optional<TextDecoration> decoration = std::nullopt,
      std::optional<Color> decorationColor = std::nullopt,
      std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
      std::optional<double> decorationThickness = std::nullopt,
      std::optional<std::string> debugLabel = std::nullopt,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
      std::optional<std::string> package = std::nullopt,
      std::optional<TextOverflow> overflow = std::nullopt
  );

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
  std::optional<Locale> getLocale() const;
  std::optional<std::string> getFontFamily() const;
  std::optional<std::vector<std::string>> getFontFamilyFallback() const;
  std::optional<TextDecoration> getDecoration() const;
  std::optional<Color> getDecorationColor() const;
  std::optional<TextDecorationStyle> getDecorationStyle() const;
  std::optional<double> getDecorationThickness() const;
  std::optional<std::string> getDebugLabel() const;
  std::optional<Paint> getForeground() const;
  std::optional<Paint> getBackground() const;
  std::optional<std::vector<UIShadow>> getShadows() const;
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
  void setLocale(std::optional<Locale> locale);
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
  void setShadows(std::optional<std::vector<UIShadow>> shadows);
  void setFontFeatures(std::optional<std::vector<FontFeature>> fontFeatures);
  void setFontVariations(
      std::optional<std::vector<FontVariation>> fontVariations);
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
      std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
      std::optional<Locale> locale = std::nullopt,
      std::optional<Paint> foreground = std::nullopt,
      std::optional<Paint> background = std::nullopt,
      std::optional<std::vector<UIShadow>> shadows = std::nullopt,
      std::optional<std::vector<FontFeature>> fontFeatures = std::nullopt,
      std::optional<std::vector<FontVariation>> fontVariations = std::nullopt,
      std::optional<TextDecoration> decoration = std::nullopt,
      std::optional<Color> decorationColor = std::nullopt,
      std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
      std::optional<double> decorationThickness = std::nullopt,
      std::optional<std::string> debugLabel = std::nullopt,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
      std::optional<std::string> package = std::nullopt,
      std::optional<TextOverflow> overflow = std::nullopt) const;

  TextStyle apply(std::optional<Color> color,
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
                  std::optional<TextOverflow> overflow) const;

  TextStyle merge(const std::optional<TextStyle>& other) const;

  bool operator==(const TextStyle& other) const;

  static std::optional<TextStyle> lerp(const std::optional<TextStyle>& a,
                                       const std::optional<TextStyle>& b,
                                       double t);

//   UITextStyle getTextStyle(
//       std::optional<double> textScaleFactor = std::nullopt,
//       const TextScaler& textScaler = TextScaler::noScaling);
  UITextStyle getTextStyle(
      std::optional<double> textScaleFactor = std::nullopt,
      std::shared_ptr<TextScaler> textScaler = TextScaler::noScaling);

  ParagraphStyle getParagraphStyle(
      const std::optional<TextAlign>& textAlign = std::nullopt,
      const std::optional<TextDirection>& textDirection = std::nullopt,
    //   const TextScaler& textScaler = TextScaler::noScaling,
      std::shared_ptr<TextScaler> textScaler = TextScaler::noScaling,
      const std::optional<std::string>& ellipsis = std::nullopt,
      const std::optional<int64_t>& maxLines = std::nullopt,
      const std::optional<TextHeightBehavior>& textHeightBehavior =
          std::nullopt,
      const std::optional<Locale>& locale = std::nullopt,
      const std::optional<std::string>& fontFamily = std::nullopt,
      const std::optional<double>& fontSize = std::nullopt,
      const std::optional<FontWeight>& fontWeight = std::nullopt,
      const std::optional<FontStyle>& fontStyle = std::nullopt,
      const std::optional<double>& height = std::nullopt,
      const std::shared_ptr<StrutStyle> strutStyle = nullptr      // TODO 待适配 strutStyle 参数
  ) const;

  RenderComparison compareTo(const TextStyle& other) const;

  size_t getHashCode() const;

  std::string toStringShort() const;

  // TODO 待适配 DiagnosticPropertiesBuilder，foundation/diagnostics.h中定义
  void debugFillProperties(DiagnosticPropertiesBuilder& properties,
                           const std::string &prefix);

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
  std::optional<Locale> locale;
  std::optional<Paint> foreground;
  std::optional<Paint> background;
  std::optional<std::vector<UIShadow>> shadows;
  std::optional<std::vector<FontFeature>> fontFeatures;
  std::optional<std::vector<FontVariation>> fontVariations;
  std::optional<TextDecoration> decoration;
  std::optional<Color> decorationColor;
  std::optional<TextDecorationStyle> decorationStyle;
  std::optional<double> decorationThickness;
  std::optional<std::string> debugLabel;
  std::optional<std::string> fontFamily;
  std::optional<std::vector<std::string>> fontFamilyFallback;
  std::optional<std::string> package;
  std::optional<TextOverflow> overflow;
};

}  // namespace keels
#endif  // TEXT_STYLE_H