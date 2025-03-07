#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "paragraph.h"
#include "flutter/lib/painting/text_span.h"
#include "flutter/lib/painting/text_style.h"

namespace keels {
const std::string _kText = "I polished up that handle so carefullee\nThat now I am the Ruler of the Queen's Navee!";

void _applyParentData(const std::vector<std::shared_ptr<RenderBox>>& inlineRenderBoxes, const std::shared_ptr<InlineSpan>& span) {
    int index = 0;
    std::shared_ptr<RenderBox> previousBox = nullptr;

    span->visitChildren([&](std::shared_ptr<InlineSpan> span) {
        if (span->getType() != SpanType::Widget) {
            return true; // Continue visiting children
        }

        auto box = inlineRenderBoxes[index];
        auto parentData = std::make_shared<TextParentData>();
        parentData->span = std::static_pointer_cast<PlaceholderSpan>(span);
        parentData->previousSibling = previousBox;
        box->parentData = parentData;

        if (previousBox) {
            auto previousParentData = std::static_pointer_cast<TextParentData>(previousBox->parentData);
            if (previousParentData) {
                previousParentData->nextSibling = box;
            }
        }

        index++;
        previousBox = box;
        return true; // Continue visiting children
    });
}

class RenderParagraphWithEmptySelectionBoxList : public RenderParagraph {
public:
    RenderParagraphWithEmptySelectionBoxList(
        std::shared_ptr<InlineSpan> text,
        TextDirection textDirection,
        TextSelection emptyListSelection
    ) : RenderParagraph(text, TextAlign::START, textDirection), emptyListSelection(emptyListSelection) {}

    TextSelection emptyListSelection;

    // [TODO] : 暂时不改为virtual
    // std::vector<TextBox> getBoxesForSelection(
    //     TextSelection selection,
    //     BoxHeightStyle boxHeightStyle,
    //     BoxWidthStyle boxWidthStyle
    // ) override {
    //     if (selection == emptyListSelection) {
    //         return {}; // Return an empty list
    //     }
    //     return RenderParagraph::getBoxesForSelection(selection, boxHeightStyle, boxWidthStyle);
    // }
};

class RenderParagraphWithEmptyBoxListForWidgetSpan : public RenderParagraph {
public:
    RenderParagraphWithEmptyBoxListForWidgetSpan(
        std::shared_ptr<InlineSpan> text,
        std::vector<std::shared_ptr<RenderBox>> children,
        TextDirection textDirection
    ) : RenderParagraph(text, TextAlign::START, textDirection, true, TextOverflow::CLIP, 1.0,
        TextScaler::noScaling(), -1, nullptr, nullptr, TextWidthBasis::PARENT, nullptr, children) {}

    // [TODO] : 暂时不改为virtual
    // std::vector<TextBox> getBoxesForSelection(
    //     TextSelection selection,
    //     BoxHeightStyle boxHeightStyle,
    //     BoxWidthStyle boxWidthStyle
    // ) override {
    //     auto span = getText()->getSpanForPosition(selection.getBase());
    //     if (span->getType() == SpanType::Widget) {
    //         return {}; // Continue visiting children
    //     }
    //     return RenderParagraph::getBoxesForSelection(selection, boxHeightStyle, boxWidthStyle);
    // }
};


} // namespace keels