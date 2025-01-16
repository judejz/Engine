#ifndef CUPERTINO_TEXT_THEME_H
#define CUPERTINO_TEXT_THEME_H

#include <string>
#include <optional>
#include <memory>
#include <cstdint>
#include "colors.h"

// 定义 TextStyle 类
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

    // 复制构造函数
    TextStyle(const TextStyle& other);

    // 复制并修改颜色
    TextStyle copyWith(const std::optional<Color>& color = std::nullopt,
                       const std::optional<Color>& backgroundColor = std::nullopt,
                       const std::optional<Color>& decorationColor = std::nullopt) const;

    // 获取字体族
    std::string getFontFamily() const;

    // 获取字体大小
    double getFontSize() const;

    // 获取字母间距
    double getLetterSpacing() const;

    // 获取颜色
    Color getColor() const;

    // 获取背景颜色
    std::optional<Color> getBackgroundColor() const;

    // 获取装饰颜色
    std::optional<Color> getDecorationColor() const;

    // 重载相等运算符
    bool operator==(const TextStyle& other) const;

    // 重载不等运算符
    bool operator!=(const TextStyle& other) const;

private:
    std::string fontFamily;
    double fontSize;
    double letterSpacing;
    Color color;
    std::optional<Color> backgroundColor;
    std::optional<Color> decorationColor;
};

// 定义 _TextThemeDefaultsBuilder 类
class _TextThemeDefaultsBuilder {
public:
    _TextThemeDefaultsBuilder(const Color& labelColor, const Color& inactiveGrayColor);

    // 获取默认文本样式
    TextStyle getTextStyle() const;

    // 获取默认标签文本样式
    TextStyle getTabLabelTextStyle() const;

    // 获取默认导航标题文本样式
    TextStyle getNavTitleTextStyle() const;

    // 获取默认大标题文本样式
    TextStyle getNavLargeTitleTextStyle() const;

    // 获取默认选择器文本样式
    TextStyle getPickerTextStyle() const;

    // 获取默认日期时间选择器文本样式
    TextStyle getDateTimePickerTextStyle() const;

    // 获取默认操作文本样式
    TextStyle getActionTextStyle(const std::optional<Color>& primaryColor) const;

    // 获取默认导航操作文本样式
    TextStyle getNavActionTextStyle(const std::optional<Color>& primaryColor) const;

    // 解析颜色
    _TextThemeDefaultsBuilder resolveFrom(const BuildContext& context) const;

    // 重载相等运算符
    bool operator==(const _TextThemeDefaultsBuilder& other) const;

    // 重载不等运算符
    bool operator!=(const _TextThemeDefaultsBuilder& other) const;

private:
    Color labelColor;
    Color inactiveGrayColor;
};

// 定义 CupertinoTextThemeData 类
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

    // 获取文本样式
    TextStyle getTextStyle() const;

    // 获取操作文本样式
    TextStyle getActionTextStyle() const;

    // 获取标签文本样式
    TextStyle getTabLabelTextStyle() const;

    // 获取导航标题文本样式
    TextStyle getNavTitleTextStyle() const;

    // 获取大标题文本样式
    TextStyle getNavLargeTitleTextStyle() const;

    // 获取导航操作文本样式
    TextStyle getNavActionTextStyle() const;

    // 获取选择器文本样式
    TextStyle getPickerTextStyle() const;

    // 获取日期时间选择器文本样式
    TextStyle getDateTimePickerTextStyle() const;

    // 解析颜色
    CupertinoTextThemeData resolveFrom(const BuildContext& context) const;

    // 复制并修改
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

    // 重载相等运算符
    bool operator==(const CupertinoTextThemeData& other) const;

    // 重载不等运算符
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