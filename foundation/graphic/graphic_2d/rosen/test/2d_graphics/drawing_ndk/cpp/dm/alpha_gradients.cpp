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
#include "alpha_gradients.h"
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_shader_effect.h>
#include "common/log_common.h"

enum {
    K_W = 640,
    K_H = 480,
};

AlphaGradients::AlphaGradients()
{
    bitmapWidth_ = K_W;
    bitmapHeight_ = K_H;
    fileName_ = "alphagradients";
}

AlphaGradients::~AlphaGradients() {}

void AlphaGradients::draw_grad(Keels_Drawing_Canvas* canvas, DrawRect& r, uint32_t c0, uint32_t c1, bool doPreMul)
{
    if (doPreMul)
        c1 = 0xFFFFFFFF;
    uint32_t colors[] = { c0, c1 };

    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();

    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(r.left, r.top);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(r.right, r.bottom);

    static const float_t gPos[] = { 0.0f, 1.0f };
    Keels_Drawing_ShaderEffect* shaderEffect =
        Keels_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors, gPos, 2, Keels_Drawing_TileMode::CLAMP);

    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(r.left, r.top, r.right, r.bottom);
    Keels_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushSetShaderEffect(brush, nullptr);

    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
    Keels_Drawing_ShaderEffectDestroy(shaderEffect);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_RectDestroy(rect);
}

void AlphaGradients::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    struct {
        uint32_t fColor0;
        uint32_t fColor1;
    } gRec[] = {
        { 0xFFFFFFFF, 0x00000000 },
        { 0xFFFFFFFF, 0x00FF0000 },
        { 0xFFFFFFFF, 0x00FFFF00 },
        { 0xFFFFFFFF, 0x00FFFFFF },
        { 0xFFFF0000, 0x00000000 },
        { 0xFFFF0000, 0x00FF0000 },
        { 0xFFFF0000, 0x00FFFF00 },
        { 0xFFFF0000, 0x00FFFFFF },
        { 0xFF0000FF, 0x00000000 },
        { 0xFF0000FF, 0x00FF0000 },
        { 0xFF0000FF, 0x00FFFF00 },
        { 0xFF0000FF, 0x00FFFFFF },
    };

    DrawRect r = { 0, 0, 300, 30 };
    Keels_Drawing_CanvasTranslate(canvas, 10, 10); // 10平移距离
    size_t gRec_size = sizeof(gRec) / sizeof(gRec[0]);

    for (int doPreMul = 0; doPreMul <= 1; ++doPreMul) {
        Keels_Drawing_CanvasSave(canvas);
        for (size_t i = 0; i < gRec_size; ++i) {
            draw_grad(canvas, r, gRec[i].fColor0, gRec[i].fColor1, (doPreMul));
            Keels_Drawing_CanvasTranslate(canvas, 0, r.Height() + 8); // r.Height() + 8距离
        }
        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasTranslate(canvas, r.Width() + 10, 0); // r.Width() + 10距离
    }
}
