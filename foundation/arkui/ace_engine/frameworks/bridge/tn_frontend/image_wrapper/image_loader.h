#ifndef TNFRONTEND_IMAGEWRAPPER_IMAGELOADER_H
#define TNFRONTEND_IMAGEWRAPPER_IMAGELOADER_H

#include <string>
#include <variant>

#include "arkui_wrapper/drawable_descriptor_wrapper.h"
#include "arkui_wrapper/native_node_wrapper.h"
#include "arkui_wrapper/native_type_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
struct ResultImageInfo {
    std::string url;
    void* resultDrawableDescriptor = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
};

struct ErrorImageInfo {
    std::string url;
    bool isUnsupportedType = false;
    int errorCode = -1;
};

using ImageCallbackInfo = std::variant<ResultImageInfo, ErrorImageInfo>;
using ImageLoadCallback = std::function<void(const ImageCallbackInfo)>;

struct ImageLoadOptions {
    std::string url;
    double width = 0;
    double height = 0;
    bool keepPixelMap = false;
    std::string refer = "";
    std::string areaId = "";
    std::string source = "";
    Keels_ArkUI_NodeHandle nodeHandle = nullptr;
    Keels_ArkUI_NodeAttributeType attributeType = KEELS_NODE_IMAGE_SRC;
};

class ImageLoader {
public:
    static std::string LoadImage(const ImageLoadOptions& options, ImageLoadCallback&& callback);
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_IMAGEWRAPPER_IMAGELOADER_H
