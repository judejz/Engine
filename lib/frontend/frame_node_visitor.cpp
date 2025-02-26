#include "frame_node_visitor.h"

#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/pipeline/base/element_register.h"
#include "flutter/lib/ui/painting.h"
#include "hilog/keels_log.h"

namespace keels {
const std::unordered_map<std::string, FrameNodeTreeVisitor::NodeProcessor>
    FrameNodeTreeVisitor::nodeProcessors_ = {
    {"Text", &FrameNodeTreeVisitor::VisitTextNode},
    // [TODO] other nodes
};

void FrameNodeTreeVisitor::Visit()
{
    auto rootNode = ElementRegister::GetInstance()->GetSpecificItemById<UINode>(0);
    VisitFrameNode(rootNode, 0);
    CreateRoot();
}

void FrameNodeTreeVisitor::VisitFrameNode(const RefPtr<UINode>& node, int32_t depth)
{
    VisitChildNodes(node, depth);
    SetDepth(depth);

    // Get the node's tag and process it using the map
    std::string tag = node->GetTag();
    LOGI("VisitFrameNode: depth: %{public}d, tag: %{public}s", depth, tag.c_str());
    auto it = nodeProcessors_.find(tag);
    if (it != nodeProcessors_.end()) {
        (this->*(it->second))(node); // Call the corresponding processor function
    } else {
        LOGI("Unknown node type: %{public}s", tag.c_str());
    }
}

void FrameNodeTreeVisitor::VisitChildNodes(const RefPtr<UINode>& node, int32_t depth)
{
    if (node->GetTag() == "Button") {
        return;
    }
    if (node->GetTag() == "JsView") {
        auto customNode = AceType::DynamicCast<CustomNode>(node);
        customNode->Render();
        LOGI("CustomView depth = %{public}d", depth);
        depth -= 1;
    }
    const auto &children = node->GetChildren();
    for (auto iter = children.begin(); iter != children.end(); ++iter) {
        LOGI("Create child");
        VisitFrameNode(*iter, depth + 1);
    }
}

void FrameNodeTreeVisitor::VisitTextNode(const RefPtr<UINode>& node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    // auto content = UtfUtils::Str16ToStr8(textLayoutProperty->GetContentValue());
    // auto fontSize = textLayoutProperty->GetFontSizeValue(Dimension(14.0f)).Value();
    // auto colorVal = textLayoutProperty->GetTextColorValue(OHOS::Ace::Color::BLACK).GetValue();
    auto textColor = keels::Color(static_cast<int32_t>(colorVal));
    TextAttributes textAttr = {
        UtfUtils::Str16ToStr8(textLayoutProperty->GetContentValue()),
        textLayoutProperty->GetFontSizeValue(Dimension(14.0f)).Value(),
        textLayoutProperty->GetTextColorValue(OHOS::Ace::Color::BLACK).GetValue(),
    }
    renderTreeGenerator_.CreateTextNode(textAttr);
    
    // [TODO]
    // auto paragraph = RenderParagraph(
    //     TextSpan(
    //     text: textString,
    //     style: TextStyle(
    //         fontSize: textFontSize,
    //         color: textColor,
    //     ),
    //     ),
    //     textDirection: TextDirection.ltr,
    // )
    // objLists[curDepth_].emplace_back(paragraph);
}

void FrameNodeTreeVisitor::VisitRoot()
{
    // [TODO]
}

void FrameNodeTreeVisitor::SetDepth(int depth)
{
    for (int index = objLists_.size(); index <= depth; ++index) {
        objLists.emplace_back({});
    }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels