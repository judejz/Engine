#include "list_item_node.h"

#include "api/native_node_api.h"
#include "render/list_node_adapter.h"

namespace OHOS::Ace::Framework::TNFrontend {
ListItemNode::ListItemNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_LIST_ITEM)) {}

ListItemNode::~ListItemNode() {}

NodeKind ListItemNode::GetKind() const
{
    return NodeKind::LIST_ITEM;
}

void ListItemNode::LayoutSelf()
{
    auto parentNode = GetParent();
    if (!parentNode || parentNode->GetKind() != NodeKind::LIST) {
        return;
    }
    auto listNode = std::static_pointer_cast<TNFrontend::ListNode>(parentNode);

    TNFrontend::ListOrientation listDirection = listNode->GetOrientation();
    const Layout& listLayout = listNode->GetLayout();

    if (listDirection == ListOrientation::HORIZONTAL) {
        float targetHeight = listLayout.height - listLayout.paddingTop - listLayout.paddingBottom;
        auto item = Utils::GetAttributeItemByNumberValue(targetHeight);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_HEIGHT, &item);
    } else {
        float targetWidth = listLayout.width - listLayout.paddingLeft - listLayout.paddingRight;
        auto item = Utils::GetAttributeItemByNumberValue(targetWidth);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_WIDTH, &item);
    }
}
} // namespace OHOS::Ace::Framework::TNFrontend