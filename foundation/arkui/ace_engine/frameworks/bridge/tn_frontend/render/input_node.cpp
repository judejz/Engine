//
// Created on 2025/12/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "input_node.h"

#include "api/native_node_api.h"
#include "render/render_node_register.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
InputNode::InputNode(NodeID id) : RenderNode(id, nullptr) {}

InputNode::~InputNode() {}

NodeKind InputNode::GetKind() const
{
    return NodeKind::INPUT;
}

void InputNode::FirstInit(InputMode mode)
{
    Keels_ArkUI_NodeHandle nodeHandle = nullptr;
    if (mode == InputMode::MODE_INPUT) {
        nodeHandle = NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_TEXT_INPUT);
    } else {
        nodeHandle = NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_TEXT_AREA);
    }

    auto sharedThis = shared_from_this();
    RenderNodeRegister::UnregisterRenderNode(sharedThis);
    SetNodeHandle(nodeHandle);
    RenderNodeRegister::RegisterRenderNode(sharedThis);
}

static Keels_ArkUI_FontWeight convertFontWeight(FontWeight inputFontWeight)
{
    Keels_ArkUI_FontWeight fontWeight = KEELS_ARKUI_FONT_WEIGHT_NORMAL;
    switch (inputFontWeight) {
        case FontWeight::BOLD:
            fontWeight = KEELS_ARKUI_FONT_WEIGHT_BOLD;
            break;
        case FontWeight::NORMAL:
            fontWeight = KEELS_ARKUI_FONT_WEIGHT_NORMAL;
            break;
        case FontWeight::LIGHTER:
            fontWeight = KEELS_ARKUI_FONT_WEIGHT_LIGHTER;
            break;
        case FontWeight::MEDIUM:
            fontWeight = KEELS_ARKUI_FONT_WEIGHT_MEDIUM;
            break;
    }
    return fontWeight;
}

void InputNode::SetTextStyle(const InputAttributes& attrs, bool isFirstSet)
{
    if (GetNodeHandle() == nullptr) {
        return;
    }
    if (isFirstSet || attrs_.textStyle.color != attrs.textStyle.color) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.textStyle.color);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_FONT_COLOR, &item);
    }
    if (isFirstSet || attrs_.textStyle.fontSize != attrs.textStyle.fontSize) {
        if (!std::isnan(attrs.textStyle.fontSize)) {
            auto item = Utils::GetAttributeItemByNumberValue(attrs.textStyle.fontSize);
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_FONT_SIZE, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_FONT_SIZE);
        }
    }
    if (isFirstSet || attrs_.textStyle.lineHeight != attrs.textStyle.lineHeight) {
        if (!std::isnan(attrs.textStyle.lineHeight)) {
            auto item = Utils::GetAttributeItemByNumberValue(attrs.textStyle.lineHeight);
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_LINE_HEIGHT, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_LINE_HEIGHT);
        }
    }
    if (isFirstSet || attrs_.textStyle.textAlign != attrs.textStyle.textAlign) {
        Keels_ArkUI_TextAlignment alignment {};
        switch (attrs.textStyle.textAlign) {
            case TextAlign::LEFT:
                alignment = KEELS_ARKUI_TEXT_ALIGNMENT_START;
                break;
            case TextAlign::CENTER:
                alignment = KEELS_ARKUI_TEXT_ALIGNMENT_CENTER;
                break;
            case TextAlign::RIGHT:
                alignment = KEELS_ARKUI_TEXT_ALIGNMENT_END;
                break;
            case TextAlign::JUSTIFY:
                alignment = KEELS_ARKUI_TEXT_ALIGNMENT_JUSTIFY;
                break;
            default:
                alignment = KEELS_ARKUI_TEXT_ALIGNMENT_START;
        }
        auto item = Utils::GetAttributeItemByNumberValue(alignment);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_ALIGN, &item);
    }
    if (isFirstSet || attrs_.textStyle.fontWeight != attrs.textStyle.fontWeight) {
        auto fontWeight = convertFontWeight(attrs.textStyle.fontWeight);
        auto item = Utils::GetAttributeItemByNumberValue(fontWeight);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_FONT_WEIGHT, &item);
    }
}

