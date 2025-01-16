#ifndef CUPRTINO_THEME_H
#define CUPRTINO_THEME_H

#include <string>
#include <memory>
#include <unordered_map>
#include <vector>
#include <functional>

// 模拟颜色类
class Color {
public:
    Color(int r, int g, int b, int a = 255) : r(r), g(g), b(b), a(a) {}

    std::string toString() const {
        return "Color(" + std::to_string(r) + ", " + std::to_string(g) + ", " + std::to_string(b) + ", " + std::to_string(a) + ")";
    }

    bool operator==(const Color& other) const {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }

    bool operator!=(const Color& other) const {
        return !(*this == other);
    }

private:
    int r, g, b, a;
};

// 模拟 TextStyle 类
class TextStyle {
public:
    TextStyle(Color color = Color(0, 0, 0), int fontSize = 14) : color(color), fontSize(fontSize) {}

    std::string toString() const {
        return "TextStyle(color: " + color.toString() + ", fontSize: " + std::to_string(fontSize) + ")";
    }

    bool operator==(const TextStyle& other) const {
        return color == other.color && fontSize == other.fontSize;
    }

    bool operator!=(const TextStyle& other) const {
        return !(*this == other);
    }

private:
    Color color;
    int fontSize;
};

// 模拟 CupertinoTextThemeData 类
class CupertinoTextThemeData {
public:
    CupertinoTextThemeData(Color labelColor, Color inactiveGray, Color primaryColor)
        : labelColor(labelColor), inactiveGray(inactiveGray), primaryColor(primaryColor) {}

    TextStyle getTextStyle() const {
        return TextStyle(labelColor);
    }

    TextStyle getTabLabelTextStyle() const {
        return TextStyle(inactiveGray);
    }

    TextStyle getNavTitleTextStyle() const {
        return TextStyle(labelColor);
    }

    TextStyle getNavLargeTitleTextStyle() const {
        return TextStyle(labelColor);
    }

    TextStyle getPickerTextStyle() const {
        return TextStyle(labelColor);
    }

    TextStyle getDateTimePickerTextStyle() const {
        return TextStyle(labelColor);
    }

    bool operator==(const CupertinoTextThemeData& other) const {
        return labelColor == other.labelColor && inactiveGray == other.inactiveGray && primaryColor == other.primaryColor;
    }

    bool operator!=(const CupertinoTextThemeData& other) const {
        return !(*this == other);
    }

private:
    Color labelColor;
    Color inactiveGray;
    Color primaryColor;
};

// 模拟 CupertinoThemeData 类
class CupertinoThemeData {
public:
    CupertinoThemeData(Color primaryColor, Color primaryContrastingColor, CupertinoTextThemeData textTheme,
                       Color barBackgroundColor, Color scaffoldBackgroundColor, bool applyThemeToAll)
        : primaryColor(primaryColor), primaryContrastingColor(primaryContrastingColor), textTheme(textTheme),
          barBackgroundColor(barBackgroundColor), scaffoldBackgroundColor(scaffoldBackgroundColor),
          applyThemeToAll(applyThemeToAll) {}

    Color getPrimaryColor() const { return primaryColor; }
    Color getPrimaryContrastingColor() const { return primaryContrastingColor; }
    CupertinoTextThemeData getTextTheme() const { return textTheme; }
    Color getBarBackgroundColor() const { return barBackgroundColor; }
    Color getScaffoldBackgroundColor() const { return scaffoldBackgroundColor; }
    bool getApplyThemeToAll() const { return applyThemeToAll; }

    bool operator==(const CupertinoThemeData& other) const {
        return primaryColor == other.primaryColor &&
               primaryContrastingColor == other.primaryContrastingColor &&
               textTheme == other.textTheme &&
               barBackgroundColor == other.barBackgroundColor &&
               scaffoldBackgroundColor == other.scaffoldBackgroundColor &&
               applyThemeToAll == other.applyThemeToAll;
    }

    bool operator!=(const CupertinoThemeData& other) const {
        return !(*this == other);
    }

private:
    Color primaryColor;
    Color primaryContrastingColor;
    CupertinoTextThemeData textTheme;
    Color barBackgroundColor;
    Color scaffoldBackgroundColor;
    bool applyThemeToAll;
};

// 模拟 CupertinoTheme 类
class CupertinoTheme {
public:
    CupertinoTheme(std::shared_ptr<CupertinoThemeData> data) : data(data) {}

    std::shared_ptr<CupertinoThemeData> getData() const { return data; }

    void applyTheme() const {
        std::cout << "应用主题：" << std::endl;
        std::cout << "主颜色: " << data->getPrimaryColor().toString() << std::endl;
        std::cout << "文本样式: " << data->getTextTheme().getTextStyle().toString() << std::endl;
    }

private:
    std::shared_ptr<CupertinoThemeData> data;
};

#endif // CUPRTINO_THEME_H