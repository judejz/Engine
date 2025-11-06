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

#include "drawing_pen.h"

#include "drawing_canvas_utils.h"
#include "drawing_helper.h"

#include "draw/pen.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static const Matrix* CastToMatrix(const Keels_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static const Path* CastToPath(const Keels_Drawing_Path* cPath)
{
    return reinterpret_cast<const Path*>(cPath);
}

static Path* CastToPath(Keels_Drawing_Path* cPath)
{
    return reinterpret_cast<Path*>(cPath);
}

static Pen* CastToPen(Keels_Drawing_Pen* cPen)
{
    return reinterpret_cast<Pen*>(cPen);
}

static const Pen& CastToPen(const Keels_Drawing_Pen& cPen)
{
    return reinterpret_cast<const Pen&>(cPen);
}

static const Rect* CastToRect(const Keels_Drawing_Rect* cRect)
{
    return reinterpret_cast<const Rect*>(cRect);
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

static Keels_Drawing_PenLineCapStyle CapCastToCCap(Pen::CapStyle cap)
{
    Keels_Drawing_PenLineCapStyle cCap = KEELS_LINE_FLAT_CAP;
    switch (cap) {
        case Pen::CapStyle::FLAT_CAP:
            cCap = KEELS_LINE_FLAT_CAP;
            break;
        case Pen::CapStyle::SQUARE_CAP:
            cCap = KEELS_LINE_SQUARE_CAP;
            break;
        case Pen::CapStyle::ROUND_CAP:
            cCap = KEELS_LINE_ROUND_CAP;
            break;
        default:
            break;
    }
    return cCap;
}

static Pen::CapStyle CCapCastToCap(Keels_Drawing_PenLineCapStyle cCap)
{
    Pen::CapStyle cap = Pen::CapStyle::FLAT_CAP;
    switch (cCap) {
        case KEELS_LINE_FLAT_CAP:
            cap = Pen::CapStyle::FLAT_CAP;
            break;
        case KEELS_LINE_SQUARE_CAP:
            cap = Pen::CapStyle::SQUARE_CAP;
            break;
        case KEELS_LINE_ROUND_CAP:
            cap = Pen::CapStyle::ROUND_CAP;
            break;
        default:
            break;
    }
    return cap;
}

Keels_Drawing_Pen* Keels_Drawing_PenCreate()
{
    return (Keels_Drawing_Pen*)new Pen;
}

Keels_Drawing_Pen* Keels_Drawing_PenCopy(Keels_Drawing_Pen* cPen)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_Pen*)new Pen(*pen);
}

void Keels_Drawing_PenDestroy(Keels_Drawing_Pen* cPen)
{
    if (!cPen) {
        return;
    }
    delete CastToPen(cPen);
}

bool Keels_Drawing_PenIsAntiAlias(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return CastToPen(*cPen).IsAntiAlias();
}

void Keels_Drawing_PenSetAntiAlias(Keels_Drawing_Pen* cPen, bool aa)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetAntiAlias(aa);
}

uint32_t Keels_Drawing_PenGetColor(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToPen(*cPen).GetColor().CastToColorQuad();
}

void Keels_Drawing_PenSetColor(Keels_Drawing_Pen* cPen, uint32_t color)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetColor(color);
}

uint8_t Keels_Drawing_PenGetAlpha(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToPen(*cPen).GetAlpha();
}

void Keels_Drawing_PenSetAlpha(Keels_Drawing_Pen* cPen, uint8_t alpha)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetAlpha(alpha);
}

float Keels_Drawing_PenGetWidth(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return CastToPen(*cPen).GetWidth();
}

void Keels_Drawing_PenSetWidth(Keels_Drawing_Pen* cPen, float width)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetWidth(width);
}

float Keels_Drawing_PenGetMiterLimit(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return CastToPen(*cPen).GetMiterLimit();
}

void Keels_Drawing_PenSetMiterLimit(Keels_Drawing_Pen* cPen, float miter)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetMiterLimit(miter);
}

Keels_Drawing_PenLineCapStyle Keels_Drawing_PenGetCap(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return KEELS_LINE_FLAT_CAP;
    }
    Pen::CapStyle cap = CastToPen(*cPen).GetCapStyle();
    Keels_Drawing_PenLineCapStyle cCap = CapCastToCCap(cap);
    return cCap;
}

