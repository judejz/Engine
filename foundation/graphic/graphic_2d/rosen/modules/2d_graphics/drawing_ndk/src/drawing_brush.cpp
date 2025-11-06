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

#include "drawing_brush.h"

#include "drawing_canvas_utils.h"
#include "drawing_helper.h"

#include "draw/brush.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Brush* CastToBrush(Keels_Drawing_Brush* cBrush)
{
    return reinterpret_cast<Brush*>(cBrush);
}

static const Brush& CastToBrush(const Keels_Drawing_Brush& cBrush)
{
    return reinterpret_cast<const Brush&>(cBrush);
}

static ShaderEffect* CastToShaderEffect(Keels_Drawing_ShaderEffect* cShaderEffect)
{
    return reinterpret_cast<ShaderEffect*>(cShaderEffect);
}

static const Filter& CastToFilter(const Keels_Drawing_Filter& cFilter)
{
    return reinterpret_cast<const Filter&>(cFilter);
}

static const Filter* CastToFilter(const Keels_Drawing_Filter* cFilter)
{
    return reinterpret_cast<const Filter*>(cFilter);
}

Keels_Drawing_Brush* Keels_Drawing_BrushCreate()
{
    return (Keels_Drawing_Brush*)new Brush;
}

Keels_Drawing_Brush* Keels_Drawing_BrushCopy(Keels_Drawing_Brush* cBrush)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_Brush*)new Brush(*brush);
}

void Keels_Drawing_BrushDestroy(Keels_Drawing_Brush* cBrush)
{
    if (!cBrush) {
        return;
    }
    delete CastToBrush(cBrush);
}

bool Keels_Drawing_BrushIsAntiAlias(const Keels_Drawing_Brush* cBrush)
{
    if (cBrush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return CastToBrush(*cBrush).IsAntiAlias();
}

void Keels_Drawing_BrushSetAntiAlias(Keels_Drawing_Brush* cBrush, bool aa)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    brush->SetAntiAlias(aa);
}

uint32_t Keels_Drawing_BrushGetColor(const Keels_Drawing_Brush* cBrush)
{
    if (cBrush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToBrush(*cBrush).GetColor().CastToColorQuad();
}

void Keels_Drawing_BrushSetColor(Keels_Drawing_Brush* cBrush, uint32_t color)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    brush->SetColor(color);
}

uint8_t Keels_Drawing_BrushGetAlpha(const Keels_Drawing_Brush* cBrush)
{
    if (cBrush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToBrush(*cBrush).GetAlpha();
}

void Keels_Drawing_BrushSetAlpha(Keels_Drawing_Brush* cBrush, uint8_t alpha)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    brush->SetAlpha(alpha);
}

void Keels_Drawing_BrushSetShaderEffect(Keels_Drawing_Brush* cBrush, Keels_Drawing_ShaderEffect* cShaderEffect)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShaderEffect == nullptr) {
        brush->SetShaderEffect(nullptr);
        return;
    }
    brush->SetShaderEffect(std::shared_ptr<ShaderEffect> { CastToShaderEffect(cShaderEffect), [](auto p) {} });
}

void Keels_Drawing_BrushSetShadowLayer(Keels_Drawing_Brush* cBrush, Keels_Drawing_ShadowLayer* cShadowLayer)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShadowLayer == nullptr) {
        brush->SetLooper(nullptr);
        return;
    }
    auto blurDrawLooperHandle = Helper::CastTo<Keels_Drawing_ShadowLayer*, NativeHandle<BlurDrawLooper>*>(cShadowLayer);
    brush->SetLooper(blurDrawLooperHandle->value);
}

void Keels_Drawing_BrushSetFilter(Keels_Drawing_Brush* cBrush, Keels_Drawing_Filter* cFilter)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cFilter == nullptr) {
        Filter filter;
        brush->SetFilter(filter);
        return;
    }
    brush->SetFilter(CastToFilter(*cFilter));
}

void Keels_Drawing_BrushGetFilter(Keels_Drawing_Brush* cBrush, Keels_Drawing_Filter* cFilter)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Filter* filter = const_cast<Filter*>(CastToFilter(cFilter));
    if (filter == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *filter = brush->GetFilter();
}

void Keels_Drawing_BrushSetBlendMode(Keels_Drawing_Brush* cBrush, Keels_Drawing_BlendMode cBlendMode)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cBlendMode < KEELS_BLEND_MODE_CLEAR || cBlendMode > KEELS_BLEND_MODE_LUMINOSITY) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    brush->SetBlendMode(static_cast<BlendMode>(cBlendMode));
}

void Keels_Drawing_BrushReset(Keels_Drawing_Brush* cBrush)
{
    Brush* brush = CastToBrush(cBrush);
    if (brush == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    brush->Reset();
}
