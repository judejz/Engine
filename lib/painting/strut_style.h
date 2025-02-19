#ifndef STRUT_STYLE_H
#define STRUT_STYLE_H

#include "basic_types.h"
#include "text_style.h"
#include <iostream>
#include <optional>
#include <string>
#include <vector>

namespace keels {

// TODO 待适配为 lib/ui/text.dart中的 class FontWeight
enum class FontWeight { w100, w200, w300, w400, w500, w600, w700, w800, w900 };

// TODO 待适配为 lib/ui/text.dart中的 enum FontStyle
enum class FontStyle { normal, italic };

// TODO 待适配为 lib/ui/text.dart中的 enum TextLeadingDistribution
enum TextLeadingDistribution { proportional, even };

// TODO 待适配为 lib/src/foundation/diagnostics.dart中的 enum FontStyle
class Diagnosticable {};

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

    static const StrutStyle disabled;

    std::optional<std::string> getFontFamilyFallback();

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
    void debugFillProperties(DiagnosticPropertiesBuilder &properties,
                           const std::string &prefix = "");

  private : 
    std::optional<std::vector<std::string>> fontFamilyFallback_;
    std::optional<std::string> package_;
};
} // namespace keels
#endif // STRUT_STYLE_H