void Keels_Drawing_PenSetCap(Keels_Drawing_Pen* cPen, Keels_Drawing_PenLineCapStyle cCap)
{
    if (cCap < KEELS_LINE_FLAT_CAP || cCap > KEELS_LINE_ROUND_CAP) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Pen::CapStyle cap = CCapCastToCap(cCap);
    pen->SetCapStyle(cap);
}

Keels_Drawing_PenLineJoinStyle Keels_Drawing_PenGetJoin(const Keels_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return KEELS_LINE_MITER_JOIN;
    }
    Pen::JoinStyle join = CastToPen(*cPen).GetJoinStyle();
    Keels_Drawing_PenLineJoinStyle cJoin = static_cast<Keels_Drawing_PenLineJoinStyle>(join);
    return cJoin;
}

void Keels_Drawing_PenSetJoin(Keels_Drawing_Pen* cPen, Keels_Drawing_PenLineJoinStyle cJoin)
{
    if (cJoin < KEELS_LINE_MITER_JOIN || cJoin > KEELS_LINE_BEVEL_JOIN) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Pen::JoinStyle join = static_cast<Pen::JoinStyle>(cJoin);
    pen->SetJoinStyle(join);
}

void Keels_Drawing_PenSetShaderEffect(Keels_Drawing_Pen* cPen, Keels_Drawing_ShaderEffect* cShaderEffect)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShaderEffect == nullptr) {
        pen->SetShaderEffect(nullptr);
        return;
    }
    pen->SetShaderEffect(std::shared_ptr<ShaderEffect> { CastToShaderEffect(cShaderEffect), [](auto p) {} });
}

void Keels_Drawing_PenSetPathEffect(Keels_Drawing_Pen* cPen, Keels_Drawing_PathEffect* cPathEffect)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cPathEffect == nullptr) {
        pen->SetPathEffect(nullptr);
        return;
    }
    auto pathEffectHandle = Helper::CastTo<Keels_Drawing_PathEffect*, NativeHandle<PathEffect>*>(cPathEffect);
    pen->SetPathEffect(pathEffectHandle->value);
}

void Keels_Drawing_PenSetShadowLayer(Keels_Drawing_Pen* cPen, Keels_Drawing_ShadowLayer* cShadowlayer)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShadowlayer == nullptr) {
        pen->SetLooper(nullptr);
        return;
    }
    auto blurDrawLooperHandle = Helper::CastTo<Keels_Drawing_ShadowLayer*, NativeHandle<BlurDrawLooper>*>(cShadowlayer);
    pen->SetLooper(blurDrawLooperHandle->value);
}

void Keels_Drawing_PenSetFilter(Keels_Drawing_Pen* cPen, Keels_Drawing_Filter* cFilter)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cFilter == nullptr) {
        Filter filter;
        pen->SetFilter(filter);
        return;
    }
    pen->SetFilter(CastToFilter(*cFilter));
}

void Keels_Drawing_PenGetFilter(Keels_Drawing_Pen* cPen, Keels_Drawing_Filter* cFilter)
{
    Pen* pen = CastToPen(cPen);
    Filter* filter = const_cast<Filter*>(CastToFilter(cFilter));
    if (pen == nullptr || filter == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *filter = pen->GetFilter();
}

void Keels_Drawing_PenSetBlendMode(Keels_Drawing_Pen* cPen, Keels_Drawing_BlendMode cBlendMode)
{
    if (cBlendMode < KEELS_BLEND_MODE_CLEAR || cBlendMode > KEELS_BLEND_MODE_LUMINOSITY) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetBlendMode(static_cast<BlendMode>(cBlendMode));
}

bool Keels_Drawing_PenGetFillPath(Keels_Drawing_Pen* cPen, const Keels_Drawing_Path* src, Keels_Drawing_Path* dst,
    const Keels_Drawing_Rect* cRect, const Keels_Drawing_Matrix* cMatrix)
{
    Pen* pen = CastToPen(cPen);
    const Path* srcPath = CastToPath(src);
    Path* dstPath = CastToPath(dst);
    if (!pen || !srcPath || !dstPath) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return pen->GetFillPath(
        *srcPath, *dstPath, cRect ? CastToRect(cRect) : nullptr, cMatrix ? *CastToMatrix(cMatrix) : Matrix());
}

void Keels_Drawing_PenReset(Keels_Drawing_Pen* cPen)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->Reset();
}