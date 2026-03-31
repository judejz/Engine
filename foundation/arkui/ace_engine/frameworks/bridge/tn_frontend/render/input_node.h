//
// Created on 2025/12/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef TNFRONTEND_RENDER_INPUT_NODE_H
#define TNFRONTEND_RENDER_INPUT_NODE_H

#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {

enum class InputMode : uint8_t { MODE_INPUT, MODE_AREA };

struct InputAttributes : public CommonAttributes {
    InputMode mode = InputMode::MODE_INPUT;
    bool focus = false;
    bool disable = false;
    float maxLength = NAN;
    float placeholderTextFontSize = DEFAULT_PLACEHOLDER_FONT_SIZE;
    std::string confirmType = "done";
    std::string type = "text";
    std::string value = "";
    std::string placeHolder = "";
    TNFrontend::Color placeholderTextColor = DEFAULT_PLACEHOLDER_FONT_COLOR;
    TextStyle textStyle;
};

class InputNode : public RenderNode {
public:
    explicit InputNode(NodeID id);
    ~InputNode() override;

    NodeKind GetKind() const override;
    void SetInputAttributes(const InputAttributes& attrs, bool isFirstSet);
    const InputAttributes& GetInputAttributes() const;
    bool NeedTrigger(EventKind eventKind) override;

    InputMode GetInputMode() const;

    void FirstInit(InputMode inputMode);

    void UpdateValue(const std::string& value);
    void SetText(const std::string& value);

private:
    void SetAttributeForTextInput(const InputAttributes& attrs, bool isFirstSet);
    void SetAttributeForTextArea(const InputAttributes& attrs, bool isFirstSet);
    void SetTextStyle(const InputAttributes& attrs, bool isFirstSet);

    InputAttributes attrs_ = {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_INPUT_NODE_H
