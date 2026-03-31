#include "stack_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
StackNode::StackNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_STACK)) {}

NodeKind StackNode::GetKind() const
{
    return NodeKind::STACK;
}

void StackNode::SetStackAttributes(const CommonAttributes& attrs, bool isFirstSet)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    attrs_ = attrs;
}
} // namespace OHOS::Ace::Framework::TNFrontend
