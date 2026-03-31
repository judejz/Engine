#include "image_loader.h"

#ifdef USE_THIRD_PARTY_IMAGE
#include "third_party/jd_image.h"
#else
#include "api/native_node_api.h"
#include "arkui_wrapper/native_node_wrapper.h"
#include "render/image_node.h"
#include "render/render_node_register.h"
#endif

namespace OHOS::Ace::Framework::TNFrontend {
std::string ImageLoader::LoadImage(const ImageLoadOptions& options, ImageLoadCallback&& callback)
{
#ifdef USE_THIRD_PARTY_IMAGE
    JDImageHarmony::LoadRequestOptions loadOptions { options.url, options.width, options.height, options.keepPixelMap,
        options.refer, options.areaId, options.source };

    return JDImageHarmony::JDImageLoadHelper::loadImage(loadOptions,
        [callback](const std::variant<JDImageHarmony::ResultImageInfo, JDImageHarmony::ErrorImageInfo> result) {
            if (auto info = std::get_if<JDImageHarmony::ResultImageInfo>(&result)) {
                ResultImageInfo ourInfo;
                ourInfo.url = info->url;
                ourInfo.resultDrawableDescriptor = info->result_DrawableDescriptor;
                ourInfo.width = info->width;
                ourInfo.height = info->height;
                callback(ourInfo);
            } else if (auto errorInfo = std::get_if<JDImageHarmony::ErrorImageInfo>(&result)) {
                ErrorImageInfo ourErrorInfo;
                ourErrorInfo.url = errorInfo->url;
                ourErrorInfo.isUnsupportedType = errorInfo->isUnsupportedType;
                ourErrorInfo.errorCode = errorInfo->errorCode;
                callback(ourErrorInfo);
            }
        });
#else
    auto src = Utils::EndsWith(options.url, ".avif") ? options.url.substr(0, options.url.length() - 5) : options.url;
    Keels_ArkUI_AttributeItem srcItem = { .string = src.c_str() };
    NativeNodeApi::SetAttribute(options.nodeHandle, options.attributeType, &srcItem);
    return "";
#endif
}
} // namespace OHOS::Ace::Framework::TNFrontend