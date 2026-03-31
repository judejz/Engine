#ifndef TNFRONTEND_RENDER_TEXTBASENODE_H
#define TNFRONTEND_RENDER_TEXTBASENODE_H

#include "arkui_wrapper/styled_string_wrapper.h"
#include "graphic_2d_wrapper/drawing_text_typography_wrapper.h"
#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
enum class TextDecorationType : uint8_t { NONE = 0, UNDERLINE = 1, LINE_THROUGH = 2, OVERLINE = 3 };

enum class TextDecorationStyle : uint8_t { SOLID = 0, DASHED = 1, DOTTED = 2, WAVY = 3 };

enum class EllipsizeMode : uint8_t { HEAD = 0, MIDDLE = 1, TAIL = 2, NONE = 3 };

struct TextDecoration {
    TextDecorationType type = TextDecorationType::NONE;
    TextDecorationStyle style = TextDecorationStyle::SOLID;
    Color color = 0;
    float amplitude = NAN;
    float length = NAN;
    float offsetY = NAN;
    float lineWidth = NAN;
};

inline bool operator==(const TextDecoration& lhs, const TextDecoration& rhs)
{
    return lhs.type == rhs.type && lhs.style == rhs.style && lhs.color == rhs.color &&
           ((std::isnan(lhs.amplitude) && std::isnan(rhs.amplitude)) || lhs.amplitude == rhs.amplitude) &&
           ((std::isnan(lhs.length) && std::isnan(rhs.length)) || lhs.length == rhs.length) &&
           ((std::isnan(lhs.offsetY) && std::isnan(rhs.offsetY)) || lhs.offsetY == rhs.offsetY) &&
           ((std::isnan(lhs.lineWidth) && std::isnan(rhs.lineWidth)) || lhs.lineWidth == rhs.lineWidth);
}

struct FontInfo {
    std::string family = "";
    FontWeight weight = FontWeight::UNSET;
};

struct TextMeasurementResult {
    float height = NAN; // PX
    float width = NAN;  // PX
    int maxLines = 0;
};

struct NodeStyle {
    Color color = 0;
    Color bgColor = 0;
    float fontSize = NAN;
    float colorAlpha = NAN;
    float lineHeight = NAN;
    float width = NAN;
    float height = NAN;
    FontWeight fontWeight = FontWeight::UNSET;
    FontStyle fontStyle = FontStyle::NORMAL;
    TextDecoration decoration;
    std::string fontFamily = "";
    bool operator==(const NodeStyle& other) const
    {
        return color == other.color && bgColor == other.bgColor && fontSize == other.fontSize &&
               colorAlpha == other.colorAlpha && lineHeight == other.lineHeight && width == other.width &&
               height == other.height && fontWeight == other.fontWeight && decoration == other.decoration &&
               fontFamily == other.fontFamily && fontStyle == other.fontStyle;
    }

    bool operator!=(const NodeStyle& other) const
    {
        return !(*this == other);
    }
};

struct Node {
    std::string name = "";
    std::string refId = "";
    std::string type = "";
    std::string text = "";
    std::string src = "";
    NodeStyle style {};
    bool operator==(const Node& other) const
    {
        return name == other.name && refId == other.refId && type == other.type && text == other.text &&
               src == other.src && style == other.style;
    }

    bool operator!=(const Node& other) const
    {
        return !(*this == other);
    }
};

// text-specific attributes and styles
struct TextAttributes : public CommonAttributes {
    bool isAutoFontSize = false;
    EllipsizeMode ellipsizeMode = EllipsizeMode::NONE;
    int maxLines = 0;
    float minFontSize = NAN;
    std::string text = "";
    std::vector<Node> nodes;
    TextDecoration decoration;
    TextStyle textStyle;

    bool operator==(const TextAttributes& attrs) const
    {
        return textStyle == attrs.textStyle && isAutoFontSize == attrs.isAutoFontSize && maxLines == attrs.maxLines &&
               ((std::isnan(minFontSize) && std::isnan(attrs.minFontSize)) || minFontSize == attrs.minFontSize) &&
               ellipsizeMode == attrs.ellipsizeMode && text == attrs.text && decoration == attrs.decoration &&
               nodes == attrs.nodes;
    }
};

class TextBaseNode : public RenderNode {
public:
    TextBaseNode(NodeID id, Keels_ArkUI_NodeHandle handle) : RenderNode(id, handle) {}
    virtual ~TextBaseNode();

    virtual void SetTextAttributes(TextAttributes& attrs, bool isFirstSet);
    void UpdateLayout(const Layout& layout) override;
    const TextMeasurementResult& MeasureText();
    std::string GetSingleTextVisibleString() const;

protected:
    void RefreshSelfOnPixelRatioChange() override;
    void UpdateGlobalFontSize();
    void InitStyledString();
    void MeasureAndSetEachTextNode(const TextAttributes& attrs);
    void LayoutTypograpyh();
    void SetTextAlign();
    void UpdateResult();

    Keels_ArkUI_StyledString* GetStyledString() const;
    OH_Drawing_Typography* GetTypography() const;
    void ReleaseObsoleteTypoResources();
    TextAttributes attrs_ {};

private:
    virtual void MeasureAndSetNodes() {}
    void InitTypographyStyle();
    Keels_Drawing_TextStyle* CreateTextStyle(const TextAttributes& attrs);
    virtual Keels_ArkUI_NodeHandle GetChildTextHandle();
    virtual void LayoutAndPaint() {}
    std::string GetTextContent() const;

    bool updatingGlobalFontSize_ = false;
    bool isMeasurementOnly_ = false;
    float globalFontSize_ = NAN;
    float availableWidth_ = 0.0;
    float availableHeight_ = 0.0;
    TextMeasurementResult result_ {};

    Keels_Drawing_TypographyStyle* typographyStyle_ = nullptr;
    Keels_ArkUI_StyledString* styledString_ = nullptr;
    Keels_Drawing_Typography* typography_ = nullptr;
    std::vector<Keels_Drawing_TypographyStyle*> obsoleteTypographyStyles_ {};
    std::vector<Keels_ArkUI_StyledString*> obsoleteStyledStrings_ {};
    std::vector<Keels_Drawing_Typography*> obsoleteTypographys_ {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_TEXTBASENODE_H
