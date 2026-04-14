#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_OSAL_IMAGE_SOURCE_OHOS_FUSION_KEELS_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_OSAL_IMAGE_SOURCE_OHOS_FUSION_KEELS_H

#include "image_source.h"
#include "base/image/image_source.h"
#include <memory>
#include <multimedia/image_framework/image/image_source_native.h>

namespace Keels::Ace {
class ImageSourceOhos : public ImageSource {
    DECLARE_ACE_TYPE(ImageSourceOhos, ImageSource)
public:
    explicit ImageSourceOhos(OH_ImageSourceNative* imgSrc) : ohImgSrc_(imgSrc), ohImgInfo_(nullptr) {}
    ~ImageSourceOhos();

    std::string GetProperty(const std::string& key) override;
    RefPtr<PixelMap> CreatePixelMap(
        const Size& size, AIImageQuality imageQuality = AIImageQuality::NONE, bool isHdrDecoderNeed = false) override;
    RefPtr<PixelMap> CreatePixelMap(uint32_t index, const Size& size,
        AIImageQuality imageQuality = AIImageQuality::NONE, bool isHdrDecoderNeed = false) override;
    RefPtr<PixelMap> CreatePixelMap() override;
    Size GetImageSize() override;
    uint32_t GetFrameCount() override;
    std::string GetEncodedFormat() override;

private:
    OH_ImageSourceNative* ohImgSrc_;
    OH_ImageSource_Info* ohImgInfo_;
};
} // namespace Keels::Ace

#endif
