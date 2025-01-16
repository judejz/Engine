#include "text_theme.h"

// Implementation of TextStyle class
TextStyle::TextStyle(
    const std::string& fontFamily,
    double fontSize,
    double letterSpacing,
    const Color& color,
    const std::optional<Color>& backgroundColor,
    const std::optional<Color>& decorationColor
) : fontFamily(fontFamily),
    fontSize(fontSize),
    letterSpacing(letterSpacing),
    color(color),
    backgroundColor(backgroundColor),
    decorationColor(decorationColor) {}

TextStyle::TextStyle(const TextStyle& other)
    : fontFamily(other.fontFamily),
      fontSize(other.fontSize),
      letterSpacing(other.letterSpacing),
      color(other.color),
      backgroundColor(other.backgroundColor),
      decorationColor(other.decorationColor) {}

TextStyle TextStyle::copyWith(
    const std::optional<Color>& color,
    const std::optional<Color>& backgroundColor,
    const std::optional<Color>& decorationColor
) const {
    return TextStyle(
        fontFamily,
        fontSize,
        letterSpacing,
        color.has_value() ? color.value() : this->color,
        backgroundColor.has_value() ? backgroundColor : this->backgroundColor,
        decorationColor.has_value() ? decorationColor : this->decorationColor
    );
}

std::string TextStyle::getFontFamily() const {
    return fontFamily;
}

double TextStyle::getFontSize() const {
    return fontSize;
}

double TextStyle::getLetterSpacing() const {
    return letterSpacing;
}

Color TextStyle::getColor() const {
    return color;
}

std::optional<Color> TextStyle::getBackgroundColor() const {
    return backgroundColor;
}

std::optional<Color> TextStyle::getDecorationColor() const {
    return decorationColor;
}

bool TextStyle::operator==(const TextStyle& other) const {
    return fontFamily == other.fontFamily &&
           fontSize == other.fontSize &&
           letterSpacing == other.letterSpacing &&
           color == other.color &&
           backgroundColor == other.backgroundColor &&
           decorationColor == other.decorationColor;
}

bool TextStyle::operator!=(const TextStyle& other) const {
    return !(*this == other);
}

// Implementation of _TextThemeDefaultsBuilder class
_TextThemeDefaultsBuilder::_TextThemeDefaultsBuilder(const Color& labelColor, const Color& inactiveGrayColor)
    : labelColor(labelColor), inactiveGrayColor(inactiveGrayColor) {}

TextStyle _TextThemeDefaultsBuilder::getTextStyle() const {
    return TextStyle("CupertinoSystemText", 17.0, -0.41, labelColor);
}

TextStyle _TextThemeDefaultsBuilder::getTabLabelTextStyle() const {
    return TextStyle("CupertinoSystemText", 10.0, -0.24, inactiveGrayColor);
}

TextStyle _TextThemeDefaultsBuilder::getNavTitleTextStyle() const {
    return TextStyle("CupertinoSystemText", 17.0, -0.41, labelColor);
}

TextStyle _TextThemeDefaultsBuilder::getNavLargeTitleTextStyle() const {
    return TextStyle("CupertinoSystemDisplay", 34.0, 0.38, labelColor);
}

TextStyle _TextThemeDefaultsBuilder::getPickerTextStyle() const {
    return TextStyle("CupertinoSystemDisplay", 21.0, -0.6, labelColor);
}

TextStyle _TextThemeDefaultsBuilder::getDateTimePickerTextStyle() const {
    return TextStyle("CupertinoSystemDisplay", 21.0, 0.4, labelColor);
}

TextStyle _TextThemeDefaultsBuilder::getActionTextStyle(const std::optional<Color>& primaryColor) const {
    return TextStyle("CupertinoSystemText", 17.0, -0.41, primaryColor.value_or(Color(0xFF007AFF)));
}

TextStyle _TextThemeDefaultsBuilder::getNavActionTextStyle(const std::optional<Color>& primaryColor) const {
    return getActionTextStyle(primaryColor);
}

