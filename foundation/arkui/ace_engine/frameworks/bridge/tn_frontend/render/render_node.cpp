#include "render_node.h"

#include <cstdint>

#include "general/constants.h"
#include "render_node_register.h"
#include "utility/image_utils.h"

namespace OHOS::Ace::Framework::TNFrontend {
RenderNode::RenderNode(NodeID id, Keels_ArkUI_NodeHandle handle) : id_(id), nodeHandle_(handle) {}

RenderNode::~RenderNode()
{
    if (nodeHandle_ != nullptr) {
        NativeNodeApi::DisposeNode(nodeHandle_);
        nodeHandle_ = nullptr;
    }
}

void RenderNode::DisposeChildren()
{
    auto size = children_.size();
    size_t disposedCnt = 0;
    while (!children_.empty()) {
        if (disposedCnt > size) {
            // [NOTICE] children are not fully detached!
            OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                "[RenderNode::DisposeChildren] failed to detach all children, leak occurs, node kind:%{public}d, "
                "id:%{public}zu",
                GetKind(), GetID());
            break;
        }
        auto childIt = children_.begin();
        if ((*childIt) != nullptr) {
            (*childIt)->Dispose();
        }
        ++disposedCnt;
    }
}

void RenderNode::DisposeEvents()
{
    for (auto& [eventKind, _] : registeredEvents_) {
        auto [arkEventTy, valid] = EventFactory::GetInstance().ToArkUIEventType(eventKind);
        if (!valid) {
            continue;
        }
        NativeNodeApi::UnregisterNodeEvent(nodeHandle_, arkEventTy);
    }
    NativeNodeApi::RemoveNodeEventReceiver(nodeHandle_, EventReceiver::ReceiveEvent);
    for (auto& [_, recognizerPair] : registeredGestures_) {
        NativeGestureApi::RemoveGestureFromNode(nodeHandle_, recognizerPair.first);
        NativeGestureApi::Dispose(recognizerPair.first);
    }
    registeredEvents_.clear();
    registeredGestures_.clear();
}

void RenderNode::Dispose()
{
    DisposeChildren();
    TNFrontend::RenderNodeRegister::UnregisterRenderNode(shared_from_this());
    DisposeEvents();
    auto parent = GetParent();
    if (parent != nullptr) {
        parent->RemoveChild(shared_from_this());
    }
}

void RenderNode::SetCommonAttributes(const CommonAttributes& attrs, const CommonAttributes& oldAttrs, bool isFirstSet)
{
    if (isFirstSet || oldAttrs.pointerEvents != attrs.pointerEvents) {
        auto hitTestMode = attrs.pointerEvents == PointerEvents::NONE ? KEELS_ARKUI_HIT_TEST_MODE_NONE
                                                                      : KEELS_ARKUI_HIT_TEST_MODE_DEFAULT;
        auto item = Utils::GetAttributeItemByNumberValue(hitTestMode);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_HIT_TEST_BEHAVIOR, &item);
    }
    if (isFirstSet || oldAttrs.accessibilityText != attrs.accessibilityText) {
        if (attrs.accessibilityText != "") {
            Keels_ArkUI_AttributeItem item = { .string = attrs.accessibilityText.c_str() };
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ACCESSIBILITY_TEXT, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_ACCESSIBILITY_TEXT);
        }
    }
    if ((isFirstSet && attrs.mode != AccessibilityMode::AUTO) || oldAttrs.mode != attrs.mode) {
        auto item = Utils::GetAttributeItemByNumberValue(attrs.mode);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ACCESSIBILITY_MODE, &item);
    }
    if (isFirstSet || oldAttrs.role != attrs.role) {
        if (attrs.role != AccessibilityRole::NONE) {
            auto item = Utils::GetAttributeItemByNumberValue(Utils::ConvertToArkUINodeType(attrs.role));
            NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ACCESSIBILITY_ROLE, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(GetNodeHandle(), KEELS_NODE_ACCESSIBILITY_ROLE);
        }
    }
}

