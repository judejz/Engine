/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "pen_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_filter.h"
#include "drawing_matrix.h"
#include "drawing_path.h"
#include "drawing_path_effect.h"
#include "drawing_pen.h"
#include "drawing_rect.h"
#include "drawing_shader_effect.h"
#include "drawing_shadow_layer.h"
#include "drawing_types.h"
#include "draw/brush.h"

namespace Keels {
namespace Rosen {
namespace Drawing {
namespace {
constexpr uint32_t MAX_ARRAY_SIZE = 5000;
constexpr uint32_t PATH_CONST = 2;
constexpr uint32_t PATH_THREE = 3;
constexpr uint32_t PATH_TWENTY_NINE = 29;
} // namespace

void PenFuzzTest000(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t aa = GetObject<uint32_t>();
    uint32_t color = GetObject<uint32_t>();
    uint8_t alpha = GetObject<uint8_t>();
    float width = GetObject<float>();
    float miter = GetObject<float>();

    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();

    Keels_Drawing_PenSetAntiAlias(nullptr, static_cast<bool>(aa % PATH_CONST));
    Keels_Drawing_PenSetAntiAlias(pen, static_cast<bool>(aa % PATH_CONST));
    Keels_Drawing_PenIsAntiAlias(nullptr);
    Keels_Drawing_PenIsAntiAlias(pen);

    Keels_Drawing_PenSetColor(nullptr, color);
    Keels_Drawing_PenSetColor(pen, color);
    Keels_Drawing_PenGetColor(nullptr);
    Keels_Drawing_PenGetColor(pen);

    Keels_Drawing_PenSetAlpha(nullptr, alpha);
    Keels_Drawing_PenSetAlpha(pen, alpha);
    Keels_Drawing_PenGetAlpha(nullptr);
    Keels_Drawing_PenGetAlpha(pen);

    Keels_Drawing_PenSetWidth(nullptr, width);
    Keels_Drawing_PenSetWidth(pen, width);
    Keels_Drawing_PenGetWidth(nullptr);
    Keels_Drawing_PenGetWidth(pen);

    Keels_Drawing_PenSetMiterLimit(nullptr, miter);
    Keels_Drawing_PenSetMiterLimit(pen, miter);
    Keels_Drawing_PenGetMiterLimit(nullptr);
    Keels_Drawing_PenGetMiterLimit(pen);

    Keels_Drawing_PenReset(nullptr);
    Keels_Drawing_PenReset(pen);

    Keels_Drawing_PenDestroy(pen);
}

void PenFuzzTest001(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t enum_1 = GetObject<uint32_t>();
    uint32_t color = GetObject<uint32_t>();

    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();

    Keels_Drawing_PenSetCap(nullptr, static_cast<Keels_Drawing_PenLineCapStyle>(enum_1 % PATH_THREE));
    Keels_Drawing_PenSetCap(pen, static_cast<Keels_Drawing_PenLineCapStyle>(enum_1 % PATH_THREE));
    Keels_Drawing_PenGetCap(nullptr);
    Keels_Drawing_PenGetCap(pen);

    Keels_Drawing_PenSetJoin(nullptr, static_cast<Keels_Drawing_PenLineJoinStyle>(enum_1 % PATH_THREE));
    Keels_Drawing_PenSetJoin(pen, static_cast<Keels_Drawing_PenLineJoinStyle>(enum_1 % PATH_THREE));
    Keels_Drawing_PenGetJoin(nullptr);
    Keels_Drawing_PenGetJoin(pen);

    Keels_Drawing_ShaderEffect* cShaderEffect = Keels_Drawing_ShaderEffectCreateColorShader(color);
    Keels_Drawing_PenSetShaderEffect(nullptr, cShaderEffect);
    Keels_Drawing_PenSetShaderEffect(pen, nullptr);
    Keels_Drawing_PenSetShaderEffect(pen, cShaderEffect);

    Keels_Drawing_ShaderEffectDestroy(cShaderEffect);
    Keels_Drawing_PenDestroy(pen);
}

void PenFuzzTest002(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    float blurRadius = GetObject<float>();
    float x = GetObject<float>();
    float y = GetObject<float>();
    uint32_t color = GetObject<uint32_t>();
    uint32_t cBlendMode = GetObject<uint32_t>();
    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();

    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_ShadowLayer* cShadowlayer = Keels_Drawing_ShadowLayerCreate(blurRadius, x, y, color);
    Keels_Drawing_PenSetShadowLayer(nullptr, cShadowlayer);
    Keels_Drawing_PenSetShadowLayer(pen, nullptr);
    Keels_Drawing_PenSetShadowLayer(pen, cShadowlayer);

    Keels_Drawing_Filter* cFilter = Keels_Drawing_FilterCreate();
    Keels_Drawing_PenSetFilter(nullptr, cFilter);
    Keels_Drawing_PenSetFilter(pen, nullptr);
    Keels_Drawing_PenSetFilter(pen, cFilter);
    Keels_Drawing_PenGetFilter(nullptr, cFilter);
    Keels_Drawing_PenGetFilter(pen, nullptr);
    Keels_Drawing_PenGetFilter(pen, cFilter);

    Keels_Drawing_PenSetBlendMode(nullptr, static_cast<Keels_Drawing_BlendMode>(cBlendMode % PATH_TWENTY_NINE));
    Keels_Drawing_PenSetBlendMode(pen, static_cast<Keels_Drawing_BlendMode>(cBlendMode % PATH_TWENTY_NINE));

    Keels_Drawing_Path* src = Keels_Drawing_PathCreate();
    Keels_Drawing_Path* dst = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* cRect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_Matrix* cMatrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_PenGetFillPath(nullptr, src, dst, cRect, cMatrix);
    Keels_Drawing_PenGetFillPath(pen, nullptr, dst, cRect, cMatrix);
    Keels_Drawing_PenGetFillPath(pen, src, nullptr, cRect, cMatrix);
    Keels_Drawing_PenGetFillPath(pen, src, dst, cRect, cMatrix);

    Keels_Drawing_RectDestroy(cRect);
    Keels_Drawing_MatrixDestroy(cMatrix);
    Keels_Drawing_PathDestroy(src);
    Keels_Drawing_PathDestroy(dst);
    Keels_Drawing_FilterDestroy(cFilter);
    Keels_Drawing_ShadowLayerDestroy(cShadowlayer);
    Keels_Drawing_PenDestroy(pen);
}

void PenFuzzTest003(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    float phase = GetObject<float>();

    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Pen* pen1 = Keels_Drawing_PenCopy(nullptr);
    pen1 = Keels_Drawing_PenCopy(pen);

    uint32_t size_temp = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    uint32_t size_path = size_temp - (size_temp % PATH_CONST) + PATH_CONST;
    float* intervals = new float[size_path];
    for (size_t i = 0; i < size_path; i++) {
        intervals[i] = GetObject<float>();
    }
    Keels_Drawing_PathEffect* PathEffect = Keels_Drawing_CreateDashPathEffect(intervals, size_path, phase);
    Keels_Drawing_PenSetPathEffect(nullptr, PathEffect);
    Keels_Drawing_PenSetPathEffect(pen, nullptr);
    Keels_Drawing_PenSetPathEffect(pen, PathEffect);
    if (intervals != nullptr) {
        delete[] intervals;
        intervals = nullptr;
    }
    Keels_Drawing_PathEffectDestroy(PathEffect);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_PenDestroy(pen1);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::PenFuzzTest000(data, size);
    Keels::Rosen::Drawing::PenFuzzTest001(data, size);
    Keels::Rosen::Drawing::PenFuzzTest002(data, size);
    Keels::Rosen::Drawing::PenFuzzTest003(data, size);
    return 0;
}
