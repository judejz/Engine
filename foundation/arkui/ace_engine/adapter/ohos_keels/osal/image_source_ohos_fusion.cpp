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

#include "image_source_ohos_fusion.h"

#include "frameworks/base/image/image_source.h"
#include "native_drawing/drawing_pixel_map.h"
#include "base/image/pixel_map.h"

namespace Keels::Ace {
RefPtr<ImageSource> ImageSource::Create(int32_t fd)
{
    OH_ImageSourceNative* imgSrc = nullptr;
    auto errorCode = OH_ImageSourceNative_CreateFromFd(fd, &imgSrc);
    if (errorCode != IMAGE_SUCCESS) {
        LOGE("create image source failed, errorCode = %{public}u", errorCode);
        return nullptr;
    }
    return MakeRefPtr<ImageSourceOhos>(imgSrc);
}

RefPtr<ImageSource> ImageSource::Create(const uint8_t* data, uint32_t size)
{
    OH_ImageSourceNative* imgSrc = nullptr;
    auto errorCode = OH_ImageSourceNative_CreateFromData(const_cast<uint8_t*>(data), size, &imgSrc);
    if (errorCode != IMAGE_SUCCESS) {
        LOGE("create image source failed, errorCode = %{public}u", errorCode);
        return nullptr;
    }
    return MakeRefPtr<ImageSourceOhos>(imgSrc);
}

RefPtr<ImageSource> ImageSource::Create(const std::string& filePath)
{
    OH_ImageSourceNative* imgSrc = nullptr;
    auto errorCode = OH_ImageSourceNative_CreateFromUri(const_cast<char*>(filePath.c_str()), filePath.size(), &imgSrc);
    if (errorCode != IMAGE_SUCCESS) {
        LOGE("create image source failed, errorCode = %{public}u", errorCode);
        return nullptr;
    }
    return MakeRefPtr<ImageSourceOhos>(imgSrc);
}

bool ImageSource::IsAstc(const uint8_t* /* data */, size_t /* size */)
{
    return false;
}

ImageSource::Size ImageSource::GetASTCInfo(const uint8_t* /* data */, size_t /* size */)
{
    return { 0, 0 };
}

ImageSourceOhos::~ImageSourceOhos()
{
    if (ohImgSrc_ != nullptr) {
        OH_ImageSourceNative_Release(ohImgSrc_);
    }
    if (ohImgInfo_ != nullptr) {
        OH_ImageSourceInfo_Release(ohImgInfo_);
    }
}

std::string ImageSourceOhos::GetProperty(const std::string& key)
{
    Image_String pkey = { const_cast<char*>(key.c_str()), key.size() };
    Image_String value = { nullptr, 0 };
    auto err = OH_ImageSourceNative_GetImageProperty(ohImgSrc_, &pkey, &value);
    if (err != IMAGE_SUCCESS || value.data == nullptr || value.size == 0) {
        if (value.data != nullptr) {
            free(value.data);
        }
        return "unknown";
    }
    std::string property(value.data, value.size);
    free(value.data);
    return property;
}

RefPtr<PixelMap> ImageSourceOhos::CreatePixelMap(const Size& size, AIImageQuality imageQuality, bool isHdrDecoderNeed)
{
    return CreatePixelMap(0, size, imageQuality);
}

RefPtr<PixelMap> ImageSourceOhos::CreatePixelMap(
    uint32_t /*index*/, const Size& /*size*/, AIImageQuality /*imageQuality*/, bool /*isHdrDecoderNeed*/)
{
    return CreatePixelMap();
}

RefPtr<PixelMap> ImageSourceOhos::CreatePixelMap()
{
    auto size = GetImageSize();
    Image_Size imgSize = { size.first, size.second };
    OH_DecodingOptions* imgOpts = nullptr;
    OH_DecodingOptions_Create(&imgOpts);
    OH_DecodingOptions_SetDesiredSize(imgOpts, &imgSize);
    OH_DecodingOptions_SetPixelFormat(imgOpts, PIXEL_FORMAT_RGBA_8888);
    OH_DecodingOptions_SetDesiredDynamicRange(imgOpts, IMAGE_DYNAMIC_RANGE_SDR);

    OH_PixelmapNative* pixelNative = nullptr;
    auto errorCode = OH_ImageSourceNative_CreatePixelmap(ohImgSrc_, imgOpts, &pixelNative);
    OH_DecodingOptions_Release(imgOpts);
    if (errorCode != IMAGE_SUCCESS) {
        TAG_LOGE(AceLogTag::ACE_IMAGE, "create PixelMap from ImageSource failed, errorCode = %{public}u", errorCode);
        return nullptr;
    }
    return PixelMap::Create(pixelNative);
}

ImageSource::Size ImageSourceOhos::GetImageSize()
{
    if (ohImgInfo_ == nullptr) {
        OH_ImageSourceInfo_Create(&ohImgInfo_);
        OH_ImageSourceNative_GetImageInfo(ohImgSrc_, 0, ohImgInfo_);
    }
    uint32_t imgW = 0, imgH = 0;
    OH_ImageSourceInfo_GetWidth(ohImgInfo_, &imgW);
    OH_ImageSourceInfo_GetHeight(ohImgInfo_, &imgH);
    return { imgW, imgH };
}

uint32_t ImageSourceOhos::GetFrameCount()
{
    return 0;
}

std::string ImageSourceOhos::GetEncodedFormat()
{
    return "";
}
} // namespace Keels::Ace
