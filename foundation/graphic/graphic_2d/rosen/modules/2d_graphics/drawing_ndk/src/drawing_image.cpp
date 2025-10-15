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

#include "drawing_image.h"

#include "drawing_canvas_utils.h"

#include "image/image.h"
#include "utils/data.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Image* CastToImage(Keels_Drawing_Image* cImage)
{
    return reinterpret_cast<Image*>(cImage);
}

static Bitmap& CastToBitmap(Keels_Drawing_Bitmap& cBitmap)
{
    return reinterpret_cast<Bitmap&>(cBitmap);
}

Keels_Drawing_Image* Keels_Drawing_ImageCreate()
{
    return (Keels_Drawing_Image*)new Image();
}

void Keels_Drawing_ImageDestroy(Keels_Drawing_Image* cImage)
{
    if (!cImage) {
        return;
    }
    delete CastToImage(cImage);
}

bool Keels_Drawing_ImageBuildFromBitmap(Keels_Drawing_Image* cImage, Keels_Drawing_Bitmap* cBitmap)
{
    if (cImage == nullptr || cBitmap == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return CastToImage(cImage)->BuildFromBitmap(CastToBitmap(*cBitmap));
}

int32_t Keels_Drawing_ImageGetWidth(Keels_Drawing_Image* cImage)
{
    if (cImage == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return CastToImage(cImage)->GetWidth();
}

int32_t Keels_Drawing_ImageGetHeight(Keels_Drawing_Image* cImage)
{
    if (cImage == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return CastToImage(cImage)->GetHeight();
}

void Keels_Drawing_ImageGetImageInfo(Keels_Drawing_Image* cImage, Keels_Drawing_Image_Info* cImageInfo)
{
    if (cImage == nullptr || cImageInfo == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    ImageInfo imageInfo = CastToImage(cImage)->GetImageInfo();

    cImageInfo->width = imageInfo.GetWidth();
    cImageInfo->height = imageInfo.GetHeight();
    cImageInfo->colorType = static_cast<Keels_Drawing_ColorFormat>(imageInfo.GetColorType());
    cImageInfo->alphaType = static_cast<Keels_Drawing_AlphaFormat>(imageInfo.GetAlphaType());
}