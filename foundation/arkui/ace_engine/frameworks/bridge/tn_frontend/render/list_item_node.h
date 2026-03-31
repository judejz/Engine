#ifndef TNFRONTEND_RENDER_LISTITEMNODE_H
#define TNFRONTEND_RENDER_LISTITEMNODE_H

#include "general/types.h"
#include "list_node.h"
#include "render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {

class ListItemNode : public RenderNode {
public:
    explicit ListItemNode(NodeID id);
    ~ListItemNode() override;

    NodeKind GetKind() const override;
    void LayoutSelf();
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_LISTITEMNODE_H