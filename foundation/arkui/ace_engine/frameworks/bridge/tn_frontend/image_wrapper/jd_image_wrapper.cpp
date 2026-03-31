#include "jd_image_wrapper.h"

#ifdef USE_THIRD_PARTY_IMAGE

namespace OHOS::Ace::Framework::TNFrontend {

JDImageWrapper::JDImageWrapper()
{
    jdImage_ = JDImageHarmony::ImageWrapper::create();
}

Keels_ArkUI_NodeHandle JDImageWrapper::getArkUINode()
{
    return jdImage_->getArkUINode();
}

void JDImageWrapper::setMode(const std::string& mode)
{
    jdImage_->setMode(mode);
}

void JDImageWrapper::setForceRefresh(bool forceRefresh)
{
    jdImage_->setForceRefresh(forceRefresh);
}

void JDImageWrapper::setSrc(const std::string& src)
{
    jdImage_->setSrc(src);
}

void JDImageWrapper::setPixelMap(Keels_ArkUI_DrawableDescriptor* bitmap)
{
    jdImage_->setPixelMap(bitmap);
}

void JDImageWrapper::setAlt(const std::string& alt)
{
    jdImage_->setAlt(alt);
}

void JDImageWrapper::setCapWidthAndHeight(const std::optional<std::variant<float, std::string>>& capWidth,
    const std::optional<std::variant<float, std::string>>& capHeight)
{
    jdImage_->setCapWidthAndHeight(capWidth, capHeight);
}

void JDImageWrapper::setTintColor(const std::string& color)
{
    jdImage_->setTintColor(color);
}

void JDImageWrapper::setAreaId(const std::string& areaId)
{
    jdImage_->setAreaId(areaId);
}

void JDImageWrapper::setCleanupDelayTime(int delayTime)
{
    jdImage_->setCleanupDelayTime(delayTime);
}

} // namespace OHOS::Ace::Framework::TNFrontend
#endif // USE_THIRD_PARTY_IMAGE
