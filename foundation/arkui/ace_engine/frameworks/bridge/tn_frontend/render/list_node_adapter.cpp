#include "list_node_adapter.h"

#include "general/types.h"
#include "list_node.h"
#include "list_item_node.h"
#include "render_node_register.h"

namespace OHOS::Ace::Framework::TNFrontend {

ListNodeAdapter::ListNodeAdapter(const std::weak_ptr<ListNode>& owner) : owner_(owner)
{
    adapter_ = Keels_ArkUI_NodeAdapter_Create();
}

ListNodeAdapter::~ListNodeAdapter()
{
    if (adapter_ != nullptr) {
        Keels_ArkUI_NodeAdapter_UnregisterEventReceiver(adapter_);
        Keels_ArkUI_NodeAdapter_Dispose(adapter_);
        adapter_ = nullptr;
    }
}

void ListNodeAdapter::Initialize()
{
    auto owner = owner_.lock();
    if (!owner || !owner->GetNodeHandle()) {
        return;
    }
    int32_t result = Keels_ArkUI_NodeAdapter_RegisterEventReceiver(adapter_, this, OnAdapterEvent);
    if (result != KEELS_ARKUI_ERROR_CODE_NO_ERROR) {
        return;
    }
    Keels_ArkUI_AttributeItem item = { nullptr, 0, nullptr, adapter_ };
    NativeNodeApi::SetAttribute(owner->GetNodeHandle(), KEELS_NODE_LIST_NODE_ADAPTER, &item);
}

void ListNodeAdapter::SetChildIds(const std::vector<NodeID>& childIds)
{
    childIds_ = childIds;
}

void ListNodeAdapter::AddChildId(NodeID listItemId)
{
    childIds_.push_back(listItemId);
}

void ListNodeAdapter::InsertChildIdAt(size_t index, NodeID listItemId)
{
    if (index >= childIds_.size()) {
        childIds_.push_back(listItemId);
    } else {
        childIds_.insert(childIds_.begin() + index, listItemId);
    }
}

void ListNodeAdapter::RemoveChildIdAt(size_t index)
{
    if (index < childIds_.size()) {
        childIds_.erase(childIds_.begin() + index);
    }
}

void ListNodeAdapter::UpdateTotalCount(bool isCircular)
{
    if (adapter_ == nullptr) {
        return;
    }
    uint32_t totalCount = isCircular ? MAX_CIRCLE_COUNT : childIds_.size();
    Keels_ArkUI_NodeAdapter_SetTotalNodeCount(adapter_, totalCount);
    Keels_ArkUI_NodeAdapter_ReloadAllItems(adapter_);
}

void ListNodeAdapter::OnAdapterEvent(Keels_ArkUI_NodeAdapterEvent* event)
{
    auto adapter = reinterpret_cast<ListNodeAdapter*>(Keels_ArkUI_NodeAdapterEvent_GetUserData(event));
    if (adapter == nullptr) {
        return;
    }
    Keels_ArkUI_NodeAdapterEventType eventType = Keels_ArkUI_NodeAdapterEvent_GetType(event);
    switch (eventType) {
        case KEELS_NODE_ADAPTER_EVENT_ON_GET_NODE_ID:
            adapter->HandleGetNodeId(event);
            break;
        case KEELS_NODE_ADAPTER_EVENT_ON_ADD_NODE_TO_ADAPTER:
            adapter->HandleAddNodeToAdapter(event);
            break;
        default:
            break;
    }
}

void ListNodeAdapter::HandleGetNodeId(Keels_ArkUI_NodeAdapterEvent* event)
{
    uint32_t index = Keels_ArkUI_NodeAdapterEvent_GetItemIndex(event);
    if (index >= childIds_.size()) {
        return;
    }
    NodeID listItemId = childIds_[index];
    Keels_ArkUI_NodeAdapterEvent_SetNodeId(event, static_cast<int32_t>(listItemId));
}

void ListNodeAdapter::HandleAddNodeToAdapter(Keels_ArkUI_NodeAdapterEvent* event)
{
    uint32_t index = Keels_ArkUI_NodeAdapterEvent_GetItemIndex(event);
    uint32_t realIndex = index % childIds_.size();
    NodeID listItemId = childIds_[realIndex];
    auto listItemNode = std::static_pointer_cast<ListItemNode>(RenderNodeRegister::GetRenderNodeByID(listItemId));
    if (listItemNode) {
        listItemNode->LayoutSelf();
        Keels_ArkUI_NodeAdapterEvent_SetItem(event, listItemNode->GetNodeHandle());
    }
}

void ListNodeAdapter::HandleRemoveNodeFromAdapter(Keels_ArkUI_NodeAdapterEvent* event)
{
    // Todo
}
} // namespace OHOS::Ace::Framework::TNFrontend