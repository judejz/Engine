#include "frame_node_visitor.h"

#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/pipeline/base/element_register.h"
#include "hilog/keels_log.h"

namespace keels {
const std::unordered_map<std::string, FrameNodeTreeVisitor::NodeProcessor>
    FrameNodeTreeVisitor::nodeProcessors_ = {
    {"Text", &FrameNodeTreeVisitor::VisitTextNode},
    {"Column", &FrameNodeTreeVisitor::VisitColumnNode},
    {"Row", &FrameNodeTreeVisitor::VisitRowNode},
    // [TODO] other nodes
};

void FrameNodeTreeVisitor::Visit()
{
    auto rootNode = ElementRegister::GetInstance()->GetSpecificItemById<UINode>(0);
    VisitFrameNode(rootNode, 0);
    VisitRoot();
}

void FrameNodeTreeVisitor::VisitFrameNode(const RefPtr<UINode>& node, int32_t depth)
{
    VisitChildNodes(node, depth);
    renderTreeGenerator_.SetDepth(depth);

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
    auto content = UtfUtils::Str16ToStr8(textLayoutProperty->GetContentValue());
    auto fontSize = textLayoutProperty->GetFontSizeValue(Dimension(14.0f)).Value();
    auto colorVal = textLayoutProperty->GetTextColorValue(OHOS::Ace::Color::BLACK).GetValue();
    TextAttributes textAttr = {
        content.c_str(),
        fontSize,
        colorVal,
    };
    renderTreeGenerator_.CreateTextRenderNode(textAttr);
}

FlexAttributes FrameNodeTreeVisitor::VisitFlexNode(const RefPtr<UINode> &node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto layoutProperty = frameNode->GetLayoutProperty();
    std::optional<CalcLength> height = std::nullopt;
    std::optional<CalcLength> width = std::nullopt;
    auto& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    if (layoutConstraint && layoutConstraint->selfIdealSize) {
        height = layoutConstraint->selfIdealSize->Height();
        width = layoutConstraint->selfIdealSize->Width();
    }
    double userWidth = std::numeric_limits<double>::max();
    double userHeight = std::numeric_limits<double>::max();
    if (height) {
        userHeight = height->GetDimension().Value();
    }
    if (width) {
        userWidth = width->GetDimension().Value();
    }
    auto linearLayoutProperty = frameNode->GetLayoutProperty<LinearLayoutProperty>();
    auto mainAxisAlign = linearLayoutProperty->GetMainAxisAlignValue(FlexAlign::CENTER);
    return FlexAttributes {
        .width = userWidth,
        .height = userHeight,
        .backgroundColor = 0, // [TODO] support later
        .flexAlignType = static_cast<uint8_t>(mainAxisAlign),
    };
}

void FrameNodeTreeVisitor::VisitColumnNode(const RefPtr<UINode> &node)
{
    auto attr = VisitFlexNode(node);
    renderTreeGenerator_.CreateFlexRenderNode(attr);
}

void FrameNodeTreeVisitor::VisitRowNode(const RefPtr<UINode> &node)
{
    auto attr = VisitFlexNode(node);
    attr.isColumn = false;
    renderTreeGenerator_.CreateFlexRenderNode(attr);
}

void FrameNodeTreeVisitor::VisitRoot()
{
    renderTreeGenerator_.CreateRoot();
}
} // namespace keels