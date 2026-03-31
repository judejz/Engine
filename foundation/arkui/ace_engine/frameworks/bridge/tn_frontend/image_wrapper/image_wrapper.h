#ifndef TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H
#define TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H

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
    virtual void setPixelMap(Keels_ArkUI_DrawableDescriptor* bitmap) = 0;
    virtual void setAlt(const std::string& alt) = 0;
    virtual void setCapWidthAndHeight(const std::optional<std::variant<float, std::string>>& capWidth,
        const std::optional<std::variant<float, std::string>>& capHeight) = 0;
    virtual void setTintColor(const std::string& color) = 0;
    virtual void setAreaId(const std::string& areaId) = 0;
    virtual void setCleanupDelayTime(int delayTime) = 0;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_IMAGEWRAPPER_IMAGEWRAPPER_H
