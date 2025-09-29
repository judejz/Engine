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
#include "brush_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_rect.h>

#include "common/log_common.h"

void BrushReset::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Brush* DemoRef = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetColor(DemoRef, 0xff00ff00);
    Keels_Drawing_CanvasAttachBrush(canvas, DemoRef);
    Keels_Drawing_Rect* rect1 = Keels_Drawing_RectCreate(400, 400, 500, 500); // 400, 400, 500, 500 矩形参数
    Keels_Drawing_CanvasDrawRect(canvas, rect1);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_BrushReset(DemoRef);
    }
    Keels_Drawing_CanvasAttachBrush(canvas, DemoRef);
    Keels_Drawing_Rect* rect2 = Keels_Drawing_RectCreate(200, 200, 300, 300); // 200, 200, 300, 300 矩形参数
    Keels_Drawing_CanvasDrawRect(canvas, rect2);
    Keels_Drawing_RectDestroy(rect1);
    Keels_Drawing_RectDestroy(rect2);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushDestroy(DemoRef);
};