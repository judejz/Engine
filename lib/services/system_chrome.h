#ifndef SYSTEM_CHROME_H
#define SYSTEM_CHROME_H

#include <string>
#include <optional>

namespace keels {

enum class Brightness { Light, Dark };

class Color {
public:
    Color(int r = 0, int g = 0, int b = 0, int a = 255)
        : red(r), green(g), blue(b), alpha(a) {}

    int red, green, blue, alpha;
};

class SystemUiOverlayStyle {
public:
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

    bool operator==(const SystemUiOverlayStyle& other) const;

    std::optional<Color> systemNavigationBarColor;
    std::optional<Color> systemNavigationBarDividerColor;
    std::optional<Brightness> systemNavigationBarIconBrightness;
    std::optional<bool> systemNavigationBarContrastEnforced;
    std::optional<Color> statusBarColor;
    std::optional<Brightness> statusBarBrightness;
    std::optional<Brightness> statusBarIconBrightness;
    std::optional<bool> systemStatusBarContrastEnforced;
};

class SystemChrome {
public:
    static void setSystemUIOverlayStyle(const SystemUiOverlayStyle& style);

    static SystemUiOverlayStyle getLatestStyle();

private:
    static std::optional<SystemUiOverlayStyle> pendingStyle;
    static std::optional<SystemUiOverlayStyle> latestStyle;
};
}

#endif // SYSTEM_CHROME_H
