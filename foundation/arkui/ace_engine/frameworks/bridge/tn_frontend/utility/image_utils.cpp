#include "image_utils.h"

#include <iomanip>
#include <sstream>

#include "arkui_wrapper/drawable_descriptor_wrapper.h"
#include "image_info_cache.h"
#include "multimedia_wrapper/image_framework_wrapper/image_wrapper/pixelmap_native_wrapper.h"
#include "utils.h"

namespace OHOS::Ace::Framework::TNFrontend {
std::string ImageUtils::assetsPath_ = "";
std::function<void(const std::string&, std::function<void(napi_value)>)> ImageUtils::registerLegoGetPixelMapFunc_ =
    nullptr;
bool ImageUtils::isPreview_ = false;
std::unordered_map<std::string, std::string> ImageUtils::parsedSrcCache_ = {};

namespace {
std::string GetHost(const std::string& url, const std::string& scheme)
{
    if (url.compare(0, scheme.length(), scheme) != 0) {
        return "";
    }

    size_t hostStart = scheme.length();

    if (hostStart + 2 < url.length() && url[hostStart] == ':' && url[hostStart + 1] == '/' &&
        url[hostStart + 2] == '/') {
        hostStart += 3;
    }
    size_t hostEnd = url.find_first_of("/?", hostStart);
    if (hostEnd == std::string::npos) {
        hostEnd = url.length();
    }
    return url.substr(hostStart, hostEnd - hostStart);
}

std::string GetEncodedQuery(const std::string& url)
{
    size_t queryPos = url.find('?');
    if (queryPos == std::string::npos || queryPos + 1 >= url.length()) {
        return "";
    }
    return url.substr(queryPos + 1);
}

std::string GetShowName(const std::string& query, const std::string& key)
{
    if (query.empty() || key.empty()) {
        return "";
    }

    std::string prefix = key + "=";

    size_t prefixPos = query.find(prefix);
    if (prefixPos == std::string::npos) {
        return "";
    }

    if (prefixPos != 0 && query[prefixPos - 1] != '&') {
        return "";
    }

    size_t valueStart = prefixPos + prefix.length();
    size_t valueEnd = query.find('&', valueStart);
    if (valueEnd == std::string::npos) {
        valueEnd = query.length();
    }

    return query.substr(valueStart, valueEnd - valueStart);
}

std::string GetAssetsImageName(const std::string& src)
{
    size_t lastSlashPos = src.find_last_of('/');

    std::string fileName;
    if (lastSlashPos != std::string::npos) {
        fileName = src.substr(lastSlashPos + 1);
    } else {
        fileName = src;
    }

    return fileName;
}

std::string GetLegoInfo(const std::string& src)
{
    if (src.compare(0, sizeof(TNFrontend::IMAGE_LEGO_PREFIX) - 1, TNFrontend::IMAGE_LEGO_PREFIX) != 0) {
        return src;
    }

    std::string suffix = "#" + TNFrontend::NativeNodeApi::GetEnvLanguage();
    std::string processedSrc = src;
    if (Utils::EndsWith(processedSrc, suffix)) {
        processedSrc = processedSrc.substr(0, processedSrc.length() - suffix.length());
    }

    std::string resourceCode = GetHost(processedSrc, TNFrontend::IMAGE_LEGO);

    if (resourceCode.empty()) {
        return src;
    }

    return TNFrontend::IMAGE_LEGO_INFO + resourceCode + "|" +
           GetShowName(GetEncodedQuery(processedSrc), TNFrontend::IMAGE_LEGO_TEXT);
}

std::string GetQrCodeContent(const std::string& src)
{
    size_t pos = src.find(IMAGE_QRCODE_PREFIX);
    std::string result;
    if (pos != std::string::npos) {
        result = src.substr(pos + sizeof(IMAGE_QRCODE_PREFIX) - 1);
    } else {
        result = "";
    }
    return result;
}

std::string ReplaceAssertSource(const std::string& src, const std::string& assetsPath)
{
    size_t prefixPos = src.find(TNFrontend::IMAGE_ASSETS_PREFIX);
    if (prefixPos != std::string::npos) {
        std::string suffix = src.substr(prefixPos + sizeof(TNFrontend::IMAGE_ASSETS_PREFIX) - 1);
        return TNFrontend::IMAGE_FILE_PREFIX + assetsPath + "/" + suffix;
    }
    return src;
}
} // namespace

std::string ImageUtils::ReplaceAppSource(const std::string& str)
{
    size_t appPos = str.find(IMAGE_APP_PREFIX);
    if (appPos != std::string::npos) {
        return IMAGE_RESOURCE_PREFIX + str.substr(appPos + sizeof(IMAGE_APP_PREFIX) - 1);
    }
    return str;
}

float ImageUtils::GetScaledWidth(float originWidth, float originHeight, float imageWidth, float imageHeight)
{
    if ((originWidth != 0 && !std::isnan(originWidth)) || imageHeight == 0) {
        return std::isnan(originWidth) ? 0 : originWidth;
    }
    if (originHeight == 0) {
        return Utils::PXToVP(imageWidth);
    }
    return originHeight * imageWidth / imageHeight;
}

float ImageUtils::GetScaledHeight(float originWidth, float originHeight, float imageWidth, float imageHeight)
{
    if ((originHeight != 0 && !std::isnan(originHeight)) || imageWidth == 0) {
        return std::isnan(originHeight) ? 0 : originHeight;
    }
    if (originWidth == 0) {
        return Utils::PXToVP(imageHeight);
    }
    return originWidth * imageHeight / imageWidth;
}

std::function<void(napi_value)> ImageUtils::CreateAsyncCallbackFunc(const std::weak_ptr<ImageNode> imageNode)
{
    std::function<void(napi_value)> func = [imageNode](napi_value result) {
        auto imageNodePtr = imageNode.lock();
        if (imageNodePtr == nullptr) {
            return;
        }
        Keels_PixelmapNative* pixelmapNative;
        auto code =
            Keels_PixelmapNative_ConvertPixelmapNativeFromNapi(NapiEnvironment::GetEnv(), result, &pixelmapNative);
        if (code == IMAGE_SUCCESS) {
            Keels_ArkUI_DrawableDescriptor* descriptor =
                Keels_ArkUI_DrawableDescriptor_CreateFromPixelMap(pixelmapNative);
            Keels_PixelmapNative_Release(pixelmapNative);
            pixelmapNative = nullptr;
            auto& jdImage = imageNodePtr->GetJdImage();
            if (jdImage) {
                jdImage->setPixelMap(descriptor);
            }
        }
    };
    return func;
}

void ImageUtils::SetAssetsPath(const std::string& assetsPath)
{
    assetsPath_ = assetsPath;
}

const std::string& ImageUtils::GetAssetsPath()
{
    return assetsPath_;
}

void ImageUtils::SetIsPreview(bool isPreview)
{
    isPreview_ = isPreview;
}

bool ImageUtils::GetIsPreview()
{
    return isPreview_;
}

std::string ImageUtils::ParseImageSrc(const std::string& src, const std::string& assetsPath)
{
    // [TODO] HarmonyOS does not support avif image. Use JDIamge to handle this later
    if (Utils::StartsWith(src, IMAGE_HTTP_PREFIX) && Utils::StartsWith(src, IMAGE_FILE_PREFIX)) {
        return src;
    }
    auto it = parsedSrcCache_.find(src);
    if (it != parsedSrcCache_.end()) {
        return it->second;
    }
    std::string parsedSrc = src;
    if (Utils::StartsWith(src, IMAGE_LEGO)) {
        parsedSrc = GetLegoInfo(src);
    } else if (Utils::StartsWith(src, IMAGE_APP)) {
        parsedSrc = ReplaceAppSource(src);
    } else if (Utils::StartsWith(src, IMAGE_ASSETS_PREFIX)) {
        if (isPreview_) {
            parsedSrc = GetAssetsImageName(src);
        } else {
            parsedSrc = ReplaceAssertSource(src, assetsPath);
        }
    } else if (Utils::StartsWith(src, IMAGE_QRCODE)) {
        parsedSrc = GetQrCodeContent(src);
    }
    parsedSrcCache_.emplace(src, parsedSrc);
    return parsedSrc;
}

std::string ImageUtils::GetHexArgbStr(const uint32_t value)
{
    uint8_t alpha = (value >> 24) & 0xFF;
    uint8_t red = (value >> 16) & 0xFF;
    uint8_t green = (value >> 8) & 0xFF;
    uint8_t blue = value & 0xFF;

    uint32_t rgba = (alpha << 24) | (red << 16) | (green << 8) | blue;
    std::stringstream ss;
    ss << '#' << std::hex << std::setw(8) << std::setfill('0') << rgba;
    return ss.str();
}

void ImageUtils::SetLegoPixelMapCallback(
    const std::function<void(const std::string&, std::function<void(napi_value)>)>& func)
{
    registerLegoGetPixelMapFunc_ = func;
}

const std::function<void(const std::string&, std::function<void(napi_value)>)>& ImageUtils::GetLegoPixelMapCallback()
{
    return registerLegoGetPixelMapFunc_;
}

std::string ImageUtils::ImageModeToString(ImageMode mode)
{
    switch (mode) {
        case ImageMode::SCALE_TO_FILL:
            return IMAGE_MODE_SCALE_TO_FILL;
        case ImageMode::HEIGHT_FIX:
            return IMAGE_MODE_HEIGHT_FIX;
        case ImageMode::WIDTH_FIX:
            return IMAGE_MODE_WIDTH_FIX;
        case ImageMode::ASPECT_FILL:
            return IMAGE_MODE_ASPECT_FILL;
        case ImageMode::ASPECT_FIT:
            return IMAGE_MODE_ASPECT_FIT;
    }
    return IMAGE_MODE_SCALE_TO_FILL;
}
} // namespace OHOS::Ace::Framework::TNFrontend