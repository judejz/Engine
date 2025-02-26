#ifndef RENDER_TREE_H
#define RENDER_TREE_H 

#include <list>
#include <string>
#include <unordered_map>

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/pipeline/base/element_register.h"

namespace keels {
using namespace OHOS::Ace;
using namespace OHOS::Ace::NG;

class RenderTreeGenerator {
public:
    void CreateRenderTree();

private:
    void CreateRenderNode(const RefPtr<UINode>& node, int32_t depth);
    void ProcessChildNodes(const RefPtr<UINode>& node, int32_t depth);
    void ProcessTextNode(const RefPtr<UINode>& node);
    void CreateRoot();

    void SetDepth(int depth);

    using NodeProcessor = void(RenderTreeGenerator::*)(const RefPtr<UINode>&);
    static const std::unordered_map<std::string, NodeProcessor> nodeProcessors_;
    std::list<std::list<RenderObject>> objLists_ = {};
    int curDepth_ = 0;
    int lastDepth_ = 0;
};
} // namespace keels

#endif // RENDER_TREE_H 