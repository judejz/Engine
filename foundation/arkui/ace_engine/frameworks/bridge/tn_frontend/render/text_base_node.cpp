#include "text_base_node.h"

#include <string>

#include "api/native_node_api.h"
#include "utility/font_collector.h"

namespace OHOS::Ace::Framework::TNFrontend {
TextBaseNode::~TextBaseNode()
{
    if (typographyStyle_ != nullptr) {
        Keels_Drawing_DestroyTypographyStyle(typographyStyle_);
        typographyStyle_ = nullptr;
    }
    if (styledString_ != nullptr) {
        Keels_ArkUI_StyledString_Destroy(styledString_);
        styledString_ = nullptr;
    }
    if (typography_ != nullptr) {
        Keels_Drawing_DestroyTypography(typography_);
        typography_ = nullptr;
    }
    ReleaseObsoleteTypoResources();
}

void TextBaseNode::ReleaseObsoleteTypoResources()
{
    for (auto typoStyle : obsoleteTypographyStyles_) {
        if (typoStyle != nullptr) {
            Keels_Drawing_DestroyTypographyStyle(typoStyle);
        }
    }
    obsoleteTypographyStyles_.clear();
    for (auto styledStr : obsoleteStyledStrings_) {
        if (styledStr != nullptr) {
            Keels_ArkUI_StyledString_Destroy(styledStr);
        }
    }
    obsoleteStyledStrings_.clear();
    for (auto typo : obsoleteTypographys_) {
        if (typo != nullptr) {
            Keels_Drawing_DestroyTypography(typo);
        }
    }
    obsoleteTypographys_.clear();
}

void TextBaseNode::SetTextAttributes(TextAttributes& attrs, bool isFirstSet)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    // set default values
    if (std::isnan(attrs.textStyle.fontSize)) {
        attrs.textStyle.fontSize = DEFAULT_FONT_SIZE;
    }
    if (attrs.textStyle.fontFamily.empty()) {
        attrs.textStyle.fontFamily = DEFAULT_FONT_FAMILY;
    }
    if (attrs.textStyle.fontWeight == FontWeight::UNSET) {
        attrs.textStyle.fontWeight = FontWeight::NORMAL;
    }
    if (attrs.textStyle.lineHeight == -1) {
        attrs.textStyle.lineHeight = NAN;
    }
    if (attrs_ == attrs) {
        return;
    }
    attrs_ = std::move(attrs);
    if (!isFirstSet) {
        LayoutAndPaint();
    }
}

void TextBaseNode::UpdateLayout(const Layout& layout)
{
    if (memcmp(&GetLayout(), &layout, sizeof(Layout)) == 0) {
        // [TODO] log info, same layout
        return;
    }
    SetLayout(layout);
    availableWidth_ = layout.width - layout.paddingLeft - layout.paddingRight;
    availableHeight_ = layout.height - layout.paddingTop - layout.paddingBottom;
    LayoutAndPaint();
}

const TextMeasurementResult& TextBaseNode::MeasureText()
{
    UpdateGlobalFontSize();
    isMeasurementOnly_ = true;
    MeasureAndSetNodes();
    isMeasurementOnly_ = false;
    UpdateResult();
    return result_;
}

std::string TextBaseNode::GetTextContent() const
{
    std::string content = attrs_.text;
    for (auto i = 0; i < attrs_.nodes.size(); ++i) {
        if (attrs_.nodes[i].type == "text") {
            content += attrs_.nodes[i].text;
        }
    }

    return content;
}

std::string TextBaseNode::GetSingleTextVisibleString() const
{
    std::string content = GetTextContent();
    Keels_Drawing_Typography* typography = GetTypography();
    size_t lineNumbers = Keels_Drawing_TypographyGetLineCount(typography);
    if (lineNumbers == 0) {
        return "";
    }
    size_t lastLine = lineNumbers - 1;
    auto height = GetLayout().height;
    Keels_Drawing_LineMetrics* lineMetrics = Keels_Drawing_TypographyGetLineMetrics(typography);
    while (lastLine >= 0) {
        if (lineMetrics[lastLine].y <= Utils::VPToPX(height) || lastLine == 0) {
            break;
        }
        lastLine--;
    }

    size_t byteCount = Utils::Utf8CharToByte(content, lineMetrics[lastLine].endIndex);
    auto res = content.substr(0, byteCount);
    return res;
}

