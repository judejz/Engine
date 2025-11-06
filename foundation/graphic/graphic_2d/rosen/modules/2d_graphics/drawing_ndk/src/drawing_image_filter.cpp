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

#include "drawing_image_filter.h"

#include "drawing_canvas_utils.h"

#include "effect/image_filter.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static ColorFilter* CastToColorFilter(Keels_Drawing_ColorFilter* cColorFilter)
{
    return reinterpret_cast<ColorFilter*>(cColorFilter);
}

static std::shared_ptr<ImageFilter> CastToImageFilter(Keels_Drawing_ImageFilter* cImageFilter)
{
    return std::shared_ptr<ImageFilter> { reinterpret_cast<ImageFilter*>(cImageFilter), [](auto p) {} };
}

Keels_Drawing_ImageFilter* Keels_Drawing_ImageFilterCreateBlur(
    float sigmaX, float sigmaY, Keels_Drawing_TileMode cTileMode, Keels_Drawing_ImageFilter* input)
{
    return (Keels_Drawing_ImageFilter*)new ImageFilter(ImageFilter::FilterType::BLUR, sigmaX, sigmaY,
        static_cast<TileMode>(cTileMode), CastToImageFilter(input), ImageBlurType::GAUSS);
}

Keels_Drawing_ImageFilter* Keels_Drawing_ImageFilterCreateFromColorFilter(
    Keels_Drawing_ColorFilter* cf, Keels_Drawing_ImageFilter* input)
{
    if (cf == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_ImageFilter*)new ImageFilter(
        ImageFilter::FilterType::COLOR_FILTER, *CastToColorFilter(cf), CastToImageFilter(input));
}

void Keels_Drawing_ImageFilterDestroy(Keels_Drawing_ImageFilter* cImageFilter)
{
    if (!cImageFilter) {
        return;
    }
    delete reinterpret_cast<ImageFilter*>(cImageFilter);
}
