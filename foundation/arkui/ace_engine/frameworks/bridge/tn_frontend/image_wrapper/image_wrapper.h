#ifndef TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H
#define TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H

#include <memory>
#include <optional>
#include <string>
#include <variant>

#include "arkui_wrapper/drawable_descriptor_wrapper.h"
#include "arkui_wrapper/native_node_wrapper.h"
#include "arkui_wrapper/native_type_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
class ImageWrapper {
public:
    virtual ~ImageWrapper() = default;

    virtual Keels_ArkUI_NodeHandle getArkUINode() = 0;
    virtual void setMode(const std::string& mode) = 0;
    virtual void setForceRefresh(bool forceRefresh) = 0;
    virtual void setSrc(const std::string& src) = 0;
    virtual void setPixelMap(Keels_ArkUI_DrawableDescriptor *bitmap) = 0;
    virtual void setAlt(const std::string& alt) = 0;
    virtual void setCapWidthAndHeight(
        const std::optional<std::variant<float, std::string>>& capWidth,
        const std::optional<std::variant<float, std::string>>& capHeight) = 0;
    virtual void setTintColor(const std::string& color) = 0;
    virtual void setAreaId(const std::string& areaId) = 0;
    virtual void setCleanupDelayTime(int delayTime) = 0;
};

class ImageWrapperFactory {
public:
    static std::shared_ptr<ImageWrapper> CreateImageWrapper();
};

struct ResultImageInfo {
    std::string url;
    void* result_DrawableDescriptor = nullptr;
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

#endif // TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H
