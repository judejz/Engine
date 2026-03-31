#ifndef TNFRONTEND_RENDER_LIST_NODE_ADAPTER_H
#define TNFRONTEND_RENDER_LIST_NODE_ADAPTER_H

#include <vector>
#include "general/types.h"
#include "pipeline/include/arkui_wrapper/native_node_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {

class ListNode;

class ListNodeAdapter {
public:
    explicit ListNodeAdapter(std::weak_ptr<ListNode> const& owner);
    ~ListNodeAdapter();

    void Initialize();
    void SetChildIds(const std::vector<NodeID>& childIds);
    void AddChildId(NodeID listItemId);
    void InsertChildIdAt(size_t index, NodeID listItemId);
    void RemoveChildIdAt(size_t index);
    void UpdateTotalCount(bool isCircular = false);

private:
    static void OnAdapterEvent(Keels_ArkUI_NodeAdapterEvent* event);
    void HandleGetNodeId(Keels_ArkUI_NodeAdapterEvent* event);
    void HandleAddNodeToAdapter(Keels_ArkUI_NodeAdapterEvent* event);
    void HandleRemoveNodeFromAdapter(Keels_ArkUI_NodeAdapterEvent* event);

    std::weak_ptr<ListNode> owner_;
    Keels_ArkUI_NodeAdapterHandle adapter_ = nullptr;
    std::vector<NodeID> childIds_;
};

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_LIST_NODE_ADAPTER_H