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

#include "ndkcolorfilter_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_color_filter.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t MATRIX_SIZE = 20;
constexpr size_t BLENDMODE_SIZE = 29;
} // namespace

namespace Drawing {

void NativeDrawingColorFilterTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t color = GetObject<uint32_t>();
    uint32_t mode = GetObject<uint32_t>();
    Keels_Drawing_ColorFilter* colorFilterOne =
        Keels_Drawing_ColorFilterCreateBlendMode(color, static_cast<Keels_Drawing_BlendMode>(mode % BLENDMODE_SIZE));
    Keels_Drawing_ColorFilter* colorFilterTwo =
        Keels_Drawing_ColorFilterCreateBlendMode(color, static_cast<Keels_Drawing_BlendMode>(mode % BLENDMODE_SIZE));
    Keels_Drawing_ColorFilter* colorFilterThree = Keels_Drawing_ColorFilterCreateCompose(nullptr, colorFilterTwo);
    Keels_Drawing_ColorFilter* colorFilter = Keels_Drawing_ColorFilterCreateCompose(colorFilterOne, colorFilterTwo);

    Keels_Drawing_ColorFilterDestroy(colorFilterOne);
    Keels_Drawing_ColorFilterDestroy(colorFilterTwo);
    Keels_Drawing_ColorFilterDestroy(colorFilterThree);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
}

void NativeDrawingColorFilterTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_ColorFilter* colorFilterOne = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    Keels_Drawing_ColorFilter* colorFilterTwo = Keels_Drawing_ColorFilterCreateSrgbGammaToLinear();
    Keels_Drawing_ColorFilter* colorFilterThree = Keels_Drawing_ColorFilterCreateLuma();

    Keels_Drawing_ColorFilterDestroy(colorFilterOne);
    Keels_Drawing_ColorFilterDestroy(colorFilterTwo);
    Keels_Drawing_ColorFilterDestroy(colorFilterThree);
}

void NativeDrawingColorFilterTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    float matrix[MATRIX_SIZE];
    for (size_t i = 0; i < MATRIX_SIZE; i++) {
        matrix[i] = GetObject<float>();
    }
    Keels_Drawing_ColorFilter* colorFilter = Keels_Drawing_ColorFilterCreateMatrix(matrix);
    Keels_Drawing_ColorFilter* colorFilterOne = Keels_Drawing_ColorFilterCreateMatrix(nullptr);

    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_ColorFilterDestroy(colorFilterOne);
}

} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeDrawingColorFilterTest001(data, size);
    Keels::Rosen::Drawing::NativeDrawingColorFilterTest002(data, size);
    Keels::Rosen::Drawing::NativeDrawingColorFilterTest003(data, size);

    return 0;
}
