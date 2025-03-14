#include "render_tree_generator.h"

#include <optional>
#include <string>
#include <type_traits>

#include "flutter/lib/rendering/binding.h"
#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/paragraph.h"
#include "flutter/lib/rendering/shifted_box.h"
#include "flutter/lib/rendering/view.h"
#include "flutter/lib/painting/box_decoration.h"
#include "flutter/lib/painting/text_span.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/widgets/scrollable.h"
#include "utils.h"

namespace keels {
void RenderTreeGenerator::CreateRoot() {
    FML_LOG(WARNING) << "RenderTreeGenerator::CreateRoot";
    if (root_ == nullptr) {
        root_ = &RenderingFlutterBinding::ensureInitialized();
    }

    // Create the root RenderObject with a white background and a positioned child
    auto color = std::make_shared<Color>(static_cast<int32_t>(0xFFFFFFFF));
    auto boxDecoration = std::make_shared<BoxDecoration>(color);
    auto positionedbox = std::make_shared<RenderPositionedBox>(objLists_[0][0]);
    auto decoratedBox = std::make_shared<RenderDecoratedBox>(boxDecoration, positionedbox);

    // Create the first RenderView with the root RenderObject
    auto firstView = new RenderView {
        decoratedBox,
        {},
        PlatformDispatcher::instance().implicitView(),
    };

    // Add the first RenderView to the RenderingFlutterBinding
    root_->addRenderView(*firstView);

    // Get the default RenderView (the first view in the list)
    auto defaultRenderView = root_->getRenderViews().front();
    if (defaultRenderView == nullptr) {
        FML_LOG(FATAL) << "default render view is not created";
    }

    // Attach the default RenderView to the root PipelineOwner
    defaultRenderView->attach(&root_->getRootPipelineOwner());

    // Prepare the initial frame for rendering
    defaultRenderView->prepareInitialFrame();

    // Schedule a frame to render the UI
    root_->scheduleFrame();

    // Clear the first list of objects after setup
    objLists_[0].clear();
}

void RenderTreeGenerator::CreateTextRenderNode(const TextAttributes& textAttr)
{
    FML_LOG(WARNING) << "[RenderTreeGenerator::CreateTextRenderNode] "
        << "content:" << textAttr.textStr
        << ", fontSize:" << textAttr.fontSize 
        << ", colorVal:" << textAttr.fontColor;
    auto textColor = keels::Color(static_cast<int32_t>(textAttr.fontColor));
    auto textStyle = std::make_shared<TextStyle>();
    textStyle->setFontSize(textAttr.fontSize);
    textStyle->setColor(textColor);

    auto textSpan = std::make_shared<TextSpan>();
    textSpan->setText(std::string{textAttr.textStr});
    textSpan->setStyle(textStyle);

    auto paragraph = std::make_shared<RenderParagraph>(textSpan);
    paragraph->setTextDirection(TextDirection::RTL); // [TODO] support later

    objLists_[curDepth_].emplace_back(paragraph);
}

void RenderTreeGenerator::CreateFlexRenderNode(const FlexAttributes& flexAttr)
{
    FML_LOG(WARNING) << "[RenderTreeGenerator::CreateFlexRenderNode] "
        << "isColumn:" << flexAttr.isColumn
        << ", width:" << flexAttr.width
        << ", height:" << flexAttr.height
        << ", backgroundColor:" << flexAttr.backgroundColor
        << ", flexAlignType:" << static_cast<uint32_t>(flexAttr.flexAlignType);
    auto renderFlex = std::make_shared<RenderFlex>();
    auto axis = flexAttr.isColumn ? Axis::VERTICAL : Axis::HORIZONTAL;
    auto mainAxisAlignment = Utils::ConvertToMainAxisAlign(flexAttr.flexAlignType);
    renderFlex->setDirection(axis);
    renderFlex->setTextDirection(TextDirection::LTR); // [TODO] support later
    renderFlex->setMainAxisAlignment(mainAxisAlignment);

    std::vector<std::shared_ptr<RenderBox>> subComponentList{};
    for (auto& obj : objLists_[lastDepth_]) {
        assert(obj != nullptr);
        // [TODO] support a getKind method for RenderObject
        // handle flexible children
        // if (obj->GetKind() == RenderObjectKind::_RenderScrollSemantics) {
        //     renderFlex->setupParentData(*obj);
        //     auto parentData = std::static_pointer_cast<FlexParentData>(obj->parentData);
        //     parentData->flex = 1;
        // }
        subComponentList.emplace_back(obj);
    }
    renderFlex->addAll(subComponentList);

    auto bgColor = std::make_shared<Color>(static_cast<int32_t>(flexAttr.backgroundColor));
    auto boxDecoration = std::make_shared<BoxDecoration>(bgColor);
    auto decoratedBox = std::make_shared<RenderDecoratedBox>(boxDecoration, renderFlex);

    auto constrainedBox = new RenderConstrainedBox{
        decoratedBox,
        BoxConstraints::tightFor(flexAttr.width, flexAttr.height),
    };
    objLists_[curDepth_].emplace_back(constrainedBox);
    objLists_[lastDepth_].clear();
}

void RenderTreeGenerator::SetDepth(int depth)
{
    for (int index = objLists_.size(); index <= depth; ++index) {
        objLists_.emplace_back(std::vector<std::shared_ptr<RenderBox>>{});
    }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels