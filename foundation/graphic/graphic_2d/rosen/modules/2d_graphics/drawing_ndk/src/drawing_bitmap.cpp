/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "drawing_bitmap.h"

#include "drawing_canvas_utils.h"

#include "draw/color.h"
#include "image/bitmap.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Bitmap* CastToBitmap(CJMP_Drawing_Bitmap* cBitmap)
{
    return reinterpret_cast<Bitmap*>(cBitmap);
}

CJMP_Drawing_Bitmap* CJMP_Drawing_BitmapCreate()
{
    return (CJMP_Drawing_Bitmap*)new Bitmap;
}

void CJMP_Drawing_BitmapDestroy(CJMP_Drawing_Bitmap* cBitmap)
{
    if (!cBitmap) {
        return;
    }
    delete CastToBitmap(cBitmap);
}

CJMP_Drawing_Bitmap* CJMP_Drawing_BitmapCreateFromPixels(CJMP_Drawing_Image_Info* cImageInfo, void* pixels, uint32_t rowBytes)
{
    if (cImageInfo == nullptr || pixels == nullptr || rowBytes == 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }

    ImageInfo imageInfo(cImageInfo->width, cImageInfo->height, static_cast<ColorType>(cImageInfo->colorType),
        static_cast<AlphaType>(cImageInfo->alphaType));

    Bitmap* bitmap = new Bitmap;
    bool ret = bitmap->InstallPixels(imageInfo, pixels, rowBytes);
    if (!ret) {
        delete bitmap;
        return nullptr;
    }
    return (CJMP_Drawing_Bitmap*)bitmap;
}

void CJMP_Drawing_BitmapBuild(CJMP_Drawing_Bitmap* cBitmap, const uint32_t width, const uint32_t height,
    const CJMP_Drawing_BitmapFormat* cBitmapFormat)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr || cBitmapFormat == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    BitmapFormat format { static_cast<ColorType>(cBitmapFormat->colorFormat),
        static_cast<AlphaType>(cBitmapFormat->alphaFormat) };
    bitmap->Build(width, height, format);
}

uint32_t CJMP_Drawing_BitmapGetWidth(CJMP_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return bitmap->GetWidth();
}

uint32_t CJMP_Drawing_BitmapGetHeight(CJMP_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return bitmap->GetHeight();
}

CJMP_Drawing_ColorFormat CJMP_Drawing_BitmapGetColorFormat(CJMP_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return CJMP_COLOR_FORMAT_UNKNOWN;
    }
    return static_cast<CJMP_Drawing_ColorFormat>(bitmap->GetColorType());
}

CJMP_Drawing_AlphaFormat CJMP_Drawing_BitmapGetAlphaFormat(CJMP_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return CJMP_ALPHA_FORMAT_UNKNOWN;
    }
    return static_cast<CJMP_Drawing_AlphaFormat>(bitmap->GetAlphaType());
}
void* CJMP_Drawing_BitmapGetPixels(CJMP_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return bitmap->GetPixels();
}

void CJMP_Drawing_BitmapGetImageInfo(CJMP_Drawing_Bitmap* cBitmap, CJMP_Drawing_Image_Info* cImageInfo)
{
    if (cBitmap == nullptr || cImageInfo == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    ImageInfo imageInfo = CastToBitmap(cBitmap)->GetImageInfo();

    cImageInfo->width = imageInfo.GetWidth();
    cImageInfo->height = imageInfo.GetHeight();
    cImageInfo->colorType = static_cast<CJMP_Drawing_ColorFormat>(imageInfo.GetColorType());
    cImageInfo->alphaType = static_cast<CJMP_Drawing_AlphaFormat>(imageInfo.GetAlphaType());
}

bool CJMP_Drawing_BitmapReadPixels(CJMP_Drawing_Bitmap* cBitmap, const CJMP_Drawing_Image_Info* dstInfo, void* dstPixels,
    size_t dstRowBytes, int32_t srcX, int32_t srcY)
{
    if (cBitmap == nullptr || dstInfo == nullptr || dstPixels == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }

    ImageInfo imageInfo(dstInfo->width, dstInfo->height, static_cast<ColorType>(dstInfo->colorType),
        static_cast<AlphaType>(dstInfo->alphaType));

    return CastToBitmap(cBitmap)->ReadPixels(imageInfo, dstPixels, dstRowBytes, srcX, srcY);
}