#include "render_tree_generator.h"

#include "flutter/lib/rendering/paragraph.h"
#include "flutter/lib/painting/text_span.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/ui/painting.h"

namespace keels {
void RenderTreeGenerator::CreateTextRenderNode(const TextAttributes& textAttr)
{
    FML_LOG(WARNING) << "[RenderTreeGenerator::CreateTextRenderNode] "
        << "content:" << textAttr.textStr
        << ", fontSize:" << textAttr.fontSize 
        << ", colorVal:" << textAttr.fontColor;
    auto textColor = keels::Color(static_cast<int32_t>(textAttr.fontColor));
    TextStyle textStyle = {};
    textStyle.setFontSize(textAttr.fontSize);
    textStyle.setColor(textColor);

    TextSpan textSpan = {};
    textSpan.setText(std::string{textAttr.textStr});
    textSpan.setStyle(std::optional<std::shared_ptr<TextStyle>>{&textStyle});

    RenderParagraph paragraph = {std::shared_ptr<InlineSpan>{&textSpan}};
    paragraph.setTextDirection(TextDirection::LTR);

    FML_LOG(WARNING) << "[RenderTreeGenerator::CreateTextRenderNode] "
        << "paragraph.getTextDirection:" << static_cast<std::underlying_type_t<TextDirection>>(paragraph.getTextDirection());
    objLists_[curDepth_].emplace_back(paragraph);
}

void RenderTreeGenerator::SetDepth(int depth)
{
    for (int index = objLists_.size(); index <= depth; ++index) {
        objLists_.emplace_back(std::list<RenderObject>{});
    }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels