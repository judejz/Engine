#include "render_node_register.h"

#include <hilog/log.h>

#include "render/custom_view_node.h"
#include "render/list_item_node.h"
#include "render/list_node.h"
#include "render/image_node.h"
#include "render/rich_text_node.h"
#include "render/stack_node.h"
#include "render/text_node.h"
#include "render/swiper_node.h"
#include "render/scroll_node.h"
#include "render/input_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
static NodeCreatorRecorder g_nodeCreatorRecorder {};
#define RECORD_NODE_CREATOR(nodeKind, nodeT)             \
    RenderNodeRegister::GetInstance().RecordNodeCreator( \
        nodeKind, [](NodeID id) { return std::make_shared<nodeT>(id); });

NodeCreatorRecorder::NodeCreatorRecorder()
{
    // [TODO] register other node creators
    RECORD_NODE_CREATOR(NodeKind::RICH_TEXT, RichTextNode);
    RECORD_NODE_CREATOR(NodeKind::STACK, StackNode);
    RECORD_NODE_CREATOR(NodeKind::TEXT, TextNode);
    RECORD_NODE_CREATOR(NodeKind::IMAGE, ImageNode);
    RECORD_NODE_CREATOR(NodeKind::CUSTOM_VIEW, CustomViewNode);
    RECORD_NODE_CREATOR(NodeKind::LOTTIE, LottieNode);
    RECORD_NODE_CREATOR(NodeKind::SWIPER, SwiperNode);
    RECORD_NODE_CREATOR(NodeKind::LIST, ListNode);
    RECORD_NODE_CREATOR(NodeKind::LIST_ITEM, ListItemNode);
    RECORD_NODE_CREATOR(NodeKind::SCROLL, ScrollNode);
    RECORD_NODE_CREATOR(NodeKind::INPUT, InputNode);
}

RenderNodeRegister& RenderNodeRegister::GetInstance()
{
    static RenderNodeRegister instance {};
    return instance;
}

std::shared_ptr<RenderNode> RenderNodeRegister::Create(NodeID id, NodeKind kind, bool isFirstBuild)
{
    auto& registerInst = GetInstance();
    auto idx = static_cast<std::underlying_type_t<NodeKind>>(kind);
    if (idx == 0 || idx >= registerInst.nodeCreator_.size()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[Create] NodeKind not supported yet: %{public}hhu, nodeId:%{public}zu", kind, id);
        return nullptr;
    }
    auto node = registerInst.nodeCreator_[idx](id);
    if (isFirstBuild) {
        RenderNodeRegister::RegisterRenderNode(node);
    }
    return node;
}

std::shared_ptr<RenderNode> RenderNodeRegister::GetRenderNodeByID(NodeID id)
{
    auto it = GetInstance().idToRenderNodeMap_.find(id);
    return it == GetInstance().idToRenderNodeMap_.end() ? nullptr : it->second;
}

std::shared_ptr<RenderNode> RenderNodeRegister::GetRenderNodeByNodeHandle(Keels_ArkUI_NodeHandle handle)
{
    auto it = GetInstance().handleToRenderNodeMap_.find(handle);
    return it == GetInstance().handleToRenderNodeMap_.end() ? nullptr : it->second;
}

void RenderNodeRegister::RegisterRenderNode(const std::shared_ptr<RenderNode>& node)
{
    if (node == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[RegisterRenderNode] node is null");
        return;
    }
    if (!GetInstance().idToRenderNodeMap_.emplace(node->GetID(), node).second) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[RegisterRenderNode] idToRenderNodeMap emplace failed, nodeId:%{public}zu", node->GetID());
    }
    if (!GetInstance().handleToRenderNodeMap_.emplace(node->GetNodeHandle(), node).second) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[RegisterRenderNode] handleToRenderNodeMap emplace failed, nodeId:%{public}zu", node->GetID());
    }
}

void RenderNodeRegister::UnregisterRenderNode(const std::shared_ptr<RenderNode>& node)
{
    if (node == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[UnregisterRenderNode] node is null");
        return;
    }
    GetInstance().handleToRenderNodeMap_.erase(node->GetNodeHandle());
    GetInstance().idToRenderNodeMap_.erase(node->GetID());
}

void RenderNodeRegister::RegisterRequestLayoutCb(NodeID id, std::shared_ptr<std::function<void()>> layoutCb)
{
    GetInstance().requestLayoutCallback_.emplace(id, layoutCb);
}

std::shared_ptr<std::function<void()>> RenderNodeRegister::GetRequestLayoutCb(NodeID id)
{
    auto it = GetInstance().requestLayoutCallback_.find(id);
    if (it != GetInstance().requestLayoutCallback_.end()) {
        return it->second;
    }
    return nullptr;
}

void RenderNodeRegister::AddDirtyNodeId(NodeID id)
{
    GetInstance().dirtyNodeIdSet_.emplace(id);
}

void RenderNodeRegister::FlushDirtyNodes()
{
    for (auto& id : GetInstance().dirtyNodeIdSet_) {
        auto node = GetRenderNodeByID(id);
        if (node != nullptr) {
            node->FlushDirty();
        }
    }
    GetInstance().dirtyNodeIdSet_.clear();
}

void RenderNodeRegister::RecordNodeCreator(NodeKind kind, NodeCreator creator)
{
    auto idx = static_cast<std::underlying_type_t<NodeKind>>(kind);
    if (idx >= nodeCreator_.size()) {
        return;
    }
    nodeCreator_[idx] = creator;
}

NodeID RenderNodeRegister::GetNextReservedId()
{
    return GetInstance().reservedNodeId_++;
}
} // namespace OHOS::Ace::Framework::TNFrontend
