#ifndef FRAME_NODE_VISITOR_H
#define FRAME_NODE_VISITOR_H

#include <unordered_map>

#include "core/components_ng/base/frame_node.h"
#include "render_tree_generator_mock.h"

namespace keels {
using namespace OHOS::Ace;
using namespace OHOS::Ace::NG;

typedef struct {
    int32_t framenodeId;
    const char *textStr;
    double fontSize;
    uint32_t fontColor;
} TextAttributes;

class FrameNodeTreeVisitor {
public:
    void Visit();

private:
    void VisitFrameNode(const RefPtr<UINode>& node, int32_t depth);
    void VisitChildNodes(const RefPtr<UINode>& node, int32_t depth);
    void VisitTextNode(const RefPtr<UINode>& node);
    void VisitRoot();


    using NodeProcessor = void(FrameNodeTreeVisitor::*)(const RefPtr<UINode>&);
    static const std::unordered_map<std::string, NodeProcessor> nodeProcessors_;
    RenderTreeGenerator renderTreeGenerator_{};
};
} // namespace keels

#endif // FRAME_NODE_VISITOR_H 