NodeID RenderNode::GetID() const
{
    return id_;
}

Keels_ArkUI_NodeHandle RenderNode::GetNodeHandle() const
{
    return nodeHandle_;
}

void RenderNode::SetNodeHandle(Keels_ArkUI_NodeHandle handle)
{
    nodeHandle_ = handle;
}

void* RenderNode::GetInnerUINodeHandle() const
{
    // [NOTICE] confirm that the pointer offset calculation conforms to memory layout of Keels_ArkUI_NodeHandle.
    return nodeHandle_ == nullptr ? nullptr : *(reinterpret_cast<void**>(nodeHandle_) + 1);
}

std::shared_ptr<RenderNode> RenderNode::GetParent() const
{
    return parent_.lock();
}

void RenderNode::SetParent(const std::shared_ptr<RenderNode>& parent)
{
    parent_ = parent;
}

const std::list<std::shared_ptr<RenderNode>>& RenderNode::GetChildren() const
{
    return children_;
}

std::shared_ptr<RenderNode> RenderNode::GetChildAtIndex(size_t index) const
{
    if (index >= children_.size()) {
        return nullptr;
    }
    auto it = children_.begin();
    std::advance(it, index);
    return *it;
}

void RenderNode::AddChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        // [TOOD] warn log
        return;
    }
    child->SetParent(shared_from_this());
    children_.emplace_back(child);
    NativeNodeApi::AddChild(GetNodeHandle(), child->GetNodeHandle());
}

void RenderNode::AddChildAtIndex(const std::shared_ptr<RenderNode>& child, size_t index)
{
    if (!child) {
        // [TOOD] warn log
        return;
    }
    child->SetParent(shared_from_this());
    if (index >= children_.size()) {
        children_.emplace_back(child);
    } else {
        auto it = children_.begin();
        std::advance(it, index);
        children_.insert(it, child);
    }
    NativeNodeApi::AddChildAtIndex(GetNodeHandle(), child->GetNodeHandle(), static_cast<int32_t>(index));
}

void RenderNode::RemoveChild(const std::shared_ptr<RenderNode>& child)
{
    if (!child) {
        // [TOOD] warn log
        return;
    }
    auto it = std::find(children_.begin(), children_.end(), child);
    if (it != children_.end()) {
        NativeNodeApi::RemoveChild(nodeHandle_, child->GetNodeHandle());
        child->SetParent(nullptr);
        children_.erase(it);
    }
}

void RenderNode::RemoveChildAtIndexes(const std::vector<size_t>& indexes)
{
    if (indexes.empty()) {
        // [TOOD] warn log
        return;
    }
    std::vector<size_t> sortedIndexes = indexes;
    std::sort(sortedIndexes.begin(), sortedIndexes.end());
    auto it = children_.begin();
    size_t curIndex = 0;
    for (auto deleteIndex : sortedIndexes) {
        std::advance(it, deleteIndex - curIndex);
        if (it != children_.end()) {
            NativeNodeApi::RemoveChild(nodeHandle_, (*it)->GetNodeHandle());
            (*it)->SetParent(nullptr);
            it = children_.erase(it);
            curIndex = deleteIndex + 1;
        } else {
            break;
        }
    }
}

