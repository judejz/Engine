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

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Image* CastToImage(CJMP_Drawing_Image* cImage)
{
    return reinterpret_cast<Image*>(cImage);
}

static Bitmap& CastToBitmap(CJMP_Drawing_Bitmap& cBitmap)
{
    return reinterpret_cast<Bitmap&>(cBitmap);
}

CJMP_Drawing_Image* CJMP_Drawing_ImageCreate()
{
    return (CJMP_Drawing_Image*)new Image();
}

void CJMP_Drawing_ImageDestroy(CJMP_Drawing_Image* cImage)
{
    if (!cImage) {
        return;
    }
    delete CastToImage(cImage);
}

bool CJMP_Drawing_ImageBuildFromBitmap(CJMP_Drawing_Image* cImage, CJMP_Drawing_Bitmap* cBitmap)
{
    if (cImage == nullptr || cBitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return CastToImage(cImage)->BuildFromBitmap(CastToBitmap(*cBitmap));
}

int32_t CJMP_Drawing_ImageGetWidth(CJMP_Drawing_Image* cImage)
{
    if (cImage == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return CastToImage(cImage)->GetWidth();
}

int32_t CJMP_Drawing_ImageGetHeight(CJMP_Drawing_Image* cImage)
{
    if (cImage == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return CastToImage(cImage)->GetHeight();
}

void CJMP_Drawing_ImageGetImageInfo(CJMP_Drawing_Image* cImage, CJMP_Drawing_Image_Info* cImageInfo)
{
    if (cImage == nullptr || cImageInfo == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    ImageInfo imageInfo = CastToImage(cImage)->GetImageInfo();

    cImageInfo->width = imageInfo.GetWidth();
    cImageInfo->height = imageInfo.GetHeight();
    cImageInfo->colorType = static_cast<CJMP_Drawing_ColorFormat>(imageInfo.GetColorType());
    cImageInfo->alphaType = static_cast<CJMP_Drawing_AlphaFormat>(imageInfo.GetAlphaType());
}