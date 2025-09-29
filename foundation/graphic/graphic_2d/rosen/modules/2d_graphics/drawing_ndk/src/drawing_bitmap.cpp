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

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Bitmap* CastToBitmap(Keels_Drawing_Bitmap* cBitmap)
{
    return reinterpret_cast<Bitmap*>(cBitmap);
}

Keels_Drawing_Bitmap* Keels_Drawing_BitmapCreate()
{
    return (Keels_Drawing_Bitmap*)new Bitmap;
}

void Keels_Drawing_BitmapDestroy(Keels_Drawing_Bitmap* cBitmap)
{
    if (!cBitmap) {
        return;
    }
    delete CastToBitmap(cBitmap);
}

Keels_Drawing_Bitmap* Keels_Drawing_BitmapCreateFromPixels(Keels_Drawing_Image_Info* cImageInfo, void* pixels, uint32_t rowBytes)
{
    if (cImageInfo == nullptr || pixels == nullptr || rowBytes == 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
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
    return (Keels_Drawing_Bitmap*)bitmap;
}

void Keels_Drawing_BitmapBuild(Keels_Drawing_Bitmap* cBitmap, const uint32_t width, const uint32_t height,
    const Keels_Drawing_BitmapFormat* cBitmapFormat)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr || cBitmapFormat == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    BitmapFormat format { static_cast<ColorType>(cBitmapFormat->colorFormat),
        static_cast<AlphaType>(cBitmapFormat->alphaFormat) };
    bitmap->Build(width, height, format);
}

uint32_t Keels_Drawing_BitmapGetWidth(Keels_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return bitmap->GetWidth();
}

uint32_t Keels_Drawing_BitmapGetHeight(Keels_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return bitmap->GetHeight();
}

Keels_Drawing_ColorFormat Keels_Drawing_BitmapGetColorFormat(Keels_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return KEELS_COLOR_FORMAT_UNKNOWN;
    }
    return static_cast<Keels_Drawing_ColorFormat>(bitmap->GetColorType());
}

Keels_Drawing_AlphaFormat Keels_Drawing_BitmapGetAlphaFormat(Keels_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return KEELS_ALPHA_FORMAT_UNKNOWN;
    }
    return static_cast<Keels_Drawing_AlphaFormat>(bitmap->GetAlphaType());
}
void* Keels_Drawing_BitmapGetPixels(Keels_Drawing_Bitmap* cBitmap)
{
    Bitmap* bitmap = CastToBitmap(cBitmap);
    if (bitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return bitmap->GetPixels();
}

void Keels_Drawing_BitmapGetImageInfo(Keels_Drawing_Bitmap* cBitmap, Keels_Drawing_Image_Info* cImageInfo)
{
    if (cBitmap == nullptr || cImageInfo == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    ImageInfo imageInfo = CastToBitmap(cBitmap)->GetImageInfo();

    cImageInfo->width = imageInfo.GetWidth();
    cImageInfo->height = imageInfo.GetHeight();
    cImageInfo->colorType = static_cast<Keels_Drawing_ColorFormat>(imageInfo.GetColorType());
    cImageInfo->alphaType = static_cast<Keels_Drawing_AlphaFormat>(imageInfo.GetAlphaType());
}

bool Keels_Drawing_BitmapReadPixels(Keels_Drawing_Bitmap* cBitmap, const Keels_Drawing_Image_Info* dstInfo, void* dstPixels,
    size_t dstRowBytes, int32_t srcX, int32_t srcY)
{
    if (cBitmap == nullptr || dstInfo == nullptr || dstPixels == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }

    ImageInfo imageInfo(dstInfo->width, dstInfo->height, static_cast<ColorType>(dstInfo->colorType),
        static_cast<AlphaType>(dstInfo->alphaType));

    return CastToBitmap(cBitmap)->ReadPixels(imageInfo, dstPixels, dstRowBytes, srcX, srcY);
}