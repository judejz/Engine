#ifndef SYSTEM_CHROME_H
#define SYSTEM_CHROME_H

#include <string>
#include <optional>

namespace keels {
// 模拟Color和Brightness类
enum class Brightness { Light, Dark };

class Color {
public:
    Color(int r = 0, int g = 0, int b = 0, int a = 255)
        : red(r), green(g), blue(b), alpha(a) {}

    int red, green, blue, alpha;
};

// SystemUiOverlayStyle 类
class SystemUiOverlayStyle {
public:
    // 构造函数
    SystemUiOverlayStyle(
        const std::optional<Color>& systemNavigationBarColor = std::nullopt,
        const std::optional<Color>& systemNavigationBarDividerColor = std::nullopt,
        const std::optional<Brightness>& systemNavigationBarIconBrightness = std::nullopt,
        const std::optional<bool>& systemNavigationBarContrastEnforced = std::nullopt,
        const std::optional<Color>& statusBarColor = std::nullopt,
        const std::optional<Brightness>& statusBarBrightness = std::nullopt,
        const std::optional<Brightness>& statusBarIconBrightness = std::nullopt,
        const std::optional<bool>& systemStatusBarContrastEnforced = std::nullopt
    );

    // 复制当前样式
    SystemUiOverlayStyle copyWith(
        const std::optional<Color>& systemNavigationBarColor = std::nullopt,
        const std::optional<Color>& systemNavigationBarDividerColor = std::nullopt,
        const std::optional<bool>& systemNavigationBarContrastEnforced = std::nullopt,
        const std::optional<Color>& statusBarColor = std::nullopt,
        const std::optional<Brightness>& statusBarBrightness = std::nullopt,
        const std::optional<Brightness>& statusBarIconBrightness = std::nullopt,
        const std::optional<bool>& systemStatusBarContrastEnforced = std::nullopt,
        const std::optional<Brightness>& systemNavigationBarIconBrightness = std::nullopt
    ) const;

    // 比较运算符，默认返回 false
    bool operator==(const SystemUiOverlayStyle& other) const;

    // 公有成员变量
    std::optional<Color> systemNavigationBarColor;
    std::optional<Color> systemNavigationBarDividerColor;
    std::optional<Brightness> systemNavigationBarIconBrightness;
    std::optional<bool> systemNavigationBarContrastEnforced;
    std::optional<Color> statusBarColor;
    std::optional<Brightness> statusBarBrightness;
    std::optional<Brightness> statusBarIconBrightness;
    std::optional<bool> systemStatusBarContrastEnforced;
};

// SystemChrome 类
class SystemChrome {
public:
    // 设置系统 UI 样式
    static void setSystemUIOverlayStyle(const SystemUiOverlayStyle& style);

    // 获取当前样式
    static SystemUiOverlayStyle getLatestStyle();

private:
    static std::optional<SystemUiOverlayStyle> pendingStyle;
    static std::optional<SystemUiOverlayStyle> latestStyle;
};
}

#endif // SYSTEM_CHROME_H
