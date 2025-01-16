#include "colors.h"

// 构造函数
CupertinoDynamicColor::CupertinoDynamicColor(
    const std::string& debugLabel,
    const Color& color,
    const Color& darkColor,
    const Color& highContrastColor,
    const Color& darkHighContrastColor,
    const Color& elevatedColor,
    const Color& darkElevatedColor,
    const Color& highContrastElevatedColor,
    const Color& darkHighContrastElevatedColor
) : Color(color.getValue()),  // 调用基类构造函数
    debugLabel(debugLabel),
    color(color),
    darkColor(darkColor),
    highContrastColor(highContrastColor),
    darkHighContrastColor(darkHighContrastColor),
    elevatedColor(elevatedColor),
    darkElevatedColor(darkElevatedColor),
    highContrastElevatedColor(highContrastElevatedColor),
    darkHighContrastElevatedColor(darkHighContrastElevatedColor) {}

// 解析颜色
Color CupertinoDynamicColor::resolve(const Color& color, const BuildContext& context) {
    // 这里根据上下文解析颜色
    // 例如，根据亮度和对比度选择不同的颜色
    if (context.getBrightness() == Brightness::Dark) {
        return color; // 返回暗色
    } else {
        return color; // 返回亮色
    }
}

// 解析颜色，允许返回 null
std::optional<Color> CupertinoDynamicColor::maybeResolve(const std::optional<Color>& color, const BuildContext& context) {
    if (color.has_value()) {
        return resolve(color.value(), context);
    } else {
        return std::nullopt;
    }
}

// 重载相等运算符
bool CupertinoDynamicColor::operator==(const CupertinoDynamicColor& other) const {
    return color == other.color &&
           darkColor == other.darkColor &&
           highContrastColor == other.highContrastColor &&
           darkHighContrastColor == other.darkHighContrastColor &&
           elevatedColor == other.elevatedColor &&
           darkElevatedColor == other.darkElevatedColor &&
           highContrastElevatedColor == other.highContrastElevatedColor &&
           darkHighContrastElevatedColor == other.darkHighContrastElevatedColor;
}

// 重载不等运算符
bool CupertinoDynamicColor::operator!=(const CupertinoDynamicColor& other) const {
    return !(*this == other);
}

// 获取调试标签
std::string CupertinoDynamicColor::getDebugLabel() const {
    return debugLabel;
}