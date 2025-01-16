#ifndef THEME_H
#define THEME_H

#include <optional>
#include <string>
#include "colors.h"

struct CupertinoTextThemeData {
    std::optional<Color> labelColor;
    std::optional<Color> inactiveGray;

    CupertinoTextThemeData resolveFrom(const std::string& context) const;
};

class NoDefaultCupertinoThemeData {
public:
    NoDefaultCupertinoThemeData(
        std::optional<Brightness> brightness = std::nullopt,
        std::optional<Color> primaryColor = std::nullopt,
        std::optional<Color> primaryContrastingColor = std::nullopt,
        std::optional<CupertinoTextThemeData> textTheme = std::nullopt,
        std::optional<Color> barBackgroundColor = std::nullopt,
        std::optional<Color> scaffoldBackgroundColor = std::nullopt,
        std::optional<bool> applyThemeToAll = std::nullopt
    );

    NoDefaultCupertinoThemeData noDefault() const;
    NoDefaultCupertinoThemeData resolveFrom(const std::string& context) const;
    NoDefaultCupertinoThemeData copyWith(
        std::optional<Brightness> brightness = std::nullopt,
        std::optional<Color> primaryColor = std::nullopt,
        std::optional<Color> primaryContrastingColor = std::nullopt,
        std::optional<CupertinoTextThemeData> textTheme = std::nullopt,
        std::optional<Color> barBackgroundColor = std::nullopt,
        std::optional<Color> scaffoldBackgroundColor = std::nullopt,
        std::optional<bool> applyThemeToAll = std::nullopt
    ) const;

    // 添加 getter 方法
    std::optional<Brightness> getBrightness() const { return brightness; }
    std::optional<Color> getPrimaryColor() const { return primaryColor; }
    std::optional<Color> getPrimaryContrastingColor() const { return primaryContrastingColor; }
    std::optional<CupertinoTextThemeData> getTextTheme() const { return textTheme; }
    std::optional<Color> getBarBackgroundColor() const { return barBackgroundColor; }
    std::optional<Color> getScaffoldBackgroundColor() const { return scaffoldBackgroundColor; }
    std::optional<bool> getApplyThemeToAll() const { return applyThemeToAll; }

private:
    std::optional<Brightness> brightness;
    std::optional<Color> primaryColor;
    std::optional<Color> primaryContrastingColor;
    std::optional<CupertinoTextThemeData> textTheme;
    std::optional<Color> barBackgroundColor;
    std::optional<Color> scaffoldBackgroundColor;
    std::optional<bool> applyThemeToAll;
};

class CupertinoThemeData : public NoDefaultCupertinoThemeData {
public:
    CupertinoThemeData(
        std::optional<Brightness> brightness = std::nullopt,
        std::optional<Color> primaryColor = std::nullopt,
        std::optional<Color> primaryContrastingColor = std::nullopt,
        std::optional<CupertinoTextThemeData> textTheme = std::nullopt,
        std::optional<Color> barBackgroundColor = std::nullopt,
        std::optional<Color> scaffoldBackgroundColor = std::nullopt,
        std::optional<bool> applyThemeToAll = std::nullopt
    );

    CupertinoThemeData resolveFrom(const std::string& context) const;
    CupertinoThemeData copyWith(
        std::optional<Brightness> brightness = std::nullopt,
        std::optional<Color> primaryColor = std::nullopt,
        std::optional<Color> primaryContrastingColor = std::nullopt,
        std::optional<CupertinoTextThemeData> textTheme = std::nullopt,
        std::optional<Color> barBackgroundColor = std::nullopt,
        std::optional<Color> scaffoldBackgroundColor = std::nullopt,
        std::optional<bool> applyThemeToAll = std::nullopt
    ) const;
};

class _CupertinoTextThemeDefaults {
public:
    _CupertinoTextThemeDefaults(
        Color labelColor,
        Color inactiveGray
    );

    _CupertinoTextThemeDefaults resolveFrom(const std::string& context) const;
    CupertinoTextThemeData createDefaults(const Color& primaryColor) const;

private:
    Color labelColor;
    Color inactiveGray;
};

class _CupertinoThemeDefaults {
public:
    _CupertinoThemeDefaults(
        std::optional<Brightness> brightness,
        Color primaryColor,
        Color primaryContrastingColor,
        Color barBackgroundColor,
        Color scaffoldBackgroundColor,
        bool applyThemeToAll,
        _CupertinoTextThemeDefaults textThemeDefaults
    );

    _CupertinoThemeDefaults resolveFrom(const std::string& context, bool resolveTextTheme) const;

private:
    std::optional<Brightness> brightness;
    [[maybe_unused]] Color primaryColor;
    [[maybe_unused]] Color primaryContrastingColor;
    [[maybe_unused]] Color barBackgroundColor;
    [[maybe_unused]] Color scaffoldBackgroundColor;
    [[maybe_unused]] bool applyThemeToAll;
    _CupertinoTextThemeDefaults textThemeDefaults;
};

#endif // THEME_H