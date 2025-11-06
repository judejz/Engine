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

#include "ndkregion_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_path.h"
#include "drawing_rect.h"
#include "drawing_region.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t OPMODE_SIZE = 6;
} // namespace

namespace Drawing {

void NativeDrawingRegionTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Region* region = Keels_Drawing_RegionCreate();
    int32_t x = GetObject<int32_t>();
    int32_t y = GetObject<int32_t>();
    Keels_Drawing_RegionContains(nullptr, x, y);
    Keels_Drawing_RegionContains(region, x, y);

    Keels_Drawing_Region* dst = Keels_Drawing_RegionCreate();
    uint32_t op = GetObject<uint32_t>();
    Keels_Drawing_RegionOp(nullptr, dst, static_cast<Keels_Drawing_RegionOpMode>(op % OPMODE_SIZE));
    Keels_Drawing_RegionOp(region, dst, static_cast<Keels_Drawing_RegionOpMode>(op % OPMODE_SIZE));

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_RegionSetRect(nullptr, rect);
    Keels_Drawing_RegionSetRect(region, rect);

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_RegionSetPath(nullptr, path, dst);
    Keels_Drawing_RegionSetPath(region, path, dst);

    Keels_Drawing_RegionDestroy(region);
    Keels_Drawing_RegionDestroy(dst);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_RegionDestroy(nullptr);
}

} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeDrawingRegionTest001(data, size);
    return 0;
}
