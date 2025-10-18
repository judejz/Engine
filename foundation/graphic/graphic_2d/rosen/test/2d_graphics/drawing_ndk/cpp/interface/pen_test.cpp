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

#include "pen_test.h"

#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_pen.h>

#include "test_common.h"

#include "common/log_common.h"

void PenReset::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetColor(pen, DRAW_COLORRED);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_PenReset(pen);
    }
    Keels_Drawing_PenSetWidth(pen, 10); // 10 width
    Keels_Drawing_PenSetColor(pen, DRAW_COLORGREEN);
    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDrawLine(canvas, 0, 0, 100, 100); // 100 宽高
    Keels_Drawing_PenDestroy(pen);
}