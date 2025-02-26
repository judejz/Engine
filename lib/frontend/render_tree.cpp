#include "render_tree.h"

#include "hilog/keels_log.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "flutter/lib/ui/painting.h"

namespace keels {
const std::unordered_map<std::string, RenderTreeGenerator::NodeProcessor>
    RenderTreeGenerator::nodeProcessors_ = {
    {"Text", &RenderTreeGenerator::ProcessTextNode},
    // [TODO] other nodes
};

void RenderTreeGenerator::CreateRenderTree()
{
    auto rootNode = ElementRegister::GetInstance()->GetSpecificItemById<UINode>(0);
    CreateRenderNode(rootNode, 0);
    CreateRoot();
}

void RenderTreeGenerator::CreateRenderNode(const RefPtr<UINode>& node, int32_t depth)
{
    ProcessChildNodes(node, depth);
    SetDepth(depth);

    // Get the node's tag and process it using the map
    std::string tag = node->GetTag();
    LOGI("CreateRenderNode: depth: %{public}d, tag: %{public}s", depth, tag.c_str());
    auto it = nodeProcessors_.find(tag);
    if (it != nodeProcessors_.end()) {
        (this->*(it->second))(node); // Call the corresponding processor function
    } else {
        LOGI("Unknown node type: %{public}s", tag.c_str());
    }
}

void RenderTreeGenerator::ProcessChildNodes(const RefPtr<UINode>& node, int32_t depth)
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
        CreateRenderNode(*iter, depth + 1);
    }
}

void RenderTreeGenerator::ProcessTextNode(const RefPtr<UINode>& node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    auto content = UtfUtils::Str16ToStr8(textLayoutProperty->GetContentValue());
    auto fontSize = textLayoutProperty->GetFontSizeValue(Dimension(14.0f)).Value();
    auto colorVal = textLayoutProperty->GetTextColorValue(OHOS::Ace::Color::BLACK).GetValue();
    LOGI("[ProcessTextNode] content:%{public}s, fontSize:%{public}f, colorVal:%{public}d", content, fontSize, colorVal);
    auto textColor = keels::Color(static_cast<int32_t>(colorVal));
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

void RenderTreeGenerator::CreateRoot()
{
    // [TODO]
}

void RenderTreeGenerator::SetDepth(int depth)
{
    for (int index = objLists_.size(); index <= depth; ++index) {
        objLists.emplace_back({});
    }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels