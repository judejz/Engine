#ifndef TNFRONTEND_IMAGEUTILS_H
#define TNFRONTEND_IMAGEUTILS_H

#include <cstdint>

#include "render/image_node.h"

namespace OHOS::Ace::Framework::TNFrontend {

class ImageUtils {
public:
    static float GetScaledWidth(float originWidth, float originHeight, float imageWidth, float imageHeight);
    static float GetScaledHeight(float originWidth, float originHeight, float imageWidth, float imageHeight);
    static std::function<void(napi_value)> CreateAsyncCallbackFunc(const std::weak_ptr<ImageNode> imageNode);
    static void SetAssetsPath(const std::string& assetsPath);
    static const std::string& GetAssetsPath();
    static std::string ParseImageSrc(const std::string& src, const std::string& assetsPath);
    static void SetLegoPixelMapCallback(
        const std::function<void(const std::string&, std::function<void(napi_value)>)>& func);
    static const std::function<void(const std::string&, std::function<void(napi_value)>)>& GetLegoPixelMapCallback();
    static std::string ReplaceAppSource(const std::string& str);
    static std::string GetHexArgbStr(const uint32_t value);
    static void SetIsPreview(bool isPreview);
    static bool GetIsPreview();
    static std::string ImageModeToString(ImageMode mode);

private:
    static std::string assetsPath_;
    static std::function<void(const std::string&, std::function<void(napi_value)>)> registerLegoGetPixelMapFunc_;
    static bool isPreview_;
    static std::unordered_map<std::string, std::string> parsedSrcCache_;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_IMAGEUTILS_H