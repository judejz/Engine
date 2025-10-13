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

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static const Matrix* CastToMatrix(const CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static const Path* CastToPath(const CJMP_Drawing_Path* cPath)
{
    return reinterpret_cast<const Path*>(cPath);
}

static Path* CastToPath(CJMP_Drawing_Path* cPath)
{
    return reinterpret_cast<Path*>(cPath);
}

static Pen* CastToPen(CJMP_Drawing_Pen* cPen)
{
    return reinterpret_cast<Pen*>(cPen);
}

static const Pen& CastToPen(const CJMP_Drawing_Pen& cPen)
{
    return reinterpret_cast<const Pen&>(cPen);
}

static const Rect* CastToRect(const CJMP_Drawing_Rect* cRect)
{
    return reinterpret_cast<const Rect*>(cRect);
}

static ShaderEffect* CastToShaderEffect(CJMP_Drawing_ShaderEffect* cShaderEffect)
{
    return reinterpret_cast<ShaderEffect*>(cShaderEffect);
}

static const Filter& CastToFilter(const CJMP_Drawing_Filter& cFilter)
{
    return reinterpret_cast<const Filter&>(cFilter);
}

static const Filter* CastToFilter(const CJMP_Drawing_Filter* cFilter)
{
    return reinterpret_cast<const Filter*>(cFilter);
}

static CJMP_Drawing_PenLineCapStyle CapCastToCCap(Pen::CapStyle cap)
{
    CJMP_Drawing_PenLineCapStyle cCap = LINE_FLAT_CAP;
    switch (cap) {
        case Pen::CapStyle::FLAT_CAP:
            cCap = LINE_FLAT_CAP;
            break;
        case Pen::CapStyle::SQUARE_CAP:
            cCap = LINE_SQUARE_CAP;
            break;
        case Pen::CapStyle::ROUND_CAP:
            cCap = LINE_ROUND_CAP;
            break;
        default:
            break;
    }
    return cCap;
}

static Pen::CapStyle CCapCastToCap(CJMP_Drawing_PenLineCapStyle cCap)
{
    Pen::CapStyle cap = Pen::CapStyle::FLAT_CAP;
    switch (cCap) {
        case LINE_FLAT_CAP:
            cap = Pen::CapStyle::FLAT_CAP;
            break;
        case LINE_SQUARE_CAP:
            cap = Pen::CapStyle::SQUARE_CAP;
            break;
        case LINE_ROUND_CAP:
            cap = Pen::CapStyle::ROUND_CAP;
            break;
        default:
            break;
    }
    return cap;
}

CJMP_Drawing_Pen* CJMP_Drawing_PenCreate()
{
    return (CJMP_Drawing_Pen*)new Pen;
}

CJMP_Drawing_Pen* CJMP_Drawing_PenCopy(CJMP_Drawing_Pen* cPen)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (CJMP_Drawing_Pen*)new Pen(*pen);
}

void CJMP_Drawing_PenDestroy(CJMP_Drawing_Pen* cPen)
{
    if (!cPen) {
        return;
    }
    delete CastToPen(cPen);
}

bool CJMP_Drawing_PenIsAntiAlias(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return CastToPen(*cPen).IsAntiAlias();
}

void CJMP_Drawing_PenSetAntiAlias(CJMP_Drawing_Pen* cPen, bool aa)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetAntiAlias(aa);
}

uint32_t CJMP_Drawing_PenGetColor(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToPen(*cPen).GetColor().CastToColorQuad();
}

void CJMP_Drawing_PenSetColor(CJMP_Drawing_Pen* cPen, uint32_t color)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetColor(color);
}

uint8_t CJMP_Drawing_PenGetAlpha(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return CastToPen(*cPen).GetAlpha();
}

void CJMP_Drawing_PenSetAlpha(CJMP_Drawing_Pen* cPen, uint8_t alpha)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetAlpha(alpha);
}

float CJMP_Drawing_PenGetWidth(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return CastToPen(*cPen).GetWidth();
}

void CJMP_Drawing_PenSetWidth(CJMP_Drawing_Pen* cPen, float width)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetWidth(width);
}

float CJMP_Drawing_PenGetMiterLimit(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return CastToPen(*cPen).GetMiterLimit();
}

void CJMP_Drawing_PenSetMiterLimit(CJMP_Drawing_Pen* cPen, float miter)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetMiterLimit(miter);
}

CJMP_Drawing_PenLineCapStyle CJMP_Drawing_PenGetCap(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return LINE_FLAT_CAP;
    }
    Pen::CapStyle cap = CastToPen(*cPen).GetCapStyle();
    CJMP_Drawing_PenLineCapStyle cCap = CapCastToCCap(cap);
    return cCap;
}