void TextBaseNode::RefreshSelfOnPixelRatioChange()
{
    LayoutAndPaint();
    RenderNode::RefreshSelfOnPixelRatioChange();
}

void TextBaseNode::UpdateGlobalFontSize()
{
    globalFontSize_ = attrs_.textStyle.fontSize;
    updatingGlobalFontSize_ = true;
    // calculate global font size if option 'auto-font-size' is set
    if (attrs_.isAutoFontSize && attrs_.minFontSize > 0) {
        bool isFontSizeModified = false;
        while (globalFontSize_ >= attrs_.minFontSize) {
            isMeasurementOnly_ = true;
            MeasureAndSetNodes();
            isMeasurementOnly_ = false;
            UpdateResult();
            if ((attrs_.maxLines <= 0 || result_.maxLines <= attrs_.maxLines) &&
                result_.height <= Utils::VPToPX(availableHeight_)) {
                break;
            }
            --globalFontSize_;
            isFontSizeModified = true;
        }
        if (isFontSizeModified) {
            globalFontSize_ = std::max(globalFontSize_, attrs_.minFontSize);
        }
    }
    updatingGlobalFontSize_ = false;
}

void TextBaseNode::InitStyledString()
{
    InitTypographyStyle();
    obsoleteStyledStrings_.emplace_back(styledString_);
    styledString_ = Keels_ArkUI_StyledString_Create(typographyStyle_, FontCollector::GetFontCollection());
}

void TextBaseNode::InitTypographyStyle()
{
    obsoleteTypographyStyles_.emplace_back(typographyStyle_);
    typographyStyle_ = Keels_Drawing_CreateTypographyStyle();
    Keels_Drawing_SetTypographyTextSplitRatio(typographyStyle_, 0.0);
    Keels_Drawing_SetTypographyTextWordBreakType(typographyStyle_, KEELS_ARKUI_WORD_BREAK_BREAK_ALL);
    if (!updatingGlobalFontSize_ && attrs_.maxLines > 0) {
        Keels_Drawing_SetTypographyTextMaxLines(typographyStyle_, attrs_.maxLines);
    }
    if (isMeasurementOnly_) {
        return;
    }
    // text ellipsis overflow
    if (GetStyle().overflow == Overflow::HIDDEN && attrs_.textStyle.textOverflow == TextOverflow::ELLIPSIS) {
        Keels_Drawing_SetTypographyTextEllipsis(typographyStyle_, PUNCTUATION_ELLIPSIS);
        if (attrs_.maxLines == 1 && attrs_.ellipsizeMode == EllipsizeMode::MIDDLE) {
            Keels_Drawing_SetTypographyTextEllipsisModal(typographyStyle_, KEELS_ELLIPSIS_MODAL_MIDDLE);
        } else {
            Keels_Drawing_SetTypographyTextEllipsisModal(typographyStyle_, KEELS_ELLIPSIS_MODAL_TAIL);
        }
    }
    // [TODO] text direction
    Keels_Drawing_SetTypographyTextDirection(typographyStyle_, KEELS_TEXT_DIRECTION_LTR);
    // text align
    switch (attrs_.textStyle.textAlign) {
        case TextAlign::START:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_START);
            break;
        case TextAlign::END:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_END);
            break;
        case TextAlign::CENTER:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_CENTER);
            break;
        case TextAlign::RIGHT:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_RIGHT);
            break;
        case TextAlign::JUSTIFY:
        case TextAlign::JUSTIFY_ALL:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_JUSTIFY);
            break;
        default:
            Keels_Drawing_SetTypographyTextAlign(typographyStyle_, KEELS_TEXT_ALIGN_LEFT);
    }
}

void TextBaseNode::MeasureAndSetEachTextNode(const TextAttributes& attrs)
{
    if (attrs.text.empty()) {
        return;
    }
    auto textStyle = CreateTextStyle(attrs);

    Keels_ArkUI_StyledString_PushTextStyle(styledString_, textStyle);
    Keels_ArkUI_StyledString_AddText(styledString_, attrs.text.c_str());
    Keels_ArkUI_StyledString_PopTextStyle(styledString_);
    if (textStyle != nullptr) {
        Keels_Drawing_DestroyTextStyle(textStyle);
    }
}

Keels_Drawing_TextStyle* TextBaseNode::CreateTextStyle(const TextAttributes& attrs)
{
    auto textStyle = Keels_Drawing_CreateTextStyle();
    // font size
    float adjustedFontSize = attrs.textStyle.fontSize * globalFontSize_ / attrs_.textStyle.fontSize;
    Keels_Drawing_SetTextStyleFontSize(textStyle, Utils::VPToPX(adjustedFontSize));
    // font style struct
    Keels_Drawing_FontStyleStruct fontStyleStruct;
    switch (attrs.textStyle.fontWeight) {
        case FontWeight::BOLD:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_700;
            break;
        case FontWeight::SEMIBOLD:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_600;
            break;
        case FontWeight::MEDIUM:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_500;
            break;
        case FontWeight::LIGHTER:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_300;
            break;
        case FontWeight::HEAVY:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_800;
            break;
        default:
            fontStyleStruct.weight = KEELS_FONT_WEIGHT_400;
    }
    fontStyleStruct.slant =
        attrs.textStyle.fontStyle == FontStyle::ITALIC ? KEELS_FONT_STYLE_ITALIC : KEELS_FONT_STYLE_NORMAL;
    fontStyleStruct.width = KEELS_FONT_WIDTH_NORMAL;
    Keels_Drawing_SetTextStyleFontStyleStruct(textStyle, fontStyleStruct);
    // font family
    const char* fontFamilies[] = { attrs.textStyle.fontFamily.c_str() };
    Keels_Drawing_SetTextStyleFontFamilies(textStyle, 1, fontFamilies);
    // line height
    if (!isnan(attrs.textStyle.lineHeight)) {
        if (attrs.textStyle.lineHeight > 0) {
            Keels_Drawing_SetTextStyleFontHeight(textStyle, attrs.textStyle.lineHeight / adjustedFontSize);
        } else {
            Keels_Drawing_SetTextStyleFontHeight(textStyle, -attrs.textStyle.lineHeight);
        }
    }
    // half leading
    Keels_Drawing_SetTextStyleHalfLeading(textStyle, true);

    if (!isMeasurementOnly_) {
        // font color
        Keels_Drawing_SetTextStyleColor(textStyle, attrs.textStyle.color);
        // decoration
        if (attrs.decoration.type != TextDecorationType::NONE) {
            switch (attrs.decoration.type) {
                case TextDecorationType::UNDERLINE:
                    Keels_Drawing_SetTextStyleDecoration(textStyle, KEELS_TEXT_DECORATION_UNDERLINE);
                    break;
                case TextDecorationType::LINE_THROUGH:
                    Keels_Drawing_SetTextStyleDecoration(textStyle, KEELS_TEXT_DECORATION_LINE_THROUGH);
                    break;
                default:
                    Keels_Drawing_SetTextStyleDecoration(textStyle, KEELS_TEXT_DECORATION_OVERLINE);
            }
            switch (attrs.decoration.style) {
                case TextDecorationStyle::DASHED:
                    Keels_Drawing_SetTextStyleDecorationStyle(textStyle, KEELS_TEXT_DECORATION_STYLE_DASHED);
                    break;
                case TextDecorationStyle::DOTTED:
                    Keels_Drawing_SetTextStyleDecorationStyle(textStyle, KEELS_TEXT_DECORATION_STYLE_DOTTED);
                    break;
                case TextDecorationStyle::WAVY:
                    if (!std::isnan(attrs.decoration.amplitude) && attrs.decoration.amplitude == 0) {
                        Keels_Drawing_SetTextStyleDecorationStyle(textStyle, KEELS_TEXT_DECORATION_STYLE_SOLID);
                    } else {
                        Keels_Drawing_SetTextStyleDecorationStyle(textStyle, KEELS_TEXT_DECORATION_STYLE_WAVY);
                    }
                    break;
                default:
                    Keels_Drawing_SetTextStyleDecorationStyle(textStyle, KEELS_TEXT_DECORATION_STYLE_SOLID);
            }
            Keels_Drawing_SetTextStyleDecorationColor(textStyle, attrs.decoration.color);
            if (!std::isnan(attrs.decoration.lineWidth)) {
                Keels_Drawing_SetTextStyleDecorationThicknessScale(textStyle, attrs.decoration.lineWidth);
            }
            // [TODO] The following properties are not supported by HarmonyOS: amplitude, length, offsetY
        } else {
            Keels_Drawing_SetTextStyleDecoration(textStyle, KEELS_TEXT_DECORATION_NONE);
        }
        // [TODO] letter spacing
    }
    return textStyle;
}

