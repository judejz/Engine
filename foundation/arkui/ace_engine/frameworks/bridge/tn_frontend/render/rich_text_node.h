#ifndef TNFRONTEND_RENDER_RICHTEXTNODE_H
#define TNFRONTEND_RENDER_RICHTEXTNODE_H

#include "image_node.h"
#include "render_node.h"
#include "text_base_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
class RichTextNode : public TextBaseNode {
public:
    RichTextNode(NodeID id);
    ~RichTextNode();

    NodeKind GetKind() const override;

    void SetTextAttributes(TextAttributes& attrs, bool isFirstSet) override;
    void Register(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id, const EventCallback& cb,
        std::shared_ptr<EventParam> params = nullptr) override;
    void Unregister(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id) override;

    void SetRequestLayoutCallback(const std::shared_ptr<std::function<void()>>& cb);

private:
    void MeasureAndSetNodes() override;
    TextAttributes CombineTextAttributes(const Node& node);
    Keels_ArkUI_NodeHandle GetChildTextHandle() override;
    void LayoutAndPaint() override;
    void MeasureAndSetEachImage(std::shared_ptr<ImageNode>& imageNode, Node& node);
    void ComputeImagePlaceHolderPosition(
        const Layout& styleRef, Keels_Drawing_PlaceholderSpan& placeholder, Node& node);
    void PaintImages();
    void CreateImgNode(const std::string& src);
    void RegisterRichTextImgEvent();

    Keels_ArkUI_NodeHandle childTextHandle_ = nullptr;
    std::shared_ptr<std::function<void()>> requestLayoutCb_ = nullptr;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_RICHTEXTNODE_H