#include "image_node.h"

#include <cstdint>
#include <string>

#include "arkui_wrapper/drawable_descriptor_wrapper.h"
#include "event/event_obj.h"
#include "event/image_obj.h"
#include "image_info_cache.h"
#include "image_utils.h"
#include "multimedia_wrapper/image_framework_wrapper/image_wrapper/pixelmap_native_wrapper.h"
#include "native_node_api.h"
#include "render_node_register.h"
#include "utils/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
ImageNode::ImageNode(NodeID id) : RenderNode(id, nullptr)
{
    jdImage_  = ImageWrapperFactory::CreateImageWrapper();
    SetNodeHandle(jdImage_->getArkUINode());
}

NodeKind ImageNode::GetKind() const
{
    return NodeKind::IMAGE;
}

void ImageNode::SetImageAttributes(const ImageAttributes& attrs, bool isFirstSet, bool isRichText)
{
    SetCommonAttributes(attrs, attrs_, isFirstSet);
    if (isFirstSet) {
        auto draggableItem = Utils::GetAttributeItemByNumberValue(false);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_IMAGE_DRAGGABLE, &draggableItem);
    }

    if (isFirstSet || (attrs_.mode != attrs.mode && !isRichText)) {
        if (jdImage_) {
            std::string mode = ImageUtils::ImageModeToString(attrs.mode);
            jdImage_->setMode(mode);
        }
    }

    if (isFirstSet || (attrs_.src != attrs.src && !isRichText)) {
        parsedSrc_ = ImageUtils::ParseImageSrc(attrs.src, ImageUtils::GetAssetsPath());
        if (parsedSrc_.starts_with(IMAGE_HTTP_PREFIX) || parsedSrc_.starts_with(IMAGE_FILE_PREFIX) ||
            parsedSrc_.starts_with(IMAGE_RESOURCE_PREFIX)) {
            if (jdImage_) {
                jdImage_->setForceRefresh(true); // for performance
                jdImage_->setSrc(parsedSrc_);
            }
        }
    }

    if (isFirstSet || attrs_.defaultSource != attrs.defaultSource) {
        if (jdImage_) {
            jdImage_->setAlt(attrs.defaultSource);
        }
    }
    if (isFirstSet || attrs_.capHeight != attrs.capHeight || attrs_.capWidth != attrs.capWidth) {
        if (jdImage_) {
            auto optCapWidth = attrs.capWidth.GetValue();
            auto optCapHeight = attrs.capHeight.GetValue();
            jdImage_->setCapWidthAndHeight(optCapWidth, optCapHeight);
        }
    }
    if (isFirstSet || attrs_.tintColor != attrs.tintColor) {
        if (jdImage_) {
            std::string color = ImageUtils::GetHexArgbStr(attrs.tintColor);
            jdImage_->setTintColor(color);
        }
    }
    if (isFirstSet || attrs_.areaID != attrs.areaID) {
        if (jdImage_) {
            jdImage_->setAreaId(attrs.areaID);
        }
    }
    if (isFirstSet || attrs_.placeholderDelayTime != attrs.placeholderDelayTime) {
        if (jdImage_) {
            jdImage_->setCleanupDelayTime(attrs.placeholderDelayTime);
        }
    }
    attrs_ = attrs;
}

const std::string& ImageNode::GetSrc() const
{
    return attrs_.src;
}

ImageMode ImageNode::GetMode() const
{
    return attrs_.mode;
}

const std::string& ImageNode::GetParsedSrc() const
{
    return parsedSrc_;
}

void ImageNode::UpdateLayout(const Layout& layout)
{
    RenderNode::UpdateLayout(layout);
    if (GetLayout().width > 0 && GetLayout().height > 0) {
        return;
    }
    Register(GetNodeHandle(), EventKind::ON_IMAGE_COMPLETE, INNER_EVENT_ID_ON_IMAGE_COMPLETE,
        [src = attrs_.src, nodeId = GetID()](const std::string& params) {
            if (!TNFrontend::ImageInfoCache::GetCache(src)) {
                nlohmann::json parsed = nlohmann::json::parse(params);
                float width = parsed["width_"];
                float height = parsed["height_"];
                TNFrontend::ImageInfoCache::SetCache(src, width, height);
            }
            auto layoutCb = RenderNodeRegister::GetRequestLayoutCb(nodeId);
            if (layoutCb != nullptr) {
                (*layoutCb)();
            }
        });
}

std::shared_ptr<ImageWrapper>& ImageNode::GetJdImage()
{
    return jdImage_;
}
} // namespace OHOS::Ace::Framework::TNFrontend
