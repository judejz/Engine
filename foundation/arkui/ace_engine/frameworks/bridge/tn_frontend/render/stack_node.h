#ifndef TNFRONTEND_RENDER_STACKNODE_H
#define TNFRONTEND_RENDER_STACKNODE_H

#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {

class StackNode : public RenderNode {
public:
    StackNode(NodeID id);
    ~StackNode() = default;

    NodeKind GetKind() const override;
    void SetStackAttributes(const CommonAttributes& attrs, bool isFirstSet);

private:
    CommonAttributes attrs_ {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_STACKNODE_H