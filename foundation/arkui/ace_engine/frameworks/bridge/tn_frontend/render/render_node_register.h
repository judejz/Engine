#ifndef TNFRONTEND_RENDER_RENDERNODEREGISTER_H
#define TNFRONTEND_RENDER_RENDERNODEREGISTER_H

#include <unordered_map>

#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
class NodeCreatorRecorder final {
public:
    NodeCreatorRecorder();
    ~NodeCreatorRecorder() = default;
};

class RenderNodeRegister final {
public:
    RenderNodeRegister(const RenderNodeRegister&) = delete;
    RenderNodeRegister(RenderNodeRegister&&) = delete;
    RenderNodeRegister& operator=(const RenderNodeRegister&) = delete;
    RenderNodeRegister& operator=(RenderNodeRegister&&) = delete;

    static std::shared_ptr<RenderNode> Create(NodeID id, NodeKind kind, bool isFirstBuild = true);
    static std::shared_ptr<RenderNode> GetRenderNodeByID(NodeID id);
    static std::shared_ptr<RenderNode> GetRenderNodeByNodeHandle(Keels_ArkUI_NodeHandle handle);
    static void RegisterRenderNode(const std::shared_ptr<RenderNode>& node);
    static void UnregisterRenderNode(const std::shared_ptr<RenderNode>& node);

    static void RegisterRequestLayoutCb(NodeID id, std::shared_ptr<std::function<void()>> layoutCb);
    static std::shared_ptr<std::function<void()>> GetRequestLayoutCb(NodeID id);

    static void AddDirtyNodeId(NodeID id);
    static void FlushDirtyNodes();
    static NodeID GetNextReservedId();

private:
    static RenderNodeRegister& GetInstance();

    friend class NodeCreatorRecorder;
    using NodeCreator = std::function<std::shared_ptr<RenderNode>(NodeID id)>;
    RenderNodeRegister() = default;
    ~RenderNodeRegister() = default;
    void RecordNodeCreator(NodeKind kind, NodeCreator creator);

    std::vector<NodeCreator> nodeCreator_ { static_cast<std::underlying_type_t<NodeKind>>(NodeKind::LAST_KIND) };
    std::unordered_map<NodeID, std::shared_ptr<RenderNode>> idToRenderNodeMap_ {}; // holds all render nodes
    std::unordered_map<Keels_ArkUI_NodeHandle, std::shared_ptr<RenderNode>> handleToRenderNodeMap_ {};
    std::unordered_set<NodeID> dirtyNodeIdSet_ {};

    // [TODO] temporally cached here
    std::unordered_map<NodeID, std::shared_ptr<std::function<void()>>> requestLayoutCallback_ {};
    NodeID reservedNodeId_ = DEFAULT_RESERVED_ID_INITIAL_VALUE;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_RENDERNODEREGISTER_H
