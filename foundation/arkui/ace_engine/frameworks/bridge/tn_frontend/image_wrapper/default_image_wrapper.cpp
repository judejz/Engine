#include "default_image_wrapper.h"

#include "api/native_node_api.h"
#include "utility/image_utils.h"

namespace OHOS::Ace::Framework::TNFrontend {

DefaultImageWrapper::DefaultImageWrapper() {
    arkUINode_ = NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_IMAGE);
}

Keels_ArkUI_NodeHandle DefaultImageWrapper::getArkUINode() {
    return arkUINode_;
}

void DefaultImageWrapper::setMode(const std::string& mode) {
    auto objectFitItem = Utils::GetAttributeItemByNumberValue(mode);
    NativeNodeApi::SetAttribute(arkUINode_, KEELS_NODE_IMAGE_OBJECT_FIT, &objectFitItem);
}

void DefaultImageWrapper::setForceRefresh(bool forceRefresh) {
}

void DefaultImageWrapper::setSrc(const std::string& src) {
    auto parsedSrc = Utils::EndsWith(src, ".avif") ? src.substr(0, src.length() - 5) : src;
    Keels_ArkUI_AttributeItem srcItem = { .string = parsedSrc.c_str() };
    NativeNodeApi::SetAttribute(arkUINode_, KEELS_NODE_IMAGE_SRC, &srcItem);
}

void DefaultImageWrapper::setPixelMap(Keels_ArkUI_DrawableDescriptor *bitmap) {
    Keels_ArkUI_AttributeItem srcItem = { .object = bitmap };
    NativeNodeApi::SetAttribute(arkUINode_, KEELS_NODE_IMAGE_SRC, &srcItem);
}

void DefaultImageWrapper::setAlt(const std::string& alt) {
    Keels_ArkUI_AttributeItem altItem = { .string = alt.c_str() };
    NativeNodeApi::SetAttribute(arkUINode_, KEELS_NODE_IMAGE_ALT, &altItem);
}

void DefaultImageWrapper::setCapWidthAndHeight(
    const std::optional<std::variant<float, std::string>>& capWidth,
    const std::optional<std::variant<float, std::string>>& capHeight) {
}

void DefaultImageWrapper::setTintColor(const std::string& color) {
}

void DefaultImageWrapper::setAreaId(const std::string& areaId) {
}

void DefaultImageWrapper::setCleanupDelayTime(int delayTime) {
}

} // namespace OHOS::Ace::Framework::TNFrontend
