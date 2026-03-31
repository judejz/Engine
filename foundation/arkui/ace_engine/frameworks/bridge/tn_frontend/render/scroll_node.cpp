#include "scroll_node.h"

#include <cstdint>

#include "api/native_node_api.h"
#include "render_node_register.h"
#include "stack_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
ScrollNode::ScrollNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_SCROLL))
{
    subNodeHandle_ = NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_STACK);
    NativeNodeApi::AddChild(GetNodeHandle(), subNodeHandle_);
}

NodeKind ScrollNode::GetKind() const
{
    return NodeKind::SCROLL;
}

ScrollNode::~ScrollNode()
{
    if (subNodeHandle_ != nullptr) {
        NativeNodeApi::DisposeNode(subNodeHandle_);
        subNodeHandle_ = nullptr;
    }
}

void ScrollNode::AddChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        // [TOOD] warn log
        return;
    }
    child->SetParent(shared_from_this());
    GetMutableChildren().emplace_back(child);
    NativeNodeApi::AddChild(subNodeHandle_, child->GetNodeHandle());
}

void ScrollNode::AddChildAtIndex(const std::shared_ptr<RenderNode>& child, const size_t index)
{
    // [TODO] support later if necessary
}

void ScrollNode::RemoveChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        return;
    }
    auto& children = GetMutableChildren();
    auto it = std::find(children.begin(), children.end(), child);
    if (it != children.end()) {
        NativeNodeApi::RemoveChild(subNodeHandle_, child->GetNodeHandle());
        child->SetParent(nullptr);
        children.erase(it);
    }
}

void ScrollNode::RemoveChildAtIndexes(const std::vector<size_t>& indexes)
{
    // [TODO] support later if necessary
}

void ScrollNode::SetParent(const std::shared_ptr<RenderNode>& parent)
{
    RenderNode::SetParent(parent);
    auto p = parent;
    bool hasScrollableParent = false;
    while (p) {
        auto kind = p->GetKind();
        if (kind == NodeKind::LIST_ITEM || kind == NodeKind::SCROLL) {
            hasScrollableParent = true;
            break;
        }
        p = p->GetParent();
    }

    //  setNestedMode
    if (hasScrollableParent) {
        auto nestedItem = Utils::GetAttributeItemByNumberValue(
            KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_FIRST, KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_FIRST, 2);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_NESTED_SCROLL, &nestedItem);
    }
}

void ScrollNode::SetScrollDirectionAndInteraction(const ScrollAttributes& attrs)
{
    if (attrs.scrollX) {
        auto directionItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_SCROLL_DIRECTION_HORIZONTAL);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_SCROLL_DIRECTION, &directionItem);
        auto interactionItem = Utils::GetAttributeItemByNumberValue(true);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION, &interactionItem);

    } else if (attrs.scrollY) {
        auto directionItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_SCROLL_DIRECTION_VERTICAL);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_SCROLL_DIRECTION, &directionItem);
        auto interactionItem = Utils::GetAttributeItemByNumberValue(true);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION, &interactionItem);

    } else {
        auto interactionItem = Utils::GetAttributeItemByNumberValue(false);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION, &interactionItem);
    }
}

void ScrollNode::SetScrollAttributes(const ScrollAttributes& attrs, bool isFirstSet)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    if (isFirstSet) {
        auto alignmentItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_ALIGNMENT_TOP_START);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ALIGNMENT, &alignmentItem);
        NativeNodeApi::SetAttribute(subNodeHandle_, KEELS_NODE_ALIGNMENT, &alignmentItem);

        auto clipItem = Utils::GetAttributeItemByNumberValue(true);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_CLIP, &clipItem);
    }

    if (isFirstSet || attrs.scrollX != attrs_.scrollX || attrs.scrollY != attrs_.scrollY) {
        SetScrollDirectionAndInteraction(attrs);
    }

    if (isFirstSet || attrs_.showScrollbar != attrs.showScrollbar) {
        Keels_ArkUI_ScrollBarDisplayMode mode =
            attrs.showScrollbar ? KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_ON : KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF;
        auto scrollBarItem = Utils::GetAttributeItemByNumberValue(mode);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_BAR_DISPLAY_MODE, &scrollBarItem);
    }

    if (isFirstSet || attrs_.edgeEffect != attrs.edgeEffect) {
        Keels_ArkUI_EdgeEffect effect =
            (attrs.edgeEffect == EdgeEffect::SPRING) ? KEELS_ARKUI_EDGE_EFFECT_SPRING : KEELS_ARKUI_EDGE_EFFECT_NONE;
        auto edgeEffectItem = Utils::GetAttributeItemByNumberValue(effect, 0);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SCROLL_EDGE_EFFECT, &edgeEffectItem);
    }

    attrs_ = attrs;
}
} // namespace OHOS::Ace::Framework::TNFrontend