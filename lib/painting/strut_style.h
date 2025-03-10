#ifndef STRUT_STYLE_H
#define STRUT_STYLE_H

#include "basic_types.h"
#include "text_style.h"
#include "gradient.h"
#include "basic_types.h"
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "flutter/lib/foundation/diagnostics.h"
#include "flutter/lib/services/mouse_cursor.h"

namespace keels {

class TextStyle;
class StrutStyle : public Diagnosticable {
  public:
    StrutStyle(std::optional<std::string> fontFamily = std::nullopt,
               std::optional<std::vector<std::string>> fontFamilyFallback =
                   std::nullopt,
               std::optional<double> fontSize = std::nullopt,
               std::optional<double> height = std::nullopt,
               std::optional<TextLeadingDistribution> leadingDistribution =
                   std::nullopt,
               std::optional<double> leading = std::nullopt,
               std::optional<FontWeight> fontWeight = std::nullopt,
               std::optional<FontStyle> fontStyle = std::nullopt,
               std::optional<bool> forceStrutHeight = std::nullopt,
               std::optional<std::string> debugLabel = std::nullopt,
               std::optional<std::string> package = std::nullopt);

    std::optional<std::string> fontFamily;
    std::optional<double> fontSize;
    std::optional<double> height;
    std::optional<TextLeadingDistribution> leadingDistribution;
    std::optional<double> leading;
    std::optional<FontWeight> fontWeight;
    std::optional<FontStyle> fontStyle;
    std::optional<bool> forceStrutHeight;
    std::optional<std::string> debugLabel;
    std::optional<std::vector<std::string>> fontFamilyFallback_;

    StrutStyle(const TextStyle& textStyle,
      std::optional<std::string> fontFamily = std::nullopt,
      std::optional<std::vector<std::string>> fontFamilyFallback = std::nullopt,
      std::optional<double> fontSize = std::nullopt,
      std::optional<double> height = std::nullopt,
      std::optional<TextLeadingDistribution> leadingDistribution = std::nullopt,
      std::optional<double> leading = std::nullopt,
      std::optional<FontWeight> fontWeight = std::nullopt,
      std::optional<FontStyle> fontStyle = std::nullopt,
      std::optional<bool> forceStrutHeight = std::nullopt,
      std::optional<std::string> debugLabel = std::nullopt,
      std::optional<std::string> package = std::nullopt);

    static const StrutStyle disabled;

    std::optional<std::vector<std::string>> getFontFamilyFallback();

    RenderComparison compareTo(const StrutStyle &other);

    StrutStyle inheritFromTextStyle(std::optional<TextStyle> other);

    bool operator==(const StrutStyle &other) const;
    bool operator!=(const StrutStyle &other) const;

    int64_t hashCode(const std::string &fontFamily, double fontSize,
                     int64_t fontWeight, int64_t fontStyle, double height,
                     double leading, bool forceStrutHeight);

    std::string toStringShort();

    std::string toString() const;

    // TODO 待适配 DiagnosticPropertiesBuilder，foundation/diagnostics.h中定义
    // [TODO] prefix是可选参数
    void debugFillProperties(const std::shared_ptr<DiagnosticPropertiesBuilder>&properties) override;

  private : 
    std::optional<std::string> package_;
};
} // namespace keels
#endif // STRUT_STYLE_H