void RenderNode::SetStyle(const Style& style, bool isFirstSet)
{
    if (nodeHandle_ == nullptr) {
        return;
    }
    // border radius
    if (isFirstSet || NeedToUpdateBorderRadius(style)) {
        if (IsValidBorderRadius(style)) {
            auto item = Utils::GetAttributeItemByNumberValue(style.borderTopLeftRadius, style.borderTopRightRadius,
                style.borderBottomLeftRadius, style.borderBottomRightRadius);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BORDER_RADIUS, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_BORDER_RADIUS);
        }
    }
    // border width
    if (isFirstSet || NeedToUpdateBorderWidth(style)) {
        if (IsValidBorderWidth(style)) {
            // to make sure width is not less than 1px, ceil all border width, for example 1.2px will be ceiled to 2px
            auto borderTopWidth = Utils::PXToVP(std::ceil(Utils::VPToPX(style.borderTopWidth)));
            auto borderRightWidth = Utils::PXToVP(std::ceil(Utils::VPToPX(style.borderRightWidth)));
            auto borderBottomWidth = Utils::PXToVP(std::ceil(Utils::VPToPX(style.borderBottomWidth)));
            auto borderLeftWidth = Utils::PXToVP(std::ceil(Utils::VPToPX(style.borderLeftWidth)));
            auto item = Utils::GetAttributeItemByNumberValue(
                borderTopWidth, borderRightWidth, borderBottomWidth, borderLeftWidth);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BORDER_WIDTH, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_BORDER_WIDTH);
        }
    }
    // border color
    if (isFirstSet || NeedToUpdateBorderColor(style)) {
        auto item = Utils::GetAttributeItemByNumberValue(
            style.borderTopColor, style.borderRightColor, style.borderBottomColor, style.borderLeftColor);
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BORDER_COLOR, &item);
    }
    // border style
    if ((isFirstSet || NeedToUpdateBorderStyle(style))) {
        auto item = Utils::GetAttributeItemByNumberValue(
            style.borderTopStyle, style.borderRightStyle, style.borderBottomStyle, style.borderRightStyle);
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BORDER_STYLE, &item);
    }
    // background image
    bool hasBgImg = false;
    if ((isFirstSet && style_.backgroundImage.kind != BackgroundImageKind::NONE) ||
        style_.backgroundImage != style.backgroundImage) {
        hasBgImg = SetBackgroundImage(style.backgroundImage);
    }
    // background color, skip if background image is set
    if (isFirstSet || style_.backgroundColor != style.backgroundColor) {
        if (!hasBgImg) {
            auto bgColorItem = Utils::GetAttributeItemByNumberValue(style.backgroundColor);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BACKGROUND_COLOR, &bgColorItem);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_BACKGROUND_COLOR);
        }
    }
    // opacity
    if (isFirstSet || style_.opacity != style.opacity) {
        if (!std::isnan(style.opacity)) {
            auto opacityItem = Utils::GetAttributeItemByNumberValue(style.opacity);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_OPACITY, &opacityItem);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_OPACITY);
        }
    }
    // zindex
    if (isFirstSet || style_.zIndex != style.zIndex) {
        auto zIndexItem = Utils::GetAttributeItemByNumberValue(style.zIndex);
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_Z_INDEX, &zIndexItem);
    }
    if (isFirstSet || NeedToUpdateMargin(style)) {
        if (GetParent() && GetParent()->GetKind() == NodeKind::SWIPER) {
            auto item = Utils::GetAttributeItemByNumberValue(
                style.marginTop, style.marginRight, style.marginBottom, style.marginLeft);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_MARGIN, &item);
        } else if (!isFirstSet) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_MARGIN);
        }
    }
    if (isFirstSet || style_.blur != style.blur) {
        if (std::isnan(style.blur)) {
            if (!isFirstSet) {
                NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_BLUR);
            }
        } else {
            auto item = Utils::GetAttributeItemByNumberValue(style.blur);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_BLUR, &item);
        }
    }
    // transform
    if (isFirstSet || NeedToUpdateTransform(style)) {
        if (style.transform.size() != TRANSFORM_ARRAY_SIZE) {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_TRANSFORM);
        } else {
            auto item =
                Utils::GetAttributeItemByNumberValue(style.transform[static_cast<size_t>(TransformMatrixIdx::M11)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M12)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M13)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M14)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M21)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M22)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M23)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M24)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M31)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M32)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M33)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M34)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M41)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M42)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M43)],
                    style.transform[static_cast<size_t>(TransformMatrixIdx::M44)]);
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_TRANSFORM, &item);
        }
    }
    // transformOrigin
    if (isFirstSet || NeedToUpdateTransformOrigin(style)) {
        Keels_ArkUI_NumberValue arkUI_NumberValue[6] = {};
        Keels_ArkUI_AttributeItem item = { arkUI_NumberValue, 6 };
        // only support px,py
        arkUI_NumberValue[3].f32 = style.transformOrigin.px;
        arkUI_NumberValue[4].f32 = style.transformOrigin.py;
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_TRANSFORM_CENTER, &item);
    }
    // visibility
    if ((isFirstSet && style.visibility != Visibility::VISIBLE) || style_.visibility != style.visibility) {
        auto visibleItem = Utils::GetAttributeItemByNumberValue(style.visibility);
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_VISIBILITY, &visibleItem);
    }

    // overflow: hidden/visible
    if (isFirstSet || style_.overflow != style.overflow) {
        auto item = Utils::GetAttributeItemByNumberValue(
            style.overflow == Overflow::HIDDEN || style.overflow == Overflow::SCROLL);
        NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_CLIP, &item);
    }
    style_ = style;
}

