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

#include "drawing_color_filter.h"

#include "drawing_canvas_utils.h"

#include "utils/log.h"
#include "effect/color_filter.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static ColorFilter* CastToColorFilter(Keels_Drawing_ColorFilter* cColorFilter)
{
    return reinterpret_cast<ColorFilter*>(cColorFilter);
}

static ColorFilter& CastToColorFilter(Keels_Drawing_ColorFilter& cColorFilter)
{
    return reinterpret_cast<ColorFilter&>(cColorFilter);
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateBlendMode(uint32_t color, Keels_Drawing_BlendMode cBlendMode)
{
    return (Keels_Drawing_ColorFilter*)new ColorFilter(
        ColorFilter::FilterType::BLEND_MODE, color, static_cast<BlendMode>(cBlendMode));
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateCompose(
    Keels_Drawing_ColorFilter* colorFilter1, Keels_Drawing_ColorFilter* colorFilter2)
{
    if (colorFilter1 == nullptr || colorFilter2 == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_ColorFilter*)new ColorFilter(
        ColorFilter::FilterType::COMPOSE, CastToColorFilter(*colorFilter1), CastToColorFilter(*colorFilter2));
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateMatrix(const float matrix[20])
{
    if (matrix == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_ColorFilter*)new ColorFilter(ColorFilter::FilterType::MATRIX, matrix);
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateLinearToSrgbGamma()
{
    return (Keels_Drawing_ColorFilter*)new ColorFilter(ColorFilter::FilterType::LINEAR_TO_SRGB_GAMMA);
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateSrgbGammaToLinear()
{
    return (Keels_Drawing_ColorFilter*)new ColorFilter(ColorFilter::FilterType::SRGB_GAMMA_TO_LINEAR);
}

Keels_Drawing_ColorFilter* Keels_Drawing_ColorFilterCreateLuma()
{
    return (Keels_Drawing_ColorFilter*)new ColorFilter(ColorFilter::FilterType::LUMA);
}

void Keels_Drawing_ColorFilterDestroy(Keels_Drawing_ColorFilter* cColorFilter)
{
    if (!cColorFilter) {
        return;
    }
    delete CastToColorFilter(cColorFilter);
}