void InputNode::SetInputAttributes(const InputAttributes& attrs, bool isFirstSet)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    if (attrs.mode == InputMode::MODE_INPUT) {
        SetAttributeForTextInput(attrs, isFirstSet);
    } else {
        SetAttributeForTextArea(attrs, isFirstSet);
    }
    SetTextStyle(attrs, isFirstSet);
    attrs_ = attrs;

    if (isFirstSet) {
        std::shared_ptr<InputNode> sharedThis = std::static_pointer_cast<InputNode>(shared_from_this());
        Register(GetNodeHandle(), EventKind::ON_TEXT_INPUT_CHANGE, INNER_EVENT_ID_ON_TEXT_INPUT_CHANGE,
            [sharedThis](const std::string& params) { sharedThis->UpdateValue(params); });
        Register(GetNodeHandle(), EventKind::ON_FOCUS, INNER_EVENT_ID_ON_TEXT_INPUT_ON_FOCUS,
            [sharedThis](const std::string& params) { sharedThis->attrs_.focus = true; });
        Register(GetNodeHandle(), EventKind::ON_BLUR, INNER_EVENT_ID_ON_TEXT_INPUT_ON_BLUR,
            [sharedThis](const std::string& params) { sharedThis->attrs_.focus = false; });
    }
}

void InputNode::SetAttributeForTextInput(const InputAttributes& attrs, bool isFirstSet)
{
    if (isFirstSet || attrs_.value != attrs.value) {
        Keels_ArkUI_AttributeItem item = { .string = attrs.value.c_str() };
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_TEXT, &item);
    }
    if (isFirstSet || attrs_.placeHolder != attrs.placeHolder) {
        Keels_ArkUI_AttributeItem item = { .string = attrs.placeHolder.c_str() };
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_PLACEHOLDER, &item);
    }
    if (isFirstSet || attrs_.focus != attrs.focus) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.focus);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_FOCUS_STATUS, &item);
    }
    if (isFirstSet || attrs_.disable != attrs.disable) {
        auto item = Utils::GetAttributeItemByNumberValue(!attrs.disable);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ENABLED, &item);
    }
    if (isFirstSet || attrs_.maxLength != attrs.maxLength) {
        if (!std::isnan(attrs.maxLength)) {
            auto item = Utils::GetAttributeItemByNumberValue(static_cast<int32_t>(attrs.maxLength));
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_MAX_LENGTH, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_MAX_LENGTH);
        }
    }
    if (isFirstSet || attrs_.placeholderTextFontSize != attrs.placeholderTextFontSize ||
        attrs_.textStyle.fontWeight != attrs.textStyle.fontWeight) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.placeholderTextFontSize, KEELS_ARKUI_FONT_STYLE_NORMAL,
            convertFontWeight(attrs.textStyle.fontWeight));
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_PLACEHOLDER_FONT, &item);
    }
    if (isFirstSet || attrs_.placeholderTextColor != attrs.placeholderTextColor) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.placeholderTextColor);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_PLACEHOLDER_COLOR, &item);
    }

    if (isFirstSet || attrs_.confirmType != attrs.confirmType) {
        Keels_ArkUI_EnterKeyType confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_DONE;
        if (attrs.confirmType == "next") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_NEXT;
        } else if (attrs.confirmType == "search") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_SEARCH;
        } else if (attrs.confirmType == "go") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_GO;
        } else if (attrs.confirmType == "send") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_SEND;
        }
        auto item = Utils::GetAttributeItemByNumberValue(confirmType);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_ENTER_KEY_TYPE, &item);
    }
    if (isFirstSet || attrs_.type != attrs.type) {
        Keels_ArkUI_TextInputType type = KEELS_ARKUI_TEXTINPUT_TYPE_NORMAL;
        if (attrs.type == "number") {
            type = KEELS_ARKUI_TEXTINPUT_TYPE_NUMBER;
        } else if (attrs.type == "password") {
            type = KEELS_ARKUI_TEXTINPUT_TYPE_PASSWORD;
        } else if (attrs.type == "digit") {
            type = KEELS_ARKUI_TEXTINPUT_TYPE_NUMBER_DECIMAL;
        }
        auto item = Utils::GetAttributeItemByNumberValue(type);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_INPUT_TYPE, &item);
    }
}