void CJMP_Drawing_PenSetCap(CJMP_Drawing_Pen* cPen, CJMP_Drawing_PenLineCapStyle cCap)
{
    if (cCap < LINE_FLAT_CAP || cCap > LINE_ROUND_CAP) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Pen::CapStyle cap = CCapCastToCap(cCap);
    pen->SetCapStyle(cap);
}

CJMP_Drawing_PenLineJoinStyle CJMP_Drawing_PenGetJoin(const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return LINE_MITER_JOIN;
    }
    Pen::JoinStyle join = CastToPen(*cPen).GetJoinStyle();
    CJMP_Drawing_PenLineJoinStyle cJoin = static_cast<CJMP_Drawing_PenLineJoinStyle>(join);
    return cJoin;
}

void CJMP_Drawing_PenSetJoin(CJMP_Drawing_Pen* cPen, CJMP_Drawing_PenLineJoinStyle cJoin)
{
    if (cJoin < LINE_MITER_JOIN || cJoin > LINE_BEVEL_JOIN) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Pen::JoinStyle join = static_cast<Pen::JoinStyle>(cJoin);
    pen->SetJoinStyle(join);
}

void CJMP_Drawing_PenSetShaderEffect(CJMP_Drawing_Pen* cPen, CJMP_Drawing_ShaderEffect* cShaderEffect)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShaderEffect == nullptr) {
        pen->SetShaderEffect(nullptr);
        return;
    }
    pen->SetShaderEffect(std::shared_ptr<ShaderEffect> { CastToShaderEffect(cShaderEffect), [](auto p) {} });
}

void CJMP_Drawing_PenSetPathEffect(CJMP_Drawing_Pen* cPen, CJMP_Drawing_PathEffect* cPathEffect)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cPathEffect == nullptr) {
        pen->SetPathEffect(nullptr);
        return;
    }
    auto pathEffectHandle = Helper::CastTo<CJMP_Drawing_PathEffect*, NativeHandle<PathEffect>*>(cPathEffect);
    pen->SetPathEffect(pathEffectHandle->value);
}

void CJMP_Drawing_PenSetShadowLayer(CJMP_Drawing_Pen* cPen, CJMP_Drawing_ShadowLayer* cShadowlayer)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cShadowlayer == nullptr) {
        pen->SetLooper(nullptr);
        return;
    }
    auto blurDrawLooperHandle = Helper::CastTo<CJMP_Drawing_ShadowLayer*, NativeHandle<BlurDrawLooper>*>(cShadowlayer);
    pen->SetLooper(blurDrawLooperHandle->value);
}

void CJMP_Drawing_PenSetFilter(CJMP_Drawing_Pen* cPen, CJMP_Drawing_Filter* cFilter)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cFilter == nullptr) {
        Filter filter;
        pen->SetFilter(filter);
        return;
    }
    pen->SetFilter(CastToFilter(*cFilter));
}

void CJMP_Drawing_PenGetFilter(CJMP_Drawing_Pen* cPen, CJMP_Drawing_Filter* cFilter)
{
    Pen* pen = CastToPen(cPen);
    Filter* filter = const_cast<Filter*>(CastToFilter(cFilter));
    if (pen == nullptr || filter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *filter = pen->GetFilter();
}

void CJMP_Drawing_PenSetBlendMode(CJMP_Drawing_Pen* cPen, CJMP_Drawing_BlendMode cBlendMode)
{
    if (cBlendMode < CJMP_BLEND_MODE_CLEAR || cBlendMode > CJMP_BLEND_MODE_LUMINOSITY) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->SetBlendMode(static_cast<BlendMode>(cBlendMode));
}

bool CJMP_Drawing_PenGetFillPath(CJMP_Drawing_Pen* cPen, const CJMP_Drawing_Path* src, CJMP_Drawing_Path* dst,
    const CJMP_Drawing_Rect* cRect, const CJMP_Drawing_Matrix* cMatrix)
{
    Pen* pen = CastToPen(cPen);
    const Path* srcPath = CastToPath(src);
    Path* dstPath = CastToPath(dst);
    if (!pen || !srcPath || !dstPath) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return pen->GetFillPath(
        *srcPath, *dstPath, cRect ? CastToRect(cRect) : nullptr, cMatrix ? *CastToMatrix(cMatrix) : Matrix());
}

void CJMP_Drawing_PenReset(CJMP_Drawing_Pen* cPen)
{
    Pen* pen = CastToPen(cPen);
    if (pen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    pen->Reset();
}