#ifndef TNFRONTEND_IMAGEWRAPPER_CUSTOMIMAGEWRAPPER_H
#define TNFRONTEND_IMAGEWRAPPER_CUSTOMIMAGEWRAPPER_H

#ifdef USE_CUSTOM_IMAGE
#include "image_wrapper.h"
#include "third_party/custom_image.h"

namespace OHOS::Ace::Framework::TNFrontend {

class CustomImageWrapper : public ImageWrapper {
public:
    CustomImageWrapper();
    ~CustomImageWrapper() override = default;

    Keels_ArkUI_NodeHandle getArkUINode() override;
    void setMode(const std::string& mode) override;
    void setForceRefresh(bool forceRefresh) override;
    void setSrc(const std::string& src) override;
    void setAlt(const std::string& alt) override;
    void setPixelMap(Keels_ArkUI_DrawableDescriptor* bitmap) override;
    void setCapWidthAndHeight(const std::optional<std::variant<float, std::string>>& capWidth,
        const std::optional<std::variant<float, std::string>>& capHeight) override;
    void setTintColor(const std::string& color) override;
    void setAreaId(const std::string& areaId) override;
    void setCleanupDelayTime(int delayTime) override;

private:
    std::shared_ptr<JDImageHarmony::ImageWrapper> customImage_;
};

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // USE_CUSTOM_IMAGE
#endif // TNFRONTEND_IMAGEWRAPPER_CUSTOMIMAGEWRAPPER_H