void InputNode::SetAttributeForTextArea(const InputAttributes& attrs, bool isFirstSet)
{
    if (isFirstSet || attrs_.value != attrs.value) {
        Keels_ArkUI_AttributeItem item = { .string = attrs.value.c_str() };
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_TEXT, &item);
    }
    if (isFirstSet || attrs_.placeHolder != attrs.placeHolder) {
        Keels_ArkUI_AttributeItem item = { .string = attrs.placeHolder.c_str() };
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_PLACEHOLDER, &item);
    }
    if (isFirstSet || attrs_.focus != attrs.focus) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.focus);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_FOCUS_STATUS, &item);
    }
    if (isFirstSet || attrs_.disable != attrs.disable) {
        auto item = Utils::GetAttributeItemByNumberValue(!attrs.disable);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ENABLED, &item);
    }
    if (isFirstSet || attrs_.maxLength != attrs.maxLength) {
        if (!std::isnan(attrs.maxLength)) {
            auto item = Utils::GetAttributeItemByNumberValue(static_cast<int32_t>(attrs.maxLength));
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_MAX_LENGTH, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_MAX_LENGTH);
        }
    }
    if (isFirstSet || attrs_.placeholderTextFontSize != attrs.placeholderTextFontSize ||
        attrs_.textStyle.fontWeight != attrs.textStyle.fontWeight) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.placeholderTextFontSize, KEELS_ARKUI_FONT_STYLE_NORMAL,
            convertFontWeight(attrs.textStyle.fontWeight));
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_PLACEHOLDER_FONT, &item);
    }
    if (isFirstSet || attrs_.placeholderTextColor != attrs.placeholderTextColor) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.placeholderTextColor);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_PLACEHOLDER_COLOR, &item);
    }

    if (isFirstSet || attrs_.confirmType != attrs.confirmType) {
        Keels_ArkUI_EnterKeyType confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_DONE;
        if (attrs.confirmType == "next") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_NEXT;
        } else if (attrs.confirmType == "search") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_SEARCH;
        } else if (attrs.confirmType == "go") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_GO;
        } else if (attrs.confirmType == "send") {
            confirmType = KEELS_ARKUI_ENTER_KEY_TYPE_SEND;
        }
        auto item = Utils::GetAttributeItemByNumberValue(confirmType);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_ENTER_KEY_TYPE, &item);
    }
    if (isFirstSet || attrs_.type != attrs.type) {
        Keels_ArkUI_TextAreaType type = KEELS_ARKUI_TEXTAREA_TYPE_NORMAL;
        if (attrs.type == "number") {
            type = KEELS_ARKUI_TEXTAREA_TYPE_NUMBER;
        }
        auto item = Utils::GetAttributeItemByNumberValue(type);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_AREA_TYPE, &item);
    }
}

const InputAttributes& InputNode::GetInputAttributes() const
{
    return attrs_;
}

bool InputNode::NeedTrigger(EventKind eventKind)
{
    if (eventKind == EventKind::ON_TEXT_INPUT_CHANGE) {
        return attrs_.focus;
    }
    return true;
}

void InputNode::UpdateValue(const std::string& value)
{
    OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "InputNode::UpdateValue pararms:%{public}s",
        value.c_str());
    auto params = nlohmann::json::parse(value);
    attrs_.value = params["text"];
}

void InputNode::SetText(const std::string& value)
{
    attrs_.value = value;
    Keels_ArkUI_AttributeItem item = { .string = value.c_str() };
    TNFrontend::NativeNodeApi::SetAttribute(GetNodeHandle(),
        attrs_.mode == TNFrontend::InputMode::MODE_INPUT ? KEELS_NODE_TEXT_INPUT_TEXT : KEELS_NODE_TEXT_AREA_TEXT,
        &item);
}

InputMode InputNode::GetInputMode() const
{
    return attrs_.mode;
}

} // namespace OHOS::Ace::Framework::TNFrontend
