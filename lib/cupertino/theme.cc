#include "theme.h"

CupertinoTextThemeData CupertinoTextThemeData::resolveFrom(const std::string& context) const {
    // Implement resolveFrom method
    return *this;
}

NoDefaultCupertinoThemeData::NoDefaultCupertinoThemeData(
    std::optional<Brightness> brightness,
    std::optional<Color> primaryColor,
    std::optional<Color> primaryContrastingColor,
    std::optional<CupertinoTextThemeData> textTheme,
    std::optional<Color> barBackgroundColor,
    std::optional<Color> scaffoldBackgroundColor,
    std::optional<bool> applyThemeToAll
) : brightness(brightness),
    primaryColor(primaryColor),
    primaryContrastingColor(primaryContrastingColor),
    textTheme(textTheme),
    barBackgroundColor(barBackgroundColor),
    scaffoldBackgroundColor(scaffoldBackgroundColor),
    applyThemeToAll(applyThemeToAll) {}

NoDefaultCupertinoThemeData NoDefaultCupertinoThemeData::noDefault() const {
    return *this;
}

NoDefaultCupertinoThemeData NoDefaultCupertinoThemeData::resolveFrom(const std::string& context) const {
    auto convertColor = [](const std::optional<Color>& color) -> std::optional<Color> {
        return color;
    };

    std::optional<CupertinoTextThemeData> resolvedTextTheme;
    if (textTheme) {
        resolvedTextTheme = textTheme->resolveFrom(context);
    } else {
        resolvedTextTheme = std::nullopt;
    }

    return NoDefaultCupertinoThemeData(
        brightness,
        convertColor(primaryColor),
        convertColor(primaryContrastingColor),
        resolvedTextTheme,  // Use resolvedTextTheme
        convertColor(barBackgroundColor),
        convertColor(scaffoldBackgroundColor),
        applyThemeToAll
    );
}

NoDefaultCupertinoThemeData NoDefaultCupertinoThemeData::copyWith(
    std::optional<Brightness> brightness,
    std::optional<Color> primaryColor,
    std::optional<Color> primaryContrastingColor,
    std::optional<CupertinoTextThemeData> textTheme,
    std::optional<Color> barBackgroundColor,
    std::optional<Color> scaffoldBackgroundColor,
    std::optional<bool> applyThemeToAll
) const {
    return NoDefaultCupertinoThemeData(
        brightness ? brightness : this->brightness,
        primaryColor ? primaryColor : this->primaryColor,
        primaryContrastingColor ? primaryContrastingColor : this->primaryContrastingColor,
        textTheme ? textTheme : this->textTheme,
        barBackgroundColor ? barBackgroundColor : this->barBackgroundColor,
        scaffoldBackgroundColor ? scaffoldBackgroundColor : this->scaffoldBackgroundColor,
        applyThemeToAll ? applyThemeToAll : this->applyThemeToAll
    );
}

CupertinoThemeData::CupertinoThemeData(
    std::optional<Brightness> brightness,
    std::optional<Color> primaryColor,
    std::optional<Color> primaryContrastingColor,
    std::optional<CupertinoTextThemeData> textTheme,
    std::optional<Color> barBackgroundColor,
    std::optional<Color> scaffoldBackgroundColor,
    std::optional<bool> applyThemeToAll
) : NoDefaultCupertinoThemeData(
        brightness,
        primaryColor,
        primaryContrastingColor,
        textTheme,
        barBackgroundColor,
        scaffoldBackgroundColor,
        applyThemeToAll
    ) {}

CupertinoThemeData CupertinoThemeData::resolveFrom(const std::string& context) const {
    NoDefaultCupertinoThemeData converted = NoDefaultCupertinoThemeData::resolveFrom(context);
    return CupertinoThemeData(
        converted.getBrightness(),
        converted.getPrimaryColor(),
        converted.getPrimaryContrastingColor(),
        converted.getTextTheme(),
        converted.getBarBackgroundColor(),
        converted.getScaffoldBackgroundColor(),
        converted.getApplyThemeToAll()
    );
}

CupertinoThemeData CupertinoThemeData::copyWith(
    std::optional<Brightness> brightness,
    std::optional<Color> primaryColor,
    std::optional<Color> primaryContrastingColor,
    std::optional<CupertinoTextThemeData> textTheme,
    std::optional<Color> barBackgroundColor,
    std::optional<Color> scaffoldBackgroundColor,
    std::optional<bool> applyThemeToAll
) const {
    return CupertinoThemeData(
        brightness ? brightness : getBrightness(),
        primaryColor ? primaryColor : getPrimaryColor(),
        primaryContrastingColor ? primaryContrastingColor : getPrimaryContrastingColor(),
        textTheme ? textTheme : getTextTheme(),
        barBackgroundColor ? barBackgroundColor : getBarBackgroundColor(),
        scaffoldBackgroundColor ? scaffoldBackgroundColor : getScaffoldBackgroundColor(),
        applyThemeToAll ? applyThemeToAll : getApplyThemeToAll()
    );
}

_CupertinoTextThemeDefaults::_CupertinoTextThemeDefaults(
    Color labelColor,
    Color inactiveGray
) : labelColor(labelColor), inactiveGray(inactiveGray) {}

_CupertinoTextThemeDefaults _CupertinoTextThemeDefaults::resolveFrom(const std::string& context) const {
    return *this;
}

CupertinoTextThemeData _CupertinoTextThemeDefaults::createDefaults(const Color& primaryColor) const {
    return CupertinoTextThemeData{labelColor, inactiveGray};
}

_CupertinoThemeDefaults::_CupertinoThemeDefaults(
    std::optional<Brightness> brightness,
    Color primaryColor,
    Color primaryContrastingColor,
    Color barBackgroundColor,
    Color scaffoldBackgroundColor,
    bool applyThemeToAll,
    _CupertinoTextThemeDefaults textThemeDefaults
) : brightness(brightness),
    primaryColor(primaryColor),
    primaryContrastingColor(primaryContrastingColor),
    barBackgroundColor(barBackgroundColor),
    scaffoldBackgroundColor(scaffoldBackgroundColor),
    applyThemeToAll(applyThemeToAll),
    textThemeDefaults(textThemeDefaults) {}

_CupertinoThemeDefaults _CupertinoThemeDefaults::resolveFrom(const std::string& context, bool resolveTextTheme) const {
    return *this;
}