_TextThemeDefaultsBuilder _TextThemeDefaultsBuilder::resolveFrom(const BuildContext& context) const {
    Color resolvedLabelColor = CupertinoDynamicColor::resolve(labelColor, context);
    Color resolvedInactiveGray = CupertinoDynamicColor::resolve(inactiveGrayColor, context);
    return _TextThemeDefaultsBuilder(resolvedLabelColor, resolvedInactiveGray);
}

bool _TextThemeDefaultsBuilder::operator==(const _TextThemeDefaultsBuilder& other) const {
    return labelColor == other.labelColor && inactiveGrayColor == other.inactiveGrayColor;
}

bool _TextThemeDefaultsBuilder::operator!=(const _TextThemeDefaultsBuilder& other) const {
    return !(*this == other);
}

// Implementation of CupertinoTextThemeData class
CupertinoTextThemeData::CupertinoTextThemeData(
    const std::optional<Color>& primaryColor,
    const std::optional<TextStyle>& textStyle,
    const std::optional<TextStyle>& actionTextStyle,
    const std::optional<TextStyle>& tabLabelTextStyle,
    const std::optional<TextStyle>& navTitleTextStyle,
    const std::optional<TextStyle>& navLargeTitleTextStyle,
    const std::optional<TextStyle>& navActionTextStyle,
    const std::optional<TextStyle>& pickerTextStyle,
    const std::optional<TextStyle>& dateTimePickerTextStyle
) : defaults(Color(0xFF000000), Color(0xFF999999)),
    primaryColor(primaryColor),
    textStyle(textStyle),
    actionTextStyle(actionTextStyle),
    tabLabelTextStyle(tabLabelTextStyle),
    navTitleTextStyle(navTitleTextStyle),
    navLargeTitleTextStyle(navLargeTitleTextStyle),
    navActionTextStyle(navActionTextStyle),
    pickerTextStyle(pickerTextStyle),
    dateTimePickerTextStyle(dateTimePickerTextStyle) {}

TextStyle CupertinoTextThemeData::getTextStyle() const {
    return textStyle.value_or(defaults.getTextStyle());
}

TextStyle CupertinoTextThemeData::getActionTextStyle() const {
    return actionTextStyle.value_or(defaults.getActionTextStyle(primaryColor));
}

TextStyle CupertinoTextThemeData::getTabLabelTextStyle() const {
    return tabLabelTextStyle.value_or(defaults.getTabLabelTextStyle());
}

TextStyle CupertinoTextThemeData::getNavTitleTextStyle() const {
    return navTitleTextStyle.value_or(defaults.getNavTitleTextStyle());
}

TextStyle CupertinoTextThemeData::getNavLargeTitleTextStyle() const {
    return navLargeTitleTextStyle.value_or(defaults.getNavLargeTitleTextStyle());
}

TextStyle CupertinoTextThemeData::getNavActionTextStyle() const {
    return navActionTextStyle.value_or(defaults.getNavActionTextStyle(primaryColor));
}

TextStyle CupertinoTextThemeData::getPickerTextStyle() const {
    return pickerTextStyle.value_or(defaults.getPickerTextStyle());
}

TextStyle CupertinoTextThemeData::getDateTimePickerTextStyle() const {
    return dateTimePickerTextStyle.value_or(defaults.getDateTimePickerTextStyle());
}

