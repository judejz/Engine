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

#include "brush_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_brush.h"
#include "drawing_filter.h"
#include "drawing_shader_effect.h"
#include "drawing_shadow_layer.h"
#include "drawing_types.h"
#include "draw/brush.h"

namespace Keels {
namespace Rosen {
namespace Drawing {
namespace {
constexpr uint32_t PATH_TWO = 2;
constexpr uint32_t PATH_TWENTY_NINE = 29;
} // namespace

void BrushFuzzTest000(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t aa = GetObject<uint32_t>();
    uint32_t color = GetObject<uint32_t>();
    uint8_t alpha = GetObject<uint8_t>();

    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_Brush* brush1 = Keels_Drawing_BrushCopy(nullptr);
    brush1 = Keels_Drawing_BrushCopy(brush);

    Keels_Drawing_BrushSetAntiAlias(nullptr, static_cast<bool>(aa % PATH_TWO));
    Keels_Drawing_BrushSetAntiAlias(brush, static_cast<bool>(aa % PATH_TWO));
    Keels_Drawing_BrushIsAntiAlias(nullptr);
    Keels_Drawing_BrushIsAntiAlias(brush);
    Keels_Drawing_BrushSetColor(nullptr, color);
    Keels_Drawing_BrushSetColor(brush, color);
    Keels_Drawing_BrushGetColor(nullptr);
    Keels_Drawing_BrushGetColor(brush);
    Keels_Drawing_BrushSetAlpha(nullptr, alpha);
    Keels_Drawing_BrushSetAlpha(brush, alpha);
    Keels_Drawing_BrushGetAlpha(nullptr);
    Keels_Drawing_BrushGetAlpha(brush);

    Keels_Drawing_Filter* Filter = Keels_Drawing_FilterCreate();
    Keels_Drawing_BrushSetFilter(nullptr, Filter);
    Keels_Drawing_BrushSetFilter(brush, nullptr);
    Keels_Drawing_BrushSetFilter(brush, Filter);
    Keels_Drawing_BrushGetFilter(nullptr, Filter);
    Keels_Drawing_BrushGetFilter(brush, nullptr);
    Keels_Drawing_BrushGetFilter(brush, Filter);
    Keels_Drawing_BrushReset(nullptr);
    Keels_Drawing_BrushReset(brush);

    Keels_Drawing_FilterDestroy(Filter);
    Keels_Drawing_BrushDestroy(brush1);
    Keels_Drawing_BrushDestroy(brush);
}

void BrushFuzzTest001(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t color = GetObject<uint32_t>();
    float blurRadius = GetObject<float>();
    float x = GetObject<float>();
    float y = GetObject<float>();
    uint32_t enum_1 = GetObject<uint32_t>();

    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();

    Keels_Drawing_ShaderEffect* ShaderEffect = Keels_Drawing_ShaderEffectCreateColorShader(color);
    Keels_Drawing_BrushSetShaderEffect(nullptr, ShaderEffect);
    Keels_Drawing_BrushSetShaderEffect(brush, nullptr);
    Keels_Drawing_BrushSetShaderEffect(brush, ShaderEffect);

    Keels_Drawing_ShadowLayer* ShadowLayer = Keels_Drawing_ShadowLayerCreate(blurRadius, x, y, color);
    Keels_Drawing_BrushSetShadowLayer(nullptr, ShadowLayer);
    Keels_Drawing_BrushSetShadowLayer(brush, nullptr);
    Keels_Drawing_BrushSetShadowLayer(brush, ShadowLayer);

    Keels_Drawing_BrushSetBlendMode(nullptr, static_cast<Keels_Drawing_BlendMode>(enum_1 % PATH_TWENTY_NINE));
    Keels_Drawing_BrushSetBlendMode(brush, static_cast<Keels_Drawing_BlendMode>(enum_1 % PATH_TWENTY_NINE));

    Keels_Drawing_ShadowLayerDestroy(ShadowLayer);
    Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    Keels_Drawing_BrushDestroy(brush);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::BrushFuzzTest000(data, size);
    Keels::Rosen::Drawing::BrushFuzzTest001(data, size);
    return 0;
}
