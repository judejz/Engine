#ifndef CUPERTINO_TEXT_THEME_H
#define CUPERTINO_TEXT_THEME_H

#include <string>
#include <optional>
#include <memory>
#include <cstdint>
#include "colors.h"

// Define TextStyle class
class TextStyle {
public:
    TextStyle(
        const std::string& fontFamily,
        double fontSize,
        double letterSpacing,
        const Color& color,
        const std::optional<Color>& backgroundColor = std::nullopt,
        const std::optional<Color>& decorationColor = std::nullopt
    );

    // Copy constructor
    TextStyle(const TextStyle& other);

    // Copy and modify colors
    TextStyle copyWith(const std::optional<Color>& color = std::nullopt,
                       const std::optional<Color>& backgroundColor = std::nullopt,
                       const std::optional<Color>& decorationColor = std::nullopt) const;

    // Get font family
    std::string getFontFamily() const;

    // Get font size
    double getFontSize() const;

    // Get letter spacing
    double getLetterSpacing() const;

    // Get color
    Color getColor() const;

    // Get background color
    std::optional<Color> getBackgroundColor() const;

    // Get decoration color
    std::optional<Color> getDecorationColor() const;

    // Overload equality operator
    bool operator==(const TextStyle& other) const;

    // Overload inequality operator
    bool operator!=(const TextStyle& other) const;

private:
    std::string fontFamily;
    double fontSize;
    double letterSpacing;
    Color color;
    std::optional<Color> backgroundColor;
    std::optional<Color> decorationColor;
};

// Define _TextThemeDefaultsBuilder class
class _TextThemeDefaultsBuilder {
public:
    _TextThemeDefaultsBuilder(const Color& labelColor, const Color& inactiveGrayColor);

    // Get default text style
    TextStyle getTextStyle() const;

    // Get default tab label text style
    TextStyle getTabLabelTextStyle() const;

    // Get default navigation title text style
    TextStyle getNavTitleTextStyle() const;

    // Get default large title text style
    TextStyle getNavLargeTitleTextStyle() const;

    // Get default picker text style
    TextStyle getPickerTextStyle() const;

    // Get default date-time picker text style
    TextStyle getDateTimePickerTextStyle() const;

    // Get default action text style
    TextStyle getActionTextStyle(const std::optional<Color>& primaryColor) const;

    // Get default navigation action text style
    TextStyle getNavActionTextStyle(const std::optional<Color>& primaryColor) const;

    // Resolve colors
    _TextThemeDefaultsBuilder resolveFrom(const BuildContext& context) const;

    // Overload equality operator
    bool operator==(const _TextThemeDefaultsBuilder& other) const;

    // Overload inequality operator
    bool operator!=(const _TextThemeDefaultsBuilder& other) const;

private:
    Color labelColor;
    Color inactiveGrayColor;
};

// Define CupertinoTextThemeData class
class CupertinoTextThemeData {
public:
    CupertinoTextThemeData(
        const std::optional<Color>& primaryColor = std::nullopt,
        const std::optional<TextStyle>& textStyle = std::nullopt,
        const std::optional<TextStyle>& actionTextStyle = std::nullopt,
        const std::optional<TextStyle>& tabLabelTextStyle = std::nullopt,
        const std::optional<TextStyle>& navTitleTextStyle = std::nullopt,
        const std::optional<TextStyle>& navLargeTitleTextStyle = std::nullopt,
        const std::optional<TextStyle>& navActionTextStyle = std::nullopt,
        const std::optional<TextStyle>& pickerTextStyle = std::nullopt,
        const std::optional<TextStyle>& dateTimePickerTextStyle = std::nullopt
    );

    // Get text style
    TextStyle getTextStyle() const;

    // Get action text style
    TextStyle getActionTextStyle() const;

    // Get tab label text style
    TextStyle getTabLabelTextStyle() const;

    // Get navigation title text style
    TextStyle getNavTitleTextStyle() const;

    // Get large title text style
    TextStyle getNavLargeTitleTextStyle() const;

    // Get navigation action text style
    TextStyle getNavActionTextStyle() const;

    // Get picker text style
    TextStyle getPickerTextStyle() const;

    // Get date-time picker text style
    TextStyle getDateTimePickerTextStyle() const;

    // Resolve colors
    CupertinoTextThemeData resolveFrom(const BuildContext& context) const;

    // Copy and modify
    CupertinoTextThemeData copyWith(
        const std::optional<Color>& primaryColor = std::nullopt,
        const std::optional<TextStyle>& textStyle = std::nullopt,
        const std::optional<TextStyle>& actionTextStyle = std::nullopt,
        const std::optional<TextStyle>& tabLabelTextStyle = std::nullopt,
        const std::optional<TextStyle>& navTitleTextStyle = std::nullopt,
        const std::optional<TextStyle>& navLargeTitleTextStyle = std::nullopt,
        const std::optional<TextStyle>& navActionTextStyle = std::nullopt,
        const std::optional<TextStyle>& pickerTextStyle = std::nullopt,
        const std::optional<TextStyle>& dateTimePickerTextStyle = std::nullopt
    ) const;

    // Overload equality operator
    bool operator==(const CupertinoTextThemeData& other) const;

    // Overload inequality operator
    bool operator!=(const CupertinoTextThemeData& other) const;

private:
    _TextThemeDefaultsBuilder defaults;
    std::optional<Color> primaryColor;
    std::optional<TextStyle> textStyle;
    std::optional<TextStyle> actionTextStyle;
    std::optional<TextStyle> tabLabelTextStyle;
    std::optional<TextStyle> navTitleTextStyle;
    std::optional<TextStyle> navLargeTitleTextStyle;
    std::optional<TextStyle> navActionTextStyle;
    std::optional<TextStyle> pickerTextStyle;
    std::optional<TextStyle> dateTimePickerTextStyle;
};

#endif // CUPERTINO_TEXT_THEME_H