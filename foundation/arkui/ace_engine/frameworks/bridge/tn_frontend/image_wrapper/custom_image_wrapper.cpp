#include "custom_image_wrapper.h"

#ifdef USE_CUSTOM_IMAGE

namespace OHOS::Ace::Framework::TNFrontend {

CustomImageWrapper::CustomImageWrapper()
{
    customImage_ = JDImageHarmony::ImageWrapper::create();
}

Keels_ArkUI_NodeHandle CustomImageWrapper::getArkUINode()
{
    return customImage_->getArkUINode();
}

void CustomImageWrapper::setMode(const std::string& mode)
{
    customImage_->setMode(mode);
}

void CustomImageWrapper::setForceRefresh(bool forceRefresh)
{
    customImage_->setForceRefresh(forceRefresh);
}

void CustomImageWrapper::setSrc(const std::string& src)
{
    customImage_->setSrc(src);
}

void CustomImageWrapper::setPixelMap(Keels_ArkUI_DrawableDescriptor* bitmap)
{
    customImage_->setPixelMap(bitmap);
}

void CustomImageWrapper::setAlt(const std::string& alt)
{
    customImage_->setAlt(alt);
}

void CustomImageWrapper::setCapWidthAndHeight(const std::optional<std::variant<float, std::string>>& capWidth,
    const std::optional<std::variant<float, std::string>>& capHeight)
{
    customImage_->setCapWidthAndHeight(capWidth, capHeight);
}

void CustomImageWrapper::setTintColor(const std::string& color)
{
    customImage_->setTintColor(color);
}

void CustomImageWrapper::setAreaId(const std::string& areaId)
{
    customImage_->setAreaId(areaId);
}

void CustomImageWrapper::setCleanupDelayTime(int delayTime)
{
    customImage_->setCleanupDelayTime(delayTime);
}

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // USE_CUSTOM_IMAGE