CupertinoTextThemeData CupertinoTextThemeData::resolveFrom(const BuildContext& context) const {
    return CupertinoTextThemeData(
        primaryColor.has_value() ? CupertinoDynamicColor::maybeResolve(primaryColor.value(), context) : std::nullopt,
        textStyle.has_value() ? textStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(textStyle->getColor(), context),
            textStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(textStyle->getBackgroundColor().value(), context) : std::nullopt,
            textStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(textStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getTextStyle(),
        actionTextStyle.has_value() ? actionTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(actionTextStyle->getColor(), context),
            actionTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(actionTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            actionTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(actionTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getActionTextStyle(primaryColor),
        tabLabelTextStyle.has_value() ? tabLabelTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(tabLabelTextStyle->getColor(), context),
            tabLabelTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(tabLabelTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            tabLabelTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(tabLabelTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getTabLabelTextStyle(),
        navTitleTextStyle.has_value() ? navTitleTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(navTitleTextStyle->getColor(), context),
            navTitleTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(navTitleTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            navTitleTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(navTitleTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getNavTitleTextStyle(),
        navLargeTitleTextStyle.has_value() ? navLargeTitleTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(navLargeTitleTextStyle->getColor(), context),
            navLargeTitleTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(navLargeTitleTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            navLargeTitleTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(navLargeTitleTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getNavLargeTitleTextStyle(),
        navActionTextStyle.has_value() ? navActionTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(navActionTextStyle->getColor(), context),
            navActionTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(navActionTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            navActionTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(navActionTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getNavActionTextStyle(primaryColor),
        pickerTextStyle.has_value() ? pickerTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(pickerTextStyle->getColor(), context),
            pickerTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(pickerTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            pickerTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(pickerTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getPickerTextStyle(),
        dateTimePickerTextStyle.has_value() ? dateTimePickerTextStyle->copyWith(
            CupertinoDynamicColor::maybeResolve(dateTimePickerTextStyle->getColor(), context),
            dateTimePickerTextStyle->getBackgroundColor().has_value() ? CupertinoDynamicColor::maybeResolve(dateTimePickerTextStyle->getBackgroundColor().value(), context) : std::nullopt,
            dateTimePickerTextStyle->getDecorationColor().has_value() ? CupertinoDynamicColor::maybeResolve(dateTimePickerTextStyle->getDecorationColor().value(), context) : std::nullopt
        ) : defaults.getDateTimePickerTextStyle()
    );
}

CupertinoTextThemeData CupertinoTextThemeData::copyWith(
    const std::optional<Color>& primaryColor,
    const std::optional<TextStyle>& textStyle,
    const std::optional<TextStyle>& actionTextStyle,
    const std::optional<TextStyle>& tabLabelTextStyle,
    const std::optional<TextStyle>& navTitleTextStyle,
    const std::optional<TextStyle>& navLargeTitleTextStyle,
    const std::optional<TextStyle>& navActionTextStyle,
    const std::optional<TextStyle>& pickerTextStyle,
    const std::optional<TextStyle>& dateTimePickerTextStyle
) const {
     return CupertinoTextThemeData(
        primaryColor.has_value() ? primaryColor : this->primaryColor,
        textStyle.has_value() ? textStyle : this->textStyle,
        actionTextStyle.has_value() ? actionTextStyle : this->actionTextStyle,
        tabLabelTextStyle.has_value() ? tabLabelTextStyle : this->tabLabelTextStyle,
        navTitleTextStyle.has_value() ? navTitleTextStyle : this->navTitleTextStyle,
        navLargeTitleTextStyle.has_value() ? navLargeTitleTextStyle : this->navLargeTitleTextStyle,
        navActionTextStyle.has_value() ? navActionTextStyle : this->navActionTextStyle,
        pickerTextStyle.has_value() ? pickerTextStyle : this->pickerTextStyle,
        dateTimePickerTextStyle.has_value() ? dateTimePickerTextStyle : this->dateTimePickerTextStyle
    );
}

bool CupertinoTextThemeData::operator==(const CupertinoTextThemeData& other) const {
    return defaults == other.defaults &&
           primaryColor == other.primaryColor &&
           textStyle == other.textStyle &&
           actionTextStyle == other.actionTextStyle &&
           tabLabelTextStyle == other.tabLabelTextStyle &&
           navTitleTextStyle == other.navTitleTextStyle &&
           navLargeTitleTextStyle == other.navLargeTitleTextStyle &&
           navActionTextStyle == other.navActionTextStyle &&
           pickerTextStyle == other.pickerTextStyle &&
           dateTimePickerTextStyle == other.dateTimePickerTextStyle;
}

bool CupertinoTextThemeData::operator!=(const CupertinoTextThemeData& other) const {
    return !(*this == other);
}