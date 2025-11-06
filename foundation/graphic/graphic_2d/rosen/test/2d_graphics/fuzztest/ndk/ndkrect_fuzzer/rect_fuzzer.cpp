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

#include "rect_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_rect.h"
#include "drawing_types.h"
#include "draw/brush.h"

namespace Keels {
namespace Rosen {
namespace Drawing {
void RectFuzzTest000(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);

    Keels_Drawing_RectSetTop(nullptr, top);
    Keels_Drawing_RectSetTop(rect, top);
    Keels_Drawing_RectGetTop(nullptr);
    Keels_Drawing_RectGetTop(rect);

    Keels_Drawing_RectSetBottom(nullptr, bottom);
    Keels_Drawing_RectSetBottom(rect, bottom);
    Keels_Drawing_RectGetBottom(nullptr);
    Keels_Drawing_RectGetBottom(rect);

    Keels_Drawing_RectSetLeft(nullptr, left);
    Keels_Drawing_RectSetLeft(rect, left);
    Keels_Drawing_RectGetLeft(nullptr);
    Keels_Drawing_RectGetLeft(rect);

    Keels_Drawing_RectSetRight(nullptr, right);
    Keels_Drawing_RectSetRight(rect, right);
    Keels_Drawing_RectGetRight(nullptr);
    Keels_Drawing_RectGetRight(rect);

    Keels_Drawing_RectGetHeight(nullptr);
    Keels_Drawing_RectGetHeight(rect);
    Keels_Drawing_RectGetWidth(nullptr);
    Keels_Drawing_RectGetWidth(rect);

    Keels_Drawing_RectDestroy(rect);
    return;
}

void RectFuzzTest001(const uint8_t* data, size_t size)
{
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_Rect* rect1 = Keels_Drawing_RectCreate(left, top, right, bottom);

    Keels_Drawing_RectCopy(nullptr, rect1);
    Keels_Drawing_RectCopy(rect, nullptr);
    Keels_Drawing_RectCopy(rect, rect1);

    Keels_Drawing_RectIntersect(nullptr, rect1);
    Keels_Drawing_RectIntersect(rect, nullptr);
    Keels_Drawing_RectIntersect(rect, rect1);

    Keels_Drawing_RectJoin(nullptr, rect1);
    Keels_Drawing_RectJoin(rect, nullptr);
    Keels_Drawing_RectJoin(rect, rect1);

    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(rect1);
    return;
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::RectFuzzTest000(data, size);
    Keels::Rosen::Drawing::RectFuzzTest001(data, size);
    return 0;
}