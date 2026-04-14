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

#include "adapter/ohos_keels/osal/pixel_map_ohos_fusion.h"
#include "base/log/log_wrapper.h"
#include <sstream>

namespace Keels::Ace {

PixelFormat PixelMapOhos::PixelFormatConverter(Media::PixelFormat pixelFormat)
{
    switch (pixelFormat) {
        case Media::PixelFormat::RGB_565:
            return PixelFormat::RGB_565;
        case Media::PixelFormat::RGBA_8888:
            return PixelFormat::RGBA_8888;
        case Media::PixelFormat::BGRA_8888:
            return PixelFormat::BGRA_8888;
        case Media::PixelFormat::ALPHA_8:
            return PixelFormat::ALPHA_8;
        case Media::PixelFormat::RGBA_F16:
            return PixelFormat::RGBA_F16;
        case Media::PixelFormat::UNKNOWN:
            return PixelFormat::UNKNOWN;
        case Media::PixelFormat::ARGB_8888:
            return PixelFormat::ARGB_8888;
        case Media::PixelFormat::RGB_888:
            return PixelFormat::RGB_888;
        case Media::PixelFormat::NV21:
            return PixelFormat::NV21;
        case Media::PixelFormat::NV12:
            return PixelFormat::NV12;
        case Media::PixelFormat::CMYK:
            return PixelFormat::CMYK;
        default:
            return PixelFormat::UNKNOWN;
    }
}

AlphaType PixelMapOhos::AlphaTypeConverter(Media::AlphaType alphaType)
{
    switch (alphaType) {
        case Media::AlphaType::IMAGE_ALPHA_TYPE_UNKNOWN:
            return AlphaType::IMAGE_ALPHA_TYPE_UNKNOWN;
        case Media::AlphaType::IMAGE_ALPHA_TYPE_OPAQUE:
            return AlphaType::IMAGE_ALPHA_TYPE_OPAQUE;
        case Media::AlphaType::IMAGE_ALPHA_TYPE_PREMUL:
            return AlphaType::IMAGE_ALPHA_TYPE_PREMUL;
        case Media::AlphaType::IMAGE_ALPHA_TYPE_UNPREMUL:
            return AlphaType::IMAGE_ALPHA_TYPE_UNPREMUL;
        default:
            return AlphaType::IMAGE_ALPHA_TYPE_UNKNOWN;
    }
}

RefPtr<PixelMap> PixelMap::CopyPixelMap(const RefPtr<PixelMap>& /* pixelMap */)
{
    return nullptr;
}

PixelMapOhos::~PixelMapOhos()
{
    if (ohPixelmapNative_ != nullptr) {
        OH_PixelmapNative_Release(ohPixelmapNative_);
    }
    if (ohDrawingPixelmap_ != nullptr) {
        OH_Drawing_PixelMapDissolve(ohDrawingPixelmap_);
    }
    if (ohPixelmapImgInfo_ != nullptr) {
        OH_PixelmapImageInfo_Release(ohPixelmapImgInfo_);
    }
}

int32_t PixelMapOhos::GetWidth() const
{
    LoadPixelmapInfo();
    uint32_t width = 0;
    OH_PixelmapImageInfo_GetWidth(ohPixelmapImgInfo_, &width);
    return width;
}

int32_t PixelMapOhos::GetHeight() const
{
    LoadPixelmapInfo();
    uint32_t height = 0;
    OH_PixelmapImageInfo_GetHeight(ohPixelmapImgInfo_, &height);
    return height;
}

bool PixelMapOhos::GetPixelsVec(std::vector<uint8_t>& /* data */) const
{
    return false;
}

const uint8_t* PixelMapOhos::GetPixels() const
{
    LOGE("const uint8_t* PixelMapOhos::GetPixels not implemented");
    return nullptr;
}

PixelFormat PixelMapOhos::GetPixelFormat() const
{
    LoadPixelmapInfo();
    int32_t pixelFormat = 0;
    OH_PixelmapImageInfo_GetPixelFormat(ohPixelmapImgInfo_, &pixelFormat);
    return (PixelFormat)pixelFormat;
}

AlphaType PixelMapOhos::GetAlphaType() const
{
    LoadPixelmapInfo();
    int32_t alpha = 0;
    OH_PixelmapImageInfo_GetAlphaType(ohPixelmapImgInfo_, &alpha);
    return (AlphaType)alpha;
}

int32_t PixelMapOhos::GetRowStride() const
{
    LoadPixelmapInfo();
    uint32_t rawStride = 0;
    OH_PixelmapImageInfo_GetRowStride(ohPixelmapImgInfo_, &rawStride);
    return rawStride;
}

int32_t PixelMapOhos::GetRowBytes() const
{
    LOGE("int32_t PixelMapOhos::GetRowBytes not implemented");
    return 0;
}

int32_t PixelMapOhos::GetByteCount() const
{
    LoadPixelmapInfo();
    uint32_t byteCount = 0;
    OH_PixelmapNative_GetByteCount(ohPixelmapNative_, &byteCount);
    return byteCount;
}

void* PixelMapOhos::GetPixelManager() const
{
    LOGE("void* PixelMapOhos::GetPixelManager not implemented");
    return nullptr;
}

void* PixelMapOhos::GetRawPixelMapPtr() const
{
    LOGE("void* PixelMapOhos::GetRawPixelMapPtr not implemented");
    return nullptr;
}

std::string PixelMapOhos::GetId()
{
    // using pixmap addr
    CHECK_NULL_RETURN(ohPixelmapNative_, "nullptr");
    std::stringstream strm;
    strm << (void*)ohPixelmapNative_;
    return strm.str();
}

std::string PixelMapOhos::GetModifyId()
{
    return "";
}

std::shared_ptr<Media::PixelMap> PixelMapOhos::GetPixelMapSharedPtr()
{
    LOGE("std::shared_ptr<Media::PixelMap> PixelMapOhos::GetPixelMapSharedPtr");
    return nullptr;
}

void* PixelMapOhos::GetDrawingPixelmap()
{
    if (ohDrawingPixelmap_ == nullptr) {
        ohDrawingPixelmap_ = OH_Drawing_PixelMapGetFromOhPixelMapNative(ohPixelmapNative_);
    }
    return ohDrawingPixelmap_;
}

RefPtr<PixelMap> PixelMapOhos::GetCropPixelMap(const Rect& /* srcRect */)
{
    return nullptr;
}

bool PixelMapOhos::EncodeTlv(std::vector<uint8_t>& /* buff */)
{
    return false;
}

RefPtr<PixelMap> PixelMap::CreatePixelMap(void* /*rawPtr*/)
{
    LOGE("RefPtr<PixelMap> PixelMap::CreatePixelMap not implemented");
    return nullptr;
}

RefPtr<PixelMap> PixelMap::Create(void* pixmapNative)
{
    return AceType::MakeRefPtr<PixelMapOhos>(reinterpret_cast<OH_PixelmapNative*>(pixmapNative));
}

RefPtr<PixelMap> PixelMap::GetFromDrawable(void* /* ptr */)
{
    LOGE("RefPtr<PixelMap> PixelMap::GetFromDrawable not implemented");
    return nullptr;
}

bool PixelMap::GetPxielMapListFromAnimatedDrawable(
    void* /* ptr */, std::vector<RefPtr<PixelMap>>& /* pixelMaps */, int32_t& /* duration */, int32_t& /* iterations */)
{
    return false;
}

RefPtr<PixelMap> PixelMap::CreatePixelMapFromDataAbility(void* /* ptr */)
{
    return nullptr;
}

RefPtr<PixelMap> PixelMap::ConvertSkImageToPixmap(
    const uint32_t* /* colors */, uint32_t /* colorLength */, int32_t /* width */, int32_t /* height */)
{
    return nullptr;
}

RefPtr<PixelMap> PixelMap::DecodeTlv(std::vector<uint8_t>& /* buff */)
{
    return nullptr;
}

void* PixelMapOhos::GetWritablePixels() const
{
    return nullptr;
}

void PixelMapOhos::Scale(float xAxis, float yAxis)
{
    OH_PixelmapNative_Scale(ohPixelmapNative_, xAxis, yAxis);
}

void PixelMapOhos::Scale(float xAxis, float yAxis, const AceAntiAliasingOption& option)
{
    OH_PixelmapNative_ScaleWithAntiAliasing(
        ohPixelmapNative_, xAxis, yAxis, (OH_PixelmapNative_AntiAliasingLevel)option);
}

void PixelMapOhos::SavePixelMapToFile(const std::string& /* dst */) const {}

void PixelMapOhos::LoadPixelmapInfo() const
{
    if (ohPixelmapImgInfo_ == nullptr) {
        OH_PixelmapImageInfo_Create(&ohPixelmapImgInfo_);
        OH_PixelmapNative_GetImageInfo(ohPixelmapNative_, ohPixelmapImgInfo_);
    }
}

} // namespace Keels::Ace
