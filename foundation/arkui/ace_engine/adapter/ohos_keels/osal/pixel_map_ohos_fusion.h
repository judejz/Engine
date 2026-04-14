/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_OSAL_PIXEL_MAP_OHOS_FUSION_KEELS_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_OSAL_PIXEL_MAP_OHOS_FUSION_KEELS_H

#include "pixel_map.h"
#include "pixel_map_manager.h"

#include "base/image/pixel_map.h"
#include <native_drawing/drawing_pixel_map.h>
#include <multimedia/image_framework/image/pixelmap_native.h>

namespace Keels::Ace {
class PixelMapOhos : public PixelMap {
    DECLARE_ACE_TYPE(PixelMapOhos, PixelMap)

public:
    explicit PixelMapOhos(OH_PixelmapNative* pn)
        : ohPixelmapNative_(pn), ohDrawingPixelmap_(nullptr), ohPixelmapImgInfo_(nullptr)
    {}
    ~PixelMapOhos();

    static PixelFormat PixelFormatConverter(Media::PixelFormat pixelFormat);
    static AlphaType AlphaTypeConverter(Media::AlphaType alphaType);

    int32_t GetWidth() const override;
    int32_t GetHeight() const override;
    bool GetPixelsVec(std::vector<uint8_t>& data) const override;
    const uint8_t* GetPixels() const override;
    PixelFormat GetPixelFormat() const override;
    AlphaType GetAlphaType() const override;
    int32_t GetRowStride() const override;
    int32_t GetRowBytes() const override;
    int32_t GetByteCount() const override;
    void* GetPixelManager() const override;
    void* GetRawPixelMapPtr() const override;
    std::string GetId() override;
    std::string GetModifyId() override;
    std::shared_ptr<Media::PixelMap> GetPixelMapSharedPtr() override;
    void* GetDrawingPixelmap() override;
    void* GetWritablePixels() const override;
    void Scale(float xAxis, float yAxis) override;
    void Scale(float xAxis, float yAxis, const AceAntiAliasingOption& option) override;
    void SavePixelMapToFile(const std::string& dst) const override;
    RefPtr<PixelMap> GetCropPixelMap(const Rect& srcRect) override;
    bool EncodeTlv(std::vector<uint8_t>& buff) override;

private:
    void LoadPixelmapInfo() const;
    OH_PixelmapNative* ohPixelmapNative_;
    OH_Drawing_PixelMap* ohDrawingPixelmap_;
    mutable OH_Pixelmap_ImageInfo* ohPixelmapImgInfo_;
};
} // namespace Keels::Ace

#endif // FOUNDATION_ACE_ADAPTER_OHOS_KEELS_OSAL_PIXEL_MAP_OHOS_FUSION_KEELS_H
