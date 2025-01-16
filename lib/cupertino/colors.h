#ifndef CUPERTINO_DYNAMIC_COLOR_H
#define CUPERTINO_DYNAMIC_COLOR_H

#include <string>
#include <optional>
#include <memory>
#include <cstdint>

// 定义亮度枚举
enum class Brightness {
    Light,
    Dark
};

// 定义界面层级枚举
enum class CupertinoUserInterfaceLevel {
    Base,
    Elevated
};

class BuildContext {
public:
    BuildContext(Brightness brightness = Brightness::Light, bool highContrast = false)
        : brightness(brightness), highContrast(highContrast) {}

    Brightness getBrightness() const {
        return brightness;
    }

    bool isHighContrast() const {
        return highContrast;
    }

private:
    Brightness brightness;
    bool highContrast;
};

// 定义基础颜色类
class Color {
public:
    Color(uint32_t value) : value(value) {}

    uint32_t getValue() const {
        return value;
    }

    bool operator==(const Color& other) const {
        return value == other.value;
    }

    bool operator!=(const Color& other) const {
        return !(*this == other);
    }

protected:
    uint32_t value;
};

// CupertinoDynamicColor 类，继承自 Color
class CupertinoDynamicColor : public Color {
public:
    // 构造函数
    CupertinoDynamicColor(
        const std::string& debugLabel,
        const Color& color,
        const Color& darkColor,
        const Color& highContrastColor,
        const Color& darkHighContrastColor,
        const Color& elevatedColor,
        const Color& darkElevatedColor,
        const Color& highContrastElevatedColor,
        const Color& darkHighContrastElevatedColor
    );

    // 解析颜色
    static Color resolve(const Color& color, const BuildContext& context);

    // 解析颜色，允许返回 null
    static std::optional<Color> maybeResolve(const std::optional<Color>& color, const BuildContext& context);

    // 重载相等运算符
    bool operator==(const CupertinoDynamicColor& other) const;

    // 重载不等运算符
    bool operator!=(const CupertinoDynamicColor& other) const;

    // 获取调试标签
    std::string getDebugLabel() const;

private:
    std::string debugLabel;
    Color color;
    Color darkColor;
    Color highContrastColor;
    Color darkHighContrastColor;
    Color elevatedColor;
    Color darkElevatedColor;
    Color highContrastElevatedColor;
    Color darkHighContrastElevatedColor;
};

#endif // CUPERTINO_DYNAMIC_COLOR_H