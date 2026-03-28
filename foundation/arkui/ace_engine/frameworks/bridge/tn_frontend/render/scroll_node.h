#ifndef TNFRONTEND_RENDER_SCROLL_NODE_H
#define TNFRONTEND_RENDER_SCROLL_NODE_H

#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {

struct ScrollAttributes : public CommonAttributes {
    bool scrollX = false;
    bool scrollY = true;
    bool showScrollbar = false;
    EdgeEffect edgeEffect = EdgeEffect::SPRING;
};

class ScrollNode : public RenderNode {
public:
    ScrollNode(NodeID id);
    ~ScrollNode();

    NodeKind GetKind() const override;
    void SetScrollAttributes(const ScrollAttributes& attrs, bool isFirstSet);
    void AddChild(const std::shared_ptr<RenderNode>& child) override;
    void AddChildAtIndex(const std::shared_ptr<RenderNode>& child, const size_t index) override;
    void RemoveChild(const std::shared_ptr<RenderNode>& child) override;
    void RemoveChildAtIndexes(const std::vector<size_t>& indexes) override;
    void SetParent(const std::shared_ptr<RenderNode>& parent) override;

private:
    void SetScrollDirectionAndInteraction(const ScrollAttributes& attrs);
    Keels_ArkUI_NodeHandle subNodeHandle_ = nullptr;
    ScrollAttributes attrs_ {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_SCROLLVIEW_NODE_H