void RenderNode::UpdateLayout(const Layout& layout)
{
    SetBackgroundImageSize(layout);
    if (layout_.width != layout.width) {
        layout_.width = layout.width;
        SetNativeWidth();
    }
    if (layout_.height != layout.height) {
        layout_.height = layout.height;
        SetNativeHeight();
    }
    if (!(GetParent() && GetParent()->GetKind() == NodeKind::SWIPER)) {
        if (layout_.left != layout.left || layout_.top != layout.top) {
            layout_.left = layout.left;
            layout_.top = layout.top;
            SetNativePosition();
        }
    }
    if (layout_.paddingTop != layout.paddingTop || layout_.paddingRight != layout.paddingRight ||
        layout_.paddingBottom != layout.paddingBottom || layout_.paddingLeft != layout.paddingLeft) {
        layout_.paddingTop = layout.paddingTop;
        layout_.paddingRight = layout.paddingRight;
        layout_.paddingBottom = layout.paddingBottom;
        layout_.paddingLeft = layout.paddingLeft;
    }
}

void RenderNode::RefreshSubtreeOnPixelRatioChange()
{
    RefreshSelfOnPixelRatioChange();
    for (const auto& child : children_) {
        if (child) {
            child->RefreshSubtreeOnPixelRatioChange();
        }
    }
}

void RenderNode::RefreshSelfOnPixelRatioChange()
{
    // Default pixel-ratio refresh only needs to re-apply background image sizing.
    if (style_.backgroundImage.kind != BackgroundImageKind::PIC) {
        return;
    }
    auto item = Utils::GetAttributeItemByNumberValue(layout_.width, layout_.height);
    NativeNodeApi::SetAttribute(nodeHandle_, NODE_BACKGROUND_IMAGE_SIZE, &item);
}

const Layout& RenderNode::GetLayout() const
{
    return layout_;
}

void RenderNode::SetLayout(const Layout& layout)
{
    layout_ = layout;
    SetNativeWidth();
    SetNativeHeight();
    SetNativePosition();
    SetNativePadding();
}

void RenderNode::SetNativeWidth()
{
    auto item = Utils::GetAttributeItemByNumberValue(layout_.width);
    NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_WIDTH, &item);
}

void RenderNode::SetNativeHeight()
{
    auto item = Utils::GetAttributeItemByNumberValue(layout_.height);
    NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_HEIGHT, &item);
}

void RenderNode::SetNativePosition()
{
    auto item = Utils::GetAttributeItemByNumberValue(layout_.left, layout_.top);
    NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_POSITION, &item);
}

void RenderNode::SetNativePadding()
{
    /**
     * [TODO] Fix Text Measurement Issue with Padding and Border
     * The text measurement does not handle the relationship between padding and border. Currently, there are issues in
     * both the Android and THK processes. Due to the involvement of many business aspects, we will make this
     * modification for now.
     */
    float paddingTop = layout_.paddingTop;
    float paddingRight = layout_.paddingRight;
    float paddingBottom = layout_.paddingBottom;
    float paddingLeft = layout_.paddingLeft;
    if (GetKind() == NodeKind::TEXT) {
        paddingTop =
            std::isnan(paddingTop)
                ? paddingTop
                : std::max(0.0f, paddingTop - (std::isnan(style_.borderTopWidth) ? 0.0f : style_.borderTopWidth));
        paddingRight =
            std::isnan(paddingRight)
                ? paddingRight
                : std::max(0.0f, paddingRight - (std::isnan(style_.borderRightWidth) ? 0.0f : style_.borderRightWidth));
        paddingBottom =
            std::isnan(paddingBottom)
                ? paddingBottom
                : std::max(
                      0.0f, paddingBottom - (std::isnan(style_.borderBottomWidth) ? 0.0f : style_.borderBottomWidth));
        paddingLeft =
            std::isnan(paddingLeft)
                ? paddingLeft
                : std::max(0.0f, paddingLeft - (std::isnan(style_.borderLeftWidth) ? 0.0f : style_.borderLeftWidth));
    }
    auto item = Utils::GetAttributeItemByNumberValue(paddingTop, paddingRight, paddingBottom, paddingLeft);
    NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_PADDING, &item);
}

const Style& RenderNode::GetStyle() const
{
    return style_;
}

std::list<std::shared_ptr<RenderNode>>& RenderNode::GetMutableChildren()
{
    return children_;
}

bool RenderNode::IsValidBorderRadius(const Style& style) const
{
    return style.borderTopLeftRadius > 0.0f || style.borderTopRightRadius > 0.0f ||
           style.borderBottomRightRadius > 0.0f || style.borderBottomLeftRadius > 0.0f;
}

bool RenderNode::IsValidBorderWidth(const Style& style) const
{
    return style.borderTopWidth > 0.0f || style.borderRightWidth > 0.0f || style.borderBottomWidth > 0.0f ||
           style.borderLeftWidth > 0.0f;
}

bool RenderNode::NeedToUpdateBorderRadius(const Style& style) const
{
    return (!std::isnan(style.borderTopLeftRadius) && style_.borderTopLeftRadius != style.borderTopLeftRadius) ||
           (!std::isnan(style.borderTopRightRadius) && style_.borderTopRightRadius != style.borderTopRightRadius) ||
           (!std::isnan(style.borderBottomRightRadius) &&
               style_.borderBottomRightRadius != style.borderBottomRightRadius) ||
           (!std::isnan(style.borderBottomLeftRadius) && style_.borderBottomLeftRadius != style.borderBottomLeftRadius);
}

bool RenderNode::NeedToUpdateBorderWidth(const Style& style) const
{
    return (!std::isnan(style.borderTopWidth) && style_.borderTopWidth != style.borderTopWidth) ||
           (!std::isnan(style.borderRightWidth) && style_.borderRightWidth != style.borderRightWidth) ||
           (!std::isnan(style.borderBottomWidth) && style_.borderBottomWidth != style.borderBottomWidth) ||
           (!std::isnan(style.borderLeftWidth) && style_.borderLeftWidth != style.borderLeftWidth);
}

bool RenderNode::NeedToUpdateBorderColor(const Style& style) const
{
    return style_.borderTopColor != style.borderTopColor || style_.borderRightColor != style.borderRightColor ||
           style_.borderBottomColor != style.borderBottomColor || style_.borderLeftColor != style.borderLeftColor;
}

bool RenderNode::NeedToUpdateBorderStyle(const Style& style) const
{
    return style_.borderTopStyle != style.borderTopStyle || style_.borderRightStyle != style.borderRightStyle ||
           style_.borderBottomStyle != style.borderBottomStyle || style_.borderLeftStyle != style.borderLeftStyle;
}

