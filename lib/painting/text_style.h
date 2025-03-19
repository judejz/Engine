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
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/services/mouse_cursor.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/text.h"
#include "gradient.h"
#include "strut_style.h"
#include "text_painter.h"
#include "text_scaler.h"

namespace keels {
constexpr double kDefaultFontSize = 14.0;
class StrutStyle;
class DiagnosticPropertiesBuilder;
enum class TextOverflow;

class TextStyle : public Diagnosticable {
 public:
  TextStyle(
      std::optional<bool> inherit = true,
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
      std::optional<TextOverflow> overflow = std::nullopt);

  // Getters
  std::optional<bool> getInherit() const;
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
  std::optional<std::string> _getFontFamily() const;
  std::optional<std::vector<std::string>> getFontFamilyFallback() const;
  std::optional<std::vector<std::string>> _getFontFamilyFallback() const;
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

  TextStyle apply(
      std::optional<Color> color = std::nullopt,
      std::optional<Color> backgroundColor = std::nullopt,
      std::optional<TextDecoration> decoration = std::nullopt,
      std::optional<Color> decorationColor = std::nullopt,
      std::optional<TextDecorationStyle> decorationStyle = std::nullopt,
      double decorationThicknessFactor = 1.0,
      double decorationThicknessDelta = 0.0,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
      double fontSizeFactor = 1.0,
      double fontSizeDelta = 0.0,
      int64_t fontWeightDelta = 0,
      std::optional<FontStyle> fontStyle = std::nullopt,
      double letterSpacingFactor = 1.0,
      double letterSpacingDelta = 0.0,
      double wordSpacingFactor = 1.0,
      double wordSpacingDelta = 0.0,
      double heightFactor = 1.0,
      double heightDelta = 0.0,
      std::optional<TextBaseline> textBaseline = std::nullopt,
      std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
      std::optional<Locale> locale = std::nullopt,
      std::optional<std::vector<UIShadow>> shadows = std::nullopt,
      std::optional<std::vector<FontFeature>> fontFeatures = std::nullopt,
      std::optional<std::vector<FontVariation>> fontVariations = std::nullopt,
      std::optional<std::string> package = std::nullopt,
      std::optional<TextOverflow> overflow = std::nullopt) const;

  TextStyle merge(const std::optional<TextStyle>& other) const;

  bool operator==(const TextStyle& other) const;
  bool operator!=(const TextStyle& other) const;

  static std::optional<TextStyle> lerp(const std::optional<TextStyle>& a,
                                       const std::optional<TextStyle>& b,
                                       double t);

  UITextStyle getTextStyle(
      const TextScaler& textScaler = *TextScaler::noScaling(),
      [[deprecated(
          "Use textScaler instead."
          "Use of textScaleFactor was deprecated in preparation for the "
          "upcoming nonlinear text scaling support."
          "This feature was deprecated after v3.12.0-2.0.pre.")]] double
          textScaleFactor = 1.0);

  ParagraphStyle getParagraphStyle(
      const std::optional<TextAlign>& textAlign = std::nullopt,
      TextDirection textDirection = TextDirection::UNSET,
      std::shared_ptr<TextScaler> textScaler = TextScaler::noScaling(),
      const std::optional<std::string>& ellipsis = std::nullopt,
      int64_t maxLines = -1,
      const std::optional<TextHeightBehavior>& textHeightBehavior =
          std::nullopt,
      const std::optional<Locale>& locale = std::nullopt,
      const std::optional<std::string>& fontFamily = std::nullopt,
      const std::optional<double>& fontSize = std::nullopt,
      const std::optional<FontWeight>& fontWeight = std::nullopt,
      const std::optional<FontStyle>& fontStyle = std::nullopt,
      const std::optional<double>& height = std::nullopt,
      const std::shared_ptr<StrutStyle> strutStyle =
          nullptr  // TODO 待适配 strutStyle 参数
  ) const;

  RenderComparison compareTo(const TextStyle& other) const;

  size_t getHashCode() const;

  std::string getType() override;
  std::string toStringShort() const;
  std::string toString() const;

  // TODO 待适配 DiagnosticPropertiesBuilder，foundation/diagnostics.h中定义
  // [TODO] prefix是可选参数
  void debugFillProperties(
      const std::shared_ptr<DiagnosticPropertiesBuilder>& properties) override;

 private:
  std::optional<bool> inherit;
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