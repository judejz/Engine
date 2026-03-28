#ifndef TNFRONTEND_IMAGEWRAPPER_DEFAULTIMAGEWRAPPER_H
#define TNFRONTEND_IMAGEWRAPPER_DEFAULTIMAGEWRAPPER_H

#include "image_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {

class DefaultImageWrapper : public ImageWrapper {
public:
    DefaultImageWrapper();
    ~DefaultImageWrapper() override = default;

    Keels_ArkUI_NodeHandle getArkUINode() override;
    void setMode(const std::string& mode) override;
    void setForceRefresh(bool forceRefresh) override;
    void setSrc(const std::string& src) override;
    void setAlt(const std::string& alt) override;
    void setPixelMap(Keels_ArkUI_DrawableDescriptor *bitmap) override;
    void setCapWidthAndHeight(
        const std::optional<std::variant<float, std::string>>& capWidth,
        const std::optional<std::variant<float, std::string>>& capHeight) override;
    void setTintColor(const std::string& color) override;
    void setAreaId(const std::string& areaId) override;
    void setCleanupDelayTime(int delayTime) override;

private:
    Keels_ArkUI_NodeHandle arkUINode_ = nullptr;
};

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_IMAGEWRAPPER_DEFAULTIMAGEWRAPPER_H
