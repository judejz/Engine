#include "rich_text_node.h"

#include <native_drawing/drawing_font_collection.h>
#include <regex>
#include <string>

#include "api/native_node_api.h"
#include "arkui_wrapper/drawable_descriptor_wrapper.h"
#include "image_wrapper/image_loader.h"
#include "image_wrapper/image_wrapper.h"
#include "render_node_register.h"
#include "third_party/nlohmann/json.hpp"
#include "utility/image_info_cache.h"
#include "utility/image_utils.h"

namespace OHOS::Ace::Framework::TNFrontend {
RichTextNode::RichTextNode(NodeID id) : TextBaseNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_STACK))
{
    childTextHandle_ = NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_TEXT);
    NativeNodeApi::AddChild(GetNodeHandle(), childTextHandle_);
}

RichTextNode::~RichTextNode()
{
    if (childTextHandle_) {
        NativeNodeApi::ResetAttribute(childTextHandle_, KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING);
        NativeNodeApi::RemoveChild(GetNodeHandle(), childTextHandle_);
        NativeNodeApi::DisposeNode(childTextHandle_);
    }
}

NodeKind RichTextNode::GetKind() const
{
    return NodeKind::RICH_TEXT;
}

void RichTextNode::SetTextAttributes(TextAttributes& attrs, bool isFirstSet)
{
    if (attrs.nodes != attrs_.nodes) {
        DisposeChildren();
        for (auto i = 0; i < attrs.nodes.size(); ++i) {
            if (attrs.nodes[i].type != "text") {
                CreateImgNode(attrs.nodes[i].src);
            }
        }
    }

    TextBaseNode::SetTextAttributes(attrs, isFirstSet);
    RegisterRichTextImgEvent();
}

void RichTextNode::LayoutAndPaint()
{
    UpdateGlobalFontSize();
    MeasureAndSetNodes();
    PaintImages();
    SetTextAlign();
    if (childTextHandle_ && GetStyledString() != nullptr) {
        NativeNodeApi::ResetAttribute(childTextHandle_, KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING);
        Keels_ArkUI_AttributeItem content = { .object = static_cast<void*>(GetStyledString()) };
        NativeNodeApi::SetAttribute(childTextHandle_, KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING, &content);
    }
    ReleaseObsoleteTypoResources();
}

void RichTextNode::MeasureAndSetNodes()
{
    InitStyledString();
    auto it = GetChildren().begin();
    for (auto& node : attrs_.nodes) {
        if (node.type == "text") {
            auto attrs = CombineTextAttributes(node);
            MeasureAndSetEachTextNode(attrs);
        } else if (node.type == "img") {
            auto imageNode = std::static_pointer_cast<ImageNode>(*it);
            MeasureAndSetEachImage(imageNode, node);
            it++;
        }
    }
    LayoutTypograpyh();
}

void RichTextNode::MeasureAndSetEachImage(std::shared_ptr<ImageNode>& imageNode, Node& node)
{
    Keels_Drawing_PlaceholderSpan placeholder;
    placeholder.baseline = KEELS_TEXT_BASELINE_ALPHABETIC;
    placeholder.baselineOffset = 0;
    float width = -1;
    float height = -1;
    auto pair = ImageInfoCache::GetCache(imageNode->GetSrc());
    switch (imageNode->GetMode()) {
        case ImageMode::SCALE_TO_FILL: {
            width = node.style.width != -1 ? node.style.width : (pair == nullptr ? -1 : Utils::PXToVP(pair->first));
            height = node.style.height != -1 ? node.style.height : (pair == nullptr ? -1 : Utils::PXToVP(pair->second));
            break;
        };
        default:
            break;
    }
    if (width == -1 || height == -1) {
        return;
    }
    node.style.width = width;
    node.style.height = height;
    placeholder.width = Utils::VPToPX(node.style.width);
    placeholder.height = Utils::VPToPX(node.style.height);
    ComputeImagePlaceHolderPosition(GetLayout(), placeholder, node);
    placeholder.alignment = KEELS_ALIGNMENT_OFFSET_AT_BASELINE;
    switch (attrs_.textStyle.textVerticalAlign) {
        case TextVerticalAlign::MIDDLE:
            placeholder.alignment = KEELS_ALIGNMENT_CENTER_OF_ROW_BOX;
            break;
        case TextVerticalAlign::BOTTOM:
            placeholder.alignment = KEELS_ALIGNMENT_BOTTOM_OF_ROW_BOX;
            break;
        default:
            placeholder.alignment = KEELS_ALIGNMENT_TOP_OF_ROW_BOX;
    }
    Keels_ArkUI_StyledString_AddPlaceholder(GetStyledString(), &placeholder);
}

