#ifndef TNFRONTEND_RENDER_RENDERNODE_H
#define TNFRONTEND_RENDER_RENDERNODE_H

// #include <hilog/log.h>
#include <string>
#include <unordered_set>
#include <list>

#include "api/native_node_api.h"
#include "event/node_event_handler.h"
#include "general/constants.h"
#include "general/types.h"
#include "utility/utils.h"
#include "image_wrapper/image_loader.h"
#include "image_wrapper/image_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
class RenderNode : public NodeEventHandler, public std::enable_shared_from_this<RenderNode> {
public:
    RenderNode(NodeID id, Keels_ArkUI_NodeHandle handle);
    virtual ~RenderNode();
    void DisposeChildren();
    void DisposeEvents();
    void Dispose();
    void SetCommonAttributes(const CommonAttributes& attrs, const CommonAttributes& oldAttrs, bool isFirstSet);

    virtual NodeKind GetKind() const = 0;
    NodeID GetID() const;
    Keels_ArkUI_NodeHandle GetNodeHandle() const;
    void SetNodeHandle(Keels_ArkUI_NodeHandle handle);
    void* GetInnerUINodeHandle() const;

    virtual void SetStyle(const Style& style, bool isFirstSet); // update style if 'isFirstSet' is false
    virtual void UpdateLayout(const Layout& layout);
    void RefreshSubtreeOnPixelRatioChange();
    const Layout& GetLayout() const;
    virtual void FlushDirty() {};

    std::shared_ptr<RenderNode> GetParent() const;
    virtual void SetParent(const std::shared_ptr<RenderNode>& parent);
    const std::list<std::shared_ptr<RenderNode>>& GetChildren() const;
    virtual std::shared_ptr<RenderNode> GetChildAtIndex(size_t index) const;
    virtual void AddChild(const std::shared_ptr<RenderNode>& child);
    virtual void AddChildAtIndex(const std::shared_ptr<RenderNode>& child, size_t index);
    virtual void RemoveChild(const std::shared_ptr<RenderNode>& child);
    virtual void RemoveChildAtIndexes(const std::vector<size_t>& indexes);

protected:
    virtual void RefreshSelfOnPixelRatioChange();
    void SetLayout(const Layout& layout);
    void SetNativeWidth();
    void SetNativeHeight();
    void SetNativePosition();
    void SetNativePadding();
    const Style& GetStyle() const;
    std::list<std::shared_ptr<RenderNode>>& GetMutableChildren();

private:
    bool IsValidBorderRadius(const Style& style) const;
    bool IsValidBorderWidth(const Style& style) const;
    bool NeedToUpdateBorderRadius(const Style& style) const;
    bool NeedToUpdateBorderWidth(const Style& style) const;
    bool NeedToUpdateBorderColor(const Style& style) const;
    bool NeedToUpdateBorderStyle(const Style& style) const;
    bool NeedToUpdateMargin(const Style& style) const;
    bool SetBackgroundImage(const BackgroundImage& bgImg);
    void SetBackgroundImageSize(const Layout& layout);
    bool NeedToUpdateTransform(const Style& style) const;
    bool NeedToUpdateTransformOrigin(const Style& style) const;

    NodeID id_ = 0;
    Layout layout_ {};
    Keels_ArkUI_NodeHandle nodeHandle_ = nullptr;
    std::weak_ptr<RenderNode> parent_ {};
    std::list<std::shared_ptr<RenderNode>> children_ {};
    Style style_ {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_RENDERNODE_H
