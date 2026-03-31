#ifndef TNFRONTEND_RENDER_TEXTNODE_H
#define TNFRONTEND_RENDER_TEXTNODE_H

#include "render_node.h"
#include "text_base_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
class TextNode : public TextBaseNode {
public:
    TextNode(NodeID id);
    ~TextNode();

    NodeKind GetKind() const override;

private:
    void MeasureAndSetNodes() override;
    void LayoutAndPaint() override;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_TEXTNODE_H