void RichTextNode::ComputeImagePlaceHolderPosition(
    const Layout& layout, Keels_Drawing_PlaceholderSpan& placeholder, Node& node)
{
    if (!isnan(layout.paddingLeft)) {
        placeholder.width += Utils::VPToPX(layout.paddingLeft);
        node.style.width += layout.paddingLeft;
    }
    if (!isnan(layout.paddingRight)) {
        placeholder.width += Utils::VPToPX(layout.paddingRight);
        node.style.width += layout.paddingRight;
    }
    if (!isnan(layout.paddingTop)) {
        placeholder.height += Utils::VPToPX(layout.paddingTop);
        node.style.height += layout.paddingTop;
    }
    if (!isnan(layout.paddingBottom)) {
        placeholder.height += Utils::VPToPX(layout.paddingBottom);
        node.style.height += layout.paddingBottom;
    }
}

void RichTextNode::PaintImages()
{
    Keels_Drawing_TextBox* textBox = Keels_Drawing_TypographyGetRectsForPlaceholders(GetTypography());
    size_t textBoxSize = Keels_Drawing_GetSizeOfTextBox(textBox);
    auto it = attrs_.nodes.begin();
    auto childrenIt = GetChildren().begin();
    for (int32_t i = 0; i < textBoxSize; i++) {
        float left = Keels_Drawing_GetLeftFromTextBox(textBox, i);
        float top = Keels_Drawing_GetTopFromTextBox(textBox, i);
        while (it->type != "img") {
            it++;
        }
        auto handle = (*childrenIt)->GetNodeHandle();
        auto widthItem = Utils::GetAttributeItemByNumberValue(it->style.width);
        NativeNodeApi::SetAttribute(handle, KEELS_NODE_WIDTH, &widthItem);
        auto heightItem = Utils::GetAttributeItemByNumberValue(it->style.height);
        NativeNodeApi::SetAttribute(handle, KEELS_NODE_HEIGHT, &heightItem);
        auto positionItem = Utils::GetAttributeItemByNumberValue(Utils::PXToVP(left), Utils::PXToVP(top));
        NativeNodeApi::SetAttribute(handle, KEELS_NODE_POSITION, &positionItem);
        std::string parsedSrc = ImageUtils::ParseImageSrc(it->src, ImageUtils::GetAssetsPath());
        if (Utils::StartsWith(parsedSrc, IMAGE_HTTP_PREFIX) || Utils::StartsWith(parsedSrc, IMAGE_FILE_PREFIX) ||
            Utils::StartsWith(parsedSrc, IMAGE_RESOURCE_PREFIX)) {
            auto imageNode = std::static_pointer_cast<ImageNode>(*childrenIt);
            ImageLoader::LoadImage({ .url = parsedSrc, .nodeHandle = imageNode->GetNodeHandle() },
                [weakNode = weak_from_this(), &node = (*it), imageNodeWeakPtr = std::weak_ptr<ImageNode>(imageNode),
                    parsedSrc](const ImageCallbackInfo& result) mutable {
                    auto imageNode = imageNodeWeakPtr.lock();
                    auto richTextNode = std::static_pointer_cast<RichTextNode>(weakNode.lock());
                    if (imageNode == nullptr || richTextNode == nullptr) {
                        return;
                    }
                    Keels_ArkUI_AttributeItem srcItem;
                    if (auto info = std::get_if<ResultImageInfo>(&result)) {
                        srcItem = { .object = info->resultDrawableDescriptor };
                        if (node.style.width != 0 && node.style.height != 0) {
                            NativeNodeApi::SetAttribute(imageNode->GetNodeHandle(), KEELS_NODE_IMAGE_SRC, &srcItem);
                            return;
                        }
                        if (!ImageInfoCache::GetCache(imageNode->GetSrc())) {
                            ImageInfoCache::SetCache(imageNode->GetSrc(), info->width, info->height);
                            if (richTextNode->requestLayoutCb_) {
                                (*(richTextNode->requestLayoutCb_))();
                            }
                        }
                        node.style.width =
                            ImageUtils::GetScaledWidth(node.style.width, node.style.height, info->width, info->height);
                        node.style.height =
                            ImageUtils::GetScaledHeight(node.style.width, node.style.height, info->width, info->height);
                        richTextNode->LayoutAndPaint();
                    } else {
                        srcItem = { .string = parsedSrc.c_str() };
                    }
                    NativeNodeApi::SetAttribute(imageNode->GetNodeHandle(), KEELS_NODE_IMAGE_SRC, &srcItem);
                });
        }
        it++;
        childrenIt++;
    }
    Keels_Drawing_TypographyDestroyTextBox(textBox);
}

TextAttributes RichTextNode::CombineTextAttributes(const Node& node)
{
    TextAttributes attrs { attrs_ };
    if (node.style.color != 0) {
        attrs.textStyle.color = node.style.color;
    }
    if (!std::isnan(node.style.fontSize)) {
        attrs.textStyle.fontSize = node.style.fontSize;
    }
    if (node.style.fontWeight != FontWeight::UNSET) {
        attrs.textStyle.fontWeight = node.style.fontWeight;
    }
    if (!node.style.fontFamily.empty()) {
        attrs.textStyle.fontFamily = node.style.fontFamily;
    }
    if (node.style.decoration.type != TextDecorationType::NONE) {
        attrs.decoration = node.style.decoration;
    }
    if (node.style.fontStyle != FontStyle::NORMAL) {
        attrs.textStyle.fontStyle = node.style.fontStyle;
    }
    attrs.text = node.text;
    return attrs;
}

