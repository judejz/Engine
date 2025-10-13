/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "drawing_shader_effect.h"

#include "drawing_canvas_utils.h"

#include "effect/shader_effect.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static const Point* CastToPoint(const CJMP_Drawing_Point* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

static const Point* CastToPoint(const CJMP_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

static const Image& CastToImage(const CJMP_Drawing_Image& cImage)
{
    return reinterpret_cast<const Image&>(cImage);
}

static const SamplingOptions& CastToSamplingOptions(const CJMP_Drawing_SamplingOptions& cSamplingOptions)
{
    return reinterpret_cast<const SamplingOptions&>(cSamplingOptions);
}

static const Matrix* CastToMatrix(const CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static ShaderEffect* CastToShaderEffect(CJMP_Drawing_ShaderEffect* cShaderEffect)
{
    return reinterpret_cast<ShaderEffect*>(cShaderEffect);
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateColorShader(const uint32_t color)
{
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::COLOR_SHADER, color);
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateLinearGradient(const CJMP_Drawing_Point* cStartPt,
    const CJMP_Drawing_Point* cEndPt, const uint32_t* colors, const float* pos, uint32_t size,
    CJMP_Drawing_TileMode cTileMode)
{
    if (cStartPt == nullptr || cEndPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
    }
    if (pos != nullptr) {
        for (uint32_t i = 0; i < size; i++) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::LINEAR_GRADIENT,
        *CastToPoint(cStartPt), *CastToPoint(cEndPt), colorsVector, posVector, static_cast<TileMode>(cTileMode));
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(const CJMP_Drawing_Point2D* startPt,
    const CJMP_Drawing_Point2D* endPt, const uint32_t* colors, const float* pos, uint32_t size,
    CJMP_Drawing_TileMode cTileMode, const CJMP_Drawing_Matrix* cMatrix)
{
    if (startPt == nullptr || endPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
    }
    if (pos != nullptr) {
        for (uint32_t i = 0; i < size; i++) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::LINEAR_GRADIENT,
        *CastToPoint(startPt), *CastToPoint(endPt), colorsVector, posVector, static_cast<TileMode>(cTileMode),
        cMatrix ? CastToMatrix(cMatrix) : nullptr);
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateRadialGradient(const CJMP_Drawing_Point* cCenterPt, float radius,
    const uint32_t* colors, const float* pos, uint32_t size, CJMP_Drawing_TileMode cTileMode)
{
    if (cCenterPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
        if (pos) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::RADIAL_GRADIENT,
        *CastToPoint(cCenterPt), radius, colorsVector, posVector, static_cast<TileMode>(cTileMode));
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(const CJMP_Drawing_Point2D* centerPt,
    float radius, const uint32_t* colors, const float* pos, uint32_t size, CJMP_Drawing_TileMode cTileMode,
    const CJMP_Drawing_Matrix* cMatrix)
{
    if (centerPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
        if (pos) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::RADIAL_GRADIENT,
        *CastToPoint(centerPt), radius, colorsVector, posVector, static_cast<TileMode>(cTileMode),
        cMatrix ? CastToMatrix(cMatrix) : nullptr);
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateSweepGradient(const CJMP_Drawing_Point* cCenterPt,
    const uint32_t* colors, const float* pos, uint32_t size, CJMP_Drawing_TileMode cTileMode)
{
    if (cCenterPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
        if (pos) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::SWEEP_GRADIENT,
        *CastToPoint(cCenterPt), colorsVector, posVector, static_cast<TileMode>(cTileMode), 0, 360,
        nullptr); // 360: endAngle
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateImageShader(CJMP_Drawing_Image* cImage, CJMP_Drawing_TileMode tileX,
    CJMP_Drawing_TileMode tileY, const CJMP_Drawing_SamplingOptions* cSampling, const CJMP_Drawing_Matrix* cMatrix)
{
    if (cImage == nullptr || cSampling == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (tileX < CLAMP || tileX > DECAL || tileY < CLAMP || tileY > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    if (cMatrix == nullptr) {
        Matrix matrix;
        return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::IMAGE, CastToImage(*cImage),
            static_cast<TileMode>(tileX), static_cast<TileMode>(tileY), CastToSamplingOptions(*cSampling), matrix);
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::IMAGE, CastToImage(*cImage),
        static_cast<TileMode>(tileX), static_cast<TileMode>(tileY), CastToSamplingOptions(*cSampling),
        *CastToMatrix(cMatrix));
}

CJMP_Drawing_ShaderEffect* CJMP_Drawing_ShaderEffectCreateTwoPointConicalGradient(const CJMP_Drawing_Point2D* startPt,
    float startRadius, const CJMP_Drawing_Point2D* endPt, float endRadius, const uint32_t* colors, const float* pos,
    uint32_t size, CJMP_Drawing_TileMode cTileMode, const CJMP_Drawing_Matrix* cMatrix)
{
    if (startPt == nullptr || endPt == nullptr || colors == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTileMode < CLAMP || cTileMode > DECAL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    std::vector<ColorQuad> colorsVector;
    std::vector<scalar> posVector;
    for (uint32_t i = 0; i < size; i++) {
        colorsVector.emplace_back(colors[i]);
        if (pos) {
            posVector.emplace_back(pos[i]);
        }
    }
    return (CJMP_Drawing_ShaderEffect*)new ShaderEffect(ShaderEffect::ShaderEffectType::CONICAL_GRADIENT,
        *CastToPoint(startPt), startRadius, *CastToPoint(endPt), endRadius, colorsVector, posVector,
        static_cast<TileMode>(cTileMode), cMatrix ? CastToMatrix(cMatrix) : nullptr);
}

void CJMP_Drawing_ShaderEffectDestroy(CJMP_Drawing_ShaderEffect* cShaderEffect)
{
    if (!cShaderEffect) {
        return;
    }
    delete CastToShaderEffect(cShaderEffect);
}
