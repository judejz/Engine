#ifndef TNFRONTEND_RENDER_CUSTOMVIEWNODE_H
#define TNFRONTEND_RENDER_CUSTOMVIEWNODE_H

#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
struct CustomViewAttributes {
    std::string realName = "";
    std::string customAttrs = "";
    std::string customEvents = "";
    std::string viewID = "";
    napi_ref builderCallbackRef = nullptr;

    bool operator==(const CustomViewAttributes& other) const
    {
        return realName == other.realName && customAttrs == other.customAttrs && customEvents == other.customEvents &&
               viewID == other.viewID && builderCallbackRef == other.builderCallbackRef;
    }

    bool operator!=(const CustomViewAttributes& other) const
    {
        return !(*this == other);
    }
};

class CustomViewNode : public RenderNode {
public:
    CustomViewNode(NodeID id);
    ~CustomViewNode() noexcept;
    NodeKind GetKind() const override;
    void SetStyle(const Style& style, bool isFirstSet) override;
    void SetCustomViewAttributes(const CustomViewAttributes& attrs, bool isFirstSet);
    void SetCustomViewAttributes(CustomViewAttributes&& attrs, bool isFirstSet);
    void SetCustomStyles(const std::string& customStyles);
    void FlushDirty() override;

protected:
    void Build();
    void DisposeJSComponent();
    void DisposeContentNode();

    bool dirty_ = false;
    CustomViewAttributes attrs_;
    std::string customStyles_ = "";
    Keels_ArkUI_NodeHandle content_ = nullptr;
    napi_ref componentRef_ = nullptr;
};

class LottieNode : public CustomViewNode {
public:
    LottieNode(NodeID id);
    ~LottieNode() = default;

    NodeKind GetKind() const override;
};

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_RENDER_CUSTOMVIEWNODE_H