void TextBaseNode::LayoutTypograpyh()
{
    obsoleteTypographys_.emplace_back(typography_);
    typography_ = Keels_ArkUI_StyledString_CreateTypography(styledString_);
    Keels_Drawing_TypographyLayout(typography_, Utils::VPToPX(availableWidth_));
}

void TextBaseNode::SetTextAlign()
{
    Keels_ArkUI_Alignment alignment {};
    switch (attrs_.textStyle.textAlign) {
        case TextAlign::CENTER:
            switch (attrs_.textStyle.textVerticalAlign) {
                case TextVerticalAlign::MIDDLE:
                    alignment = KEELS_ARKUI_ALIGNMENT_CENTER;
                    break;
                case TextVerticalAlign::BOTTOM:
                    alignment = KEELS_ARKUI_ALIGNMENT_BOTTOM;
                    break;
                default:
                    alignment = KEELS_ARKUI_ALIGNMENT_TOP;
            }
            break;
        case (TextAlign::RIGHT):
            switch (attrs_.textStyle.textVerticalAlign) {
                case TextVerticalAlign::MIDDLE:
                    alignment = KEELS_ARKUI_ALIGNMENT_END;
                    break;
                case TextVerticalAlign::BOTTOM:
                    alignment = KEELS_ARKUI_ALIGNMENT_BOTTOM_END;
                    break;
                default:
                    alignment = KEELS_ARKUI_ALIGNMENT_TOP_END;
            }
            break;
        default:
            switch (attrs_.textStyle.textVerticalAlign) {
                case TextVerticalAlign::MIDDLE:
                    alignment = KEELS_ARKUI_ALIGNMENT_START;
                    break;
                case TextVerticalAlign::BOTTOM:
                    alignment = KEELS_ARKUI_ALIGNMENT_BOTTOM_START;
                    break;
                default:
                    alignment = KEELS_ARKUI_ALIGNMENT_TOP_START;
            }
    }
    auto item = Utils::GetAttributeItemByNumberValue(static_cast<int32_t>(alignment));
    if (GetChildTextHandle() != nullptr) {
        NativeNodeApi::SetAttribute(GetChildTextHandle(), KEELS_NODE_ALIGNMENT, &item);
    }
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ALIGNMENT, &item);
}

Keels_ArkUI_NodeHandle TextBaseNode::GetChildTextHandle()
{
    return nullptr;
}

void TextBaseNode::UpdateResult()
{
    result_.height = Keels_Drawing_TypographyGetHeight(typography_);
    result_.width = ceil(Keels_Drawing_TypographyGetLongestLineWithIndent(typography_));
    result_.maxLines = Keels_Drawing_TypographyGetLineCount(typography_);
}

Keels_ArkUI_StyledString* TextBaseNode::GetStyledString() const
{
    return styledString_;
}

Keels_Drawing_Typography* TextBaseNode::GetTypography() const
{
    return typography_;
}
} // namespace OHOS::Ace::Framework::TNFrontend
