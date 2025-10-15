/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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

#include "shadereffect_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_color_filter.h"
#include "drawing_image.h"
#include "drawing_image_filter.h"
#include "drawing_matrix.h"
#include "drawing_point.h"
#include "drawing_sampling_options.h"
#include "drawing_shader_effect.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t FILTER_MODE_ENUM_SIZE = 2;
constexpr size_t MIP_MAP_MODE_ENUM_SIZE = 3;
constexpr size_t TILE_MODE_ENUM_SIZE = 4;
constexpr uint32_t MAX_ARRAY_SIZE = 5000;
} // namespace

namespace Drawing {
void NativeShaderEffectTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t color = GetObject<uint32_t>();
    Keels_Drawing_ShaderEffect* shaderEffect = Keels_Drawing_ShaderEffectCreateColorShader(color);

    float x = GetObject<float>();
    float y = GetObject<float>();
    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(x, y);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(x, y);
    uint32_t format = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    uint32_t* colors = new uint32_t[format];
    for (size_t i = 0; i < format; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    float* pos = new float[format];
    for (size_t i = 0; i < format; i++) {
        pos[i] = GetObject<float>();
    }
    uint32_t tileMode = GetObject<uint32_t>();
    Keels_Drawing_ShaderEffect* shaderEffectTwo = Keels_Drawing_ShaderEffectCreateLinearGradient(
        startPt, endPt, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    Keels_Drawing_ShaderEffect* shaderEffectThree = Keels_Drawing_ShaderEffectCreateLinearGradient(
        nullptr, endPt, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    if (colors != nullptr) {
        delete[] colors;
        colors = nullptr;
    }
    if (pos != nullptr) {
        delete[] pos;
        pos = nullptr;
    }
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
    Keels_Drawing_ShaderEffectDestroy(shaderEffect);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectTwo);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectThree);
}

void NativeShaderEffectTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t tileMode = GetObject<uint32_t>();
    uint32_t format = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    uint32_t* colors = new uint32_t[format];
    for (size_t i = 0; i < format; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    float* pos = new float[format];
    for (size_t i = 0; i < format; i++) {
        pos[i] = GetObject<float>();
    }
    Keels_Drawing_Point2D startPoint = { GetObject<float>(), GetObject<float>() };
    Keels_Drawing_Point2D endPoint = { GetObject<float>(), GetObject<float>() };
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_ShaderEffect* shaderEffectThree = Keels_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(&startPoint,
        &endPoint, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);
    Keels_Drawing_ShaderEffect* shaderEffectFour = Keels_Drawing_ShaderEffectCreateLinearGradientWithLocalMatrix(nullptr,
        &endPoint, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectThree);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectFour);

    if (colors != nullptr) {
        delete[] colors;
        colors = nullptr;
    }
    if (pos != nullptr) {
        delete[] pos;
        pos = nullptr;
    }
}

void NativeShaderEffectTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    float x = GetObject<float>();
    float y = GetObject<float>();
    float radius = GetObject<float>();
    uint32_t tileMode = GetObject<uint32_t>();
    uint32_t format = GetObject<uint32_t>() % MAX_ARRAY_SIZE;

    uint32_t* colors = new uint32_t[format];
    for (size_t i = 0; i < format; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    float* pos = new float[format];
    for (size_t i = 0; i < format; i++) {
        pos[i] = GetObject<float>();
    }

    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(x, y);
    Keels_Drawing_ShaderEffect* shaderEffectFour = Keels_Drawing_ShaderEffectCreateRadialGradient(
        centerPt, radius, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    Keels_Drawing_ShaderEffect* shaderEffectFive = Keels_Drawing_ShaderEffectCreateRadialGradient(
        nullptr, radius, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    Keels_Drawing_ShaderEffect* shaderEffectSix = Keels_Drawing_ShaderEffectCreateSweepGradient(
        centerPt, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    Keels_Drawing_ShaderEffect* shaderEffectSeven = Keels_Drawing_ShaderEffectCreateSweepGradient(
        nullptr, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE));
    if (colors != nullptr) {
        delete[] colors;
        colors = nullptr;
    }
    if (pos != nullptr) {
        delete[] pos;
        pos = nullptr;
    }
    Keels_Drawing_PointDestroy(centerPt);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectFour);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectFive);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectSix);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectSeven);
}

void NativeShaderEffectTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    float radius = GetObject<float>();
    uint32_t tileMode = GetObject<uint32_t>();
    uint32_t format = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    uint32_t* colors = new uint32_t[format];
    for (size_t i = 0; i < format; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    float* pos = new float[format];
    for (size_t i = 0; i < format; i++) {
        pos[i] = GetObject<float>();
    }
    Keels_Drawing_Point2D centerPoint = { GetObject<float>(), GetObject<float>() };
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_ShaderEffect* shaderEffectFive = Keels_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(&centerPoint,
        radius, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);
    Keels_Drawing_ShaderEffect* shaderEffectSix = Keels_Drawing_ShaderEffectCreateRadialGradientWithLocalMatrix(
        nullptr, radius, colors, pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    uint32_t filterMode = GetObject<uint32_t>();
    uint32_t mipmapMode = GetObject<uint32_t>();
    Keels_Drawing_SamplingOptions* samplingOptions =
        Keels_Drawing_SamplingOptionsCreate(static_cast<Keels_Drawing_FilterMode>(filterMode % FILTER_MODE_ENUM_SIZE),
            static_cast<Keels_Drawing_MipmapMode>(mipmapMode % MIP_MAP_MODE_ENUM_SIZE));
    Keels_Drawing_ShaderEffect* shaderEffectSeven = Keels_Drawing_ShaderEffectCreateImageShader(image,
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE),
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), samplingOptions, matrix);
    Keels_Drawing_ShaderEffect* shaderEffectEight = Keels_Drawing_ShaderEffectCreateImageShader(nullptr,
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE),
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), samplingOptions, matrix);
    Keels_Drawing_ShaderEffect* shaderEffectNine = Keels_Drawing_ShaderEffectCreateImageShader(image,
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE),
        static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), samplingOptions, nullptr);
    if (colors != nullptr) {
        delete[] colors;
        colors = nullptr;
    }
    if (pos != nullptr) {
        delete[] pos;
        pos = nullptr;
    }
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectFive);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectSix);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectSeven);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectEight);
    Keels_Drawing_ShaderEffectDestroy(shaderEffectNine);
}

void NativeShaderEffectTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    uint32_t tileMode = GetObject<uint32_t>();
    float startRadius = GetObject<float>();
    float endRadius = GetObject<float>();
    uint32_t format = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    Keels_Drawing_Point2D startPoint = { GetObject<float>(), GetObject<float>() };
    Keels_Drawing_Point2D endPoint = { GetObject<float>(), GetObject<float>() };
    uint32_t* colors = new uint32_t[format];
    for (size_t i = 0; i < format; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    float* pos = new float[format];
    for (size_t i = 0; i < format; i++) {
        pos[i] = GetObject<float>();
    }
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_ShaderEffect* ShaderEffectEight =
        Keels_Drawing_ShaderEffectCreateTwoPointConicalGradient(&startPoint, startRadius, &endPoint, endRadius, colors,
            pos, format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);
    Keels_Drawing_ShaderEffect* ShaderEffectNine =
        Keels_Drawing_ShaderEffectCreateTwoPointConicalGradient(nullptr, startRadius, &endPoint, endRadius, colors, pos,
            format, static_cast<Keels_Drawing_TileMode>(tileMode % TILE_MODE_ENUM_SIZE), matrix);

    if (colors != nullptr) {
        delete[] colors;
        colors = nullptr;
    }
    if (pos != nullptr) {
        delete[] pos;
        pos = nullptr;
    }

    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_ShaderEffectDestroy(ShaderEffectEight);
    Keels_Drawing_ShaderEffectDestroy(ShaderEffectNine);
}

} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeShaderEffectTest001(data, size);
    Keels::Rosen::Drawing::NativeShaderEffectTest002(data, size);
    Keels::Rosen::Drawing::NativeShaderEffectTest003(data, size);
    Keels::Rosen::Drawing::NativeShaderEffectTest004(data, size);
    Keels::Rosen::Drawing::NativeShaderEffectTest005(data, size);
    return 0;
}
