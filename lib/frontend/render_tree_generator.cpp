#include "render_tree_generator.h"

#include "flutter/lib/ui/painting.h"

namespace keels {
void RenderTreeGenerator::CreateTextNode(const TextAttributes& textAttr)
{
    FML_LOG(WARNING)
        << "[ProcessTextNode] content:" << textAttr.textStr
        << ", fontSize:" << textAttr.fontSize 
        << ", colorVal:" << textAttr.fontColor;
    // auto textColor = keels::Color(static_cast<int32_t>(textAttr.fontColor));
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

void RenderTreeGenerator::SetDepth(int depth)
{
    // for (int index = objLists_.size(); index <= depth; ++index) {
    //     objLists.emplace_back({});
    // }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels