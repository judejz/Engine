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

#include "strokes.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"

enum {
    K_W = 400,
    K_H = 400,
    N = 50,
};

namespace {

void rnd_rect(DrawRect& r, Keels_Drawing_Pen* pen, TestRend& rand)
{
    float x = rand.nextUScalar1() * K_W;
    float y = rand.nextUScalar1() * K_H;
    float w = rand.nextUScalar1() * (K_W >> 2);
    float h = rand.nextUScalar1() * (K_H >> 2);
    float hoffset = rand.nextUScalar1();
    float woffset = rand.nextUScalar1();

    r.SetXYWH(x, y, w, h);
    r.Offset(-w / 2 + woffset, -h / 2 + hoffset); // 2 表示去中点进行偏移

    Keels_Drawing_PenSetColor(pen, rand.nextU() | 0xFF000000);
}
} // namespace

Strokes2::Strokes2()
{
    bitmapWidth_ = K_W;
    bitmapHeight_ = K_H * 2;    // 2 画2倍的高度
    fileName_ = "strokes_poly"; // 对标 strokes.cpp
}

void Strokes2::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    TestRend rand;
    fPath = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(fPath, 0, 0);

    for (int i = 0; i < 13; i++) { // 13 for times
        float x = rand.nextUScalar1() * (K_W >> 1);
        float y = rand.nextUScalar1() * (K_H >> 1);
        Keels_Drawing_PathLineTo(fPath, x, y);
    }

    Keels_Drawing_CanvasClear(canvas, DRAW_COLORWHITE);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetWidth(pen, 4.5f); // 4.5f pen width

    for (int y = 0; y < 2; y++) { // 2 for times
        Keels_Drawing_PenSetAntiAlias(pen, !!y);
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasTranslate(canvas, 0, y * K_H);
        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(2.f, 2.f, K_W - 2.f, K_H - 2.f); // 2.f 矩形参数
        Keels_Drawing_CanvasClipRect(canvas, rect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, false);
        TestRend randEx;
        for (int i = 0; i < N / 2; i++) { // 2 for times
            DrawRect r;
            rnd_rect(r, pen, randEx);
            Keels_Drawing_CanvasAttachPen(canvas, pen);
            Keels_Drawing_CanvasRotate(canvas, 15.f, K_W / 2, K_H / 2); // 15.f 旋转角度， 2 被除数
            Keels_Drawing_CanvasDrawPath(canvas, fPath);
            Keels_Drawing_CanvasDetachPen(canvas);
        }
        Keels_Drawing_RectDestroy(rect);
        Keels_Drawing_CanvasRestore(canvas);
    }
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_PathDestroy(fPath);
}
