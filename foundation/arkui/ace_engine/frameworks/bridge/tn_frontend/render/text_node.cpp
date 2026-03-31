#include "text_node.h"

#include <string>

#include "api/native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
TextNode::TextNode(NodeID id) : TextBaseNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_TEXT)) {}

NodeKind TextNode::GetKind() const
{
    return NodeKind::TEXT;
}

TextNode::~TextNode()
{
    if (GetNodeHandle() != nullptr) {
        NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING);
    }
}

void TextNode::LayoutAndPaint()
{
    UpdateGlobalFontSize();
    MeasureAndSetNodes();
    SetTextAlign();
    if (GetStyledString() != nullptr) {
        NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING);
        Keels_ArkUI_AttributeItem content = { .object = static_cast<void*>(GetStyledString()) };
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING, &content);
    }
    ReleaseObsoleteTypoResources();
}

void TextNode::MeasureAndSetNodes()
{
    InitStyledString();
    MeasureAndSetEachTextNode(attrs_);
    LayoutTypograpyh();
}
} // namespace OHOS::Ace::Framework::TNFrontend