void RichTextNode::CreateImgNode(const std::string& src)
{
    NodeID imageNodeId = static_cast<NodeID>(RenderNodeRegister::GetNextReservedId());
    auto imageNode = RenderNodeRegister::Create(imageNodeId, NodeKind::IMAGE);
    AddChild(imageNode);
    ImageAttributes attr {};
    if (!src.empty()) {
        attr.src = src;
        if (Utils::StartsWith(attr.src, "//")) {
            attr.src.insert(0, "https:");
        }
        std::string assetsPath = "";
        if (Utils::StartsWith(attr.src, TNFrontend::IMAGE_ASSETS_PREFIX)) {
            assetsPath = ImageUtils::GetAssetsPath();
        }
        std::string parsedSrc = ImageUtils::ParseImageSrc(attr.src, assetsPath);
        if (Utils::StartsWith(parsedSrc, IMAGE_LEGO_INFO)) {
            std::function<void(napi_value)> func =
                ImageUtils::CreateAsyncCallbackFunc(std::static_pointer_cast<ImageNode>(imageNode));
            auto pixelMapCallback = ImageUtils::GetLegoPixelMapCallback();
            if (pixelMapCallback) {
                pixelMapCallback(parsedSrc, func);
            }
            auto objectFitItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_OBJECT_FIT_AUTO);
            NativeNodeApi::SetAttribute(imageNode->GetNodeHandle(), KEELS_NODE_IMAGE_OBJECT_FIT, &objectFitItem);
        }
    } else {
        attr.src = "";
    }
    attr.mode = ImageMode::SCALE_TO_FILL;
    auto image = std::static_pointer_cast<ImageNode>(imageNode);
    image->SetImageAttributes(attr, false, true);
}

Keels_ArkUI_NodeHandle RichTextNode::GetChildTextHandle()
{
    return childTextHandle_;
}

void RichTextNode::RegisterRichTextImgEvent()
{
    auto eventKind = TNFrontend::EventKind::ON_IMAGE_COMPLETE;
    auto childrenIt = GetChildren().begin();
    for (int32_t i = 0; i < attrs_.nodes.size(); ++i) {
        if (attrs_.nodes[i].type != "img") {
            continue;
        }
        auto imageNode = std::static_pointer_cast<ImageNode>(*childrenIt);
        imageNode->Register(imageNode->GetNodeHandle(), eventKind, INNER_EVENT_ID_ON_IMAGE_COMPLETE,
            [weakNode = weak_from_this(), i, imageNodeWeakPtr = std::weak_ptr<ImageNode>(imageNode)](
                const std::string& params) {
                auto imageNode = imageNodeWeakPtr.lock();
                auto richTextNode = std::static_pointer_cast<RichTextNode>(weakNode.lock());
                if (imageNode == nullptr || richTextNode == nullptr) {
                    return;
                }
                auto& node = richTextNode->attrs_.nodes[i];
                if (node.style.width != 0 && node.style.height != 0) {
                    return;
                }
                nlohmann::json parsed = nlohmann::json::parse(params);
                float width = parsed["width_"];
                float height = parsed["height_"];
                if (!TNFrontend::ImageInfoCache::GetCache(imageNode->GetSrc())) {
                    TNFrontend::ImageInfoCache::SetCache(imageNode->GetSrc(), width, height);
                    if (richTextNode->requestLayoutCb_) {
                        (*(richTextNode->requestLayoutCb_))();
                    }
                }
                node.style.width = ImageUtils::GetScaledWidth(node.style.width, node.style.height, width, height);
                node.style.height = ImageUtils::GetScaledHeight(node.style.width, node.style.height, width, height);
                richTextNode->LayoutAndPaint();
            });
        childrenIt++;
    }
}

void RichTextNode::Register(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id, const EventCallback& cb,
    std::shared_ptr<EventParam> params)
{
    auto it = GetChildren().begin();
    for (auto& node : attrs_.nodes) {
        if (node.type == "img") {
            (*it)->Register((*it)->GetNodeHandle(), kind, id, [cb, &node](const std::string& params) {
                auto data = nlohmann::json::parse(params);
                data["ref-id"] = node.refId;
                cb(data.dump());
            });
            it++;
        }
    }
    // [TODO] support child text event
    if (childTextHandle_) {
        auto item = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_HIT_TEST_MODE_NONE);
        NativeNodeApi::SetAttribute(childTextHandle_, KEELS_NODE_HIT_TEST_BEHAVIOR, &item);
    }
}

void RichTextNode::Unregister(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id)
{
    auto it = GetChildren().begin();
    for (auto& node : attrs_.nodes) {
        if (node.type == "img") {
            (*it)->Unregister((*it)->GetNodeHandle(), kind, id);
            it++;
        }
    }
}

void RichTextNode::SetRequestLayoutCallback(const std::shared_ptr<std::function<void()>>& cb)
{
    requestLayoutCb_ = cb;
}
} // namespace OHOS::Ace::Framework::TNFrontend