bool RenderNode::NeedToUpdateMargin(const Style& style) const
{
    return style_.marginTop != style.marginTop || style_.marginRight != style.marginRight ||
           style_.marginBottom != style.marginBottom || style_.marginLeft != style.marginLeft;
}

bool RenderNode::SetBackgroundImage(const BackgroundImage& bgImg)
{
    switch (bgImg.kind) {
        case BackgroundImageKind::PIC: {
            auto parsedSrc = ImageUtils::ParseImageSrc(bgImg.src, ImageUtils::GetAssetsPath());
            ImageLoader::LoadImage(
                { .url = parsedSrc, .nodeHandle = GetNodeHandle(), .attributeType = KEELS_NODE_BACKGROUND_IMAGE },
                [weakNode = weak_from_this(), src = parsedSrc](const ImageCallbackInfo& result) mutable {
                    auto node = weakNode.lock();
                    if (node == nullptr || node->GetNodeHandle() == nullptr) {
                        return;
                    }
                    Keels_ArkUI_AttributeItem srcItem;
                    if (auto info = std::get_if<ResultImageInfo>(&result)) {
                        srcItem = { .object = info->resultDrawableDescriptor };
                    } else {
                        srcItem = { .string = src.c_str() };
                    }
                    NativeNodeApi::SetAttribute(node->GetNodeHandle(), KEELS_NODE_BACKGROUND_IMAGE, &srcItem);
                });
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_LINEAR_GRADIENT);
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_RADIAL_GRADIENT);
            return true;
        }
        case BackgroundImageKind::LINEAR_GRADIENT: {
            auto item = Utils::GetAttributeItemByNumberValue(bgImg.angle, bgImg.direction, 0 /* whether repeat */);
            Keels_ArkUI_ColorStop colorStop = { .colors = bgImg.colors.data(),
                .stops = const_cast<float*>(bgImg.stops.data()),
                .size = static_cast<int>(bgImg.colors.size()) };
            item.object = &colorStop;
            NativeNodeApi::SetAttribute(nodeHandle_, KEELS_NODE_LINEAR_GRADIENT, &item);
            return true;
        }
        case BackgroundImageKind::RADIAL_GRADIENT: {
            OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                "[RenderNode::SetBackgroundImage] Unsupported background image kind: radial gradient");
            return false;
        }
        default: {
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_BACKGROUND_IMAGE);
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_LINEAR_GRADIENT);
            NativeNodeApi::ResetAttribute(nodeHandle_, KEELS_NODE_RADIAL_GRADIENT);
        }
    }
    return false;
}

void RenderNode::SetBackgroundImageSize(const Layout& layout)
{
    if (style_.backgroundImage.kind != BackgroundImageKind::PIC) {
        return;
    }
    // [TODO] Temporarily use default background image size [100% 100%]
    if (layout_.width == layout.width && layout_.height == layout.height) {
        return;
    }
    auto item = Utils::GetAttributeItemByNumberValue(layout.width, layout.height);
    NativeNodeApi::SetAttribute(nodeHandle_, NODE_BACKGROUND_IMAGE_SIZE, &item);
}

bool RenderNode::NeedToUpdateTransform(const Style& style) const
{
    return style.transform.size() != TRANSFORM_ARRAY_SIZE ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M11)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M11)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M12)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M12)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M13)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M13)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M14)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M14)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M21)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M21)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M22)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M22)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M23)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M23)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M24)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M24)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M31)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M31)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M32)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M32)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M33)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M33)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M34)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M34)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M41)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M41)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M42)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M42)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M43)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M43)] ||
           style_.transform[static_cast<size_t>(TransformMatrixIdx::M44)] !=
               style.transform[static_cast<size_t>(TransformMatrixIdx::M44)];
}

bool RenderNode::NeedToUpdateTransformOrigin(const Style& style) const
{
    return style_.transformOrigin.px != style.transformOrigin.px ||
           style_.transformOrigin.py != style.transformOrigin.py;
}
} // namespace OHOS::Ace::Framework::TNFrontend
