#include "render_tree_generator.h"

#include <optional>
#include <string>

#include "flutter/lib/rendering/box.h"
#include "flutter/lib/rendering/binding.h"
#include "flutter/lib/rendering/paragraph.h"
#include "flutter/lib/rendering/view.h"
#include "flutter/lib/painting/text_span.h"
#include "flutter/lib/painting/text_style.h"
#include "flutter/lib/ui/painting.h"

namespace keels {
void RenderTreeGenerator::CreateRoot() {
    FML_LOG(WARNING) << "RenderTreeGenerator::CreateRoot";
    if (root_ == nullptr) {
        root_.reset(RenderingFlutterBinding::ensureInitialized());
    }

    // [TODO] If necessary: 
    // Create the root RenderObject with a white background and a positioned child
    // RenderBox rootRenderObject = RenderDecoratedBox(
    //     decoration: const BoxDecoration(color: Color(0xFFFFFFFF)),
    //     child: RenderPositionedBox(
    //       child: objLists_[0][0] as RenderBox,
    //     ));

    auto firstView = new RenderView {
        std::shared_ptr<RenderBox>{objLists_[0][0]},
        {},
        PlatformDispatcher::instance().implicitView(),
    };
    // // Create the first RenderView with the root RenderObject
    // RenderView firstView = RenderView(
    //     view: RendererBinding.instance.platformDispatcher.implicitView!,
    //     child: rootRenderObject);

    root_->addRenderView(*firstView);
    // // Add the first RenderView to the RenderingFlutterBinding
    // (root! as RenderingFlutterBinding).addRenderView(firstView);

    auto defaultRenderView = root_->renderViews.begin()->second;
    if (defaultRenderView == nullptr) {
        FML_LOG(FATAL) << "default render view is not created";
    }
    // // Get the default RenderView (the first view in the list)
    // final defaultRenderView =
    //     (root! as RenderingFlutterBinding).renderViews.first;

    defaultRenderView->attach(&root_->_rootPipelineOwner);
    // // Attach the default RenderView to the root PipelineOwner
    // defaultRenderView
    //     .attach((root! as RenderingFlutterBinding).rootPipelineOwner);

    defaultRenderView->prepareInitialFrame();
    // // Prepare the initial frame for rendering
    // defaultRenderView.prepareInitialFrame();

    FML_LOG(WARNING) << "Schedule frame";
    static_cast<SchedulerBinding*>(root_.get())->scheduleFrame();
    // // Schedule a frame to render the UI
    // (root! as RenderingFlutterBinding).scheduleFrame();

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
    auto textStyle = new TextStyle{};
    textStyle->setFontSize(textAttr.fontSize);
    textStyle->setColor(textColor);

    auto textSpan = new TextSpan{};
    textSpan->setText(std::string{textAttr.textStr});
    textSpan->setStyle(std::optional<std::shared_ptr<TextStyle>>{textStyle});

    auto paragraph = new RenderParagraph{std::shared_ptr<InlineSpan>{textSpan}};
    paragraph->setTextDirection(TextDirection::LTR);

    FML_LOG(WARNING) << "[RenderTreeGenerator::CreateTextRenderNode] "
        << "paragraph.getTextDirection:" << static_cast<std::underlying_type_t<TextDirection>>(paragraph->getTextDirection());
    objLists_[curDepth_].emplace_back(static_cast<RenderBox*>(paragraph));
}

void RenderTreeGenerator::SetDepth(int depth)
{
    for (int index = objLists_.size(); index <= depth; ++index) {
        objLists_.emplace_back(std::vector<RenderBox*>{});
    }
    lastDepth_ = curDepth_;
    curDepth_ = depth;
}
} // namespace keels