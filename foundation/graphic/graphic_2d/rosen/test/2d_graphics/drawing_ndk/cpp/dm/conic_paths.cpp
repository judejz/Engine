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
#include "conic_paths.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>

const float WEIGHT = sqrt(2.0f) / 2; // 2 曲线参数

void ConicPaths::Makepath1()
{
    Keels_Drawing_Path* conicCircle = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(conicCircle, 0, 0);
    Keels_Drawing_PathConicTo(conicCircle, 0, 50, 50, 50, WEIGHT);     // 50曲线
    Keels_Drawing_PathRConicTo(conicCircle, 50, 0, 50, -50, WEIGHT);   // 50,-50曲线
    Keels_Drawing_PathRConicTo(conicCircle, 0, -50, -50, -50, WEIGHT); // -50曲线
    Keels_Drawing_PathRConicTo(conicCircle, -50, 0, -50, 50, WEIGHT);  // 50,-50曲线
    fPaths.push_back(conicCircle);

    Keels_Drawing_Path* hyperbola = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(hyperbola, 0, 0);
    Keels_Drawing_PathConicTo(hyperbola, 0, 100, 100, 100, 2); // 100,2曲线
    fPaths.push_back(hyperbola);

    Keels_Drawing_Path* thinHyperbola = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(thinHyperbola, 0, 0);
    Keels_Drawing_PathConicTo(thinHyperbola, 100, 100, 5, 0, 2); // 100,5,2曲线
    fPaths.push_back(thinHyperbola);

    Keels_Drawing_Path* veryThinHyperbola = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(veryThinHyperbola, 0, 0);
    Keels_Drawing_PathConicTo(veryThinHyperbola, 100, 100, 1, 0, 2); // 100,1,2曲线
    fPaths.push_back(veryThinHyperbola);

    Keels_Drawing_Path* closedHyperbola = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(closedHyperbola, 0, 0);
    Keels_Drawing_PathConicTo(closedHyperbola, 100, 100, 0, 0, 2); // 100,2曲线
    fPaths.push_back(closedHyperbola);
}

void ConicPaths::Makepath2()
{
    Keels_Drawing_Path* nearParabola = Keels_Drawing_PathCreate();
    // using 1 as weight defaults to using quadTo
    Keels_Drawing_PathMoveTo(nearParabola, 0, 0);
    Keels_Drawing_PathConicTo(nearParabola, 0, 100, 100, 100, 0.999f); // 0, 100, 100, 100, 0.999f曲线
    fPaths.push_back(nearParabola);

    Keels_Drawing_Path* thinEllipse = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(thinEllipse, 0, 0);
    Keels_Drawing_PathConicTo(thinEllipse, 100, 100, 5, 0, 0.5f); // 100, 100, 5, 0, 0.5f曲线
    fPaths.push_back(thinEllipse);

    Keels_Drawing_Path* veryThinEllipse = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(veryThinEllipse, 0, 0);
    Keels_Drawing_PathConicTo(veryThinEllipse, 100, 100, 1, 0, 0.5f); // 100, 100, 1, 0, 0.5f曲线
    fPaths.push_back(veryThinEllipse);

    Keels_Drawing_Path* closedEllipse = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(closedEllipse, 0, 0);
    Keels_Drawing_PathConicTo(closedEllipse, 100, 100, 0, 0, 0.5f); // 100, 100, 0, 0, 0.5f曲线
    fPaths.push_back(closedEllipse);
}

void ConicPaths::Makepath()
{
    Makepath1();
    Makepath2();
}

ConicPaths::~ConicPaths() {}

void ConicPaths::DrawSence(Keels_Drawing_Canvas* canvas, Keels_Drawing_Pen* pen, Keels_Drawing_Brush* brush, uint8_t a, int p)
{
    Keels_Drawing_Rect* bounds = Keels_Drawing_RectCreate(0, 0, 0, 0);
    for (int aa = 0; aa < 2; ++aa) {     // 2 max
        for (int fh = 0; fh < 2; ++fh) { // 2 max
            Keels_Drawing_PathGetBounds(fPaths[p], bounds);
            Keels_Drawing_CanvasSave(canvas);
            Keels_Drawing_CanvasTranslate(canvas, -Keels_Drawing_RectGetLeft(bounds), -Keels_Drawing_RectGetTop(bounds));
            if (fh != 0) {
                Keels_Drawing_PenSetColor(pen, Keels_Drawing_ColorSetArgb(a, 0, 0, 0));
                Keels_Drawing_PenSetAntiAlias(pen, (bool)aa);
                Keels_Drawing_CanvasAttachPen(canvas, pen);
                Keels_Drawing_CanvasDrawPath(canvas, fPaths[p]);
                Keels_Drawing_CanvasDetachPen(canvas);
            } else {
                Keels_Drawing_BrushSetColor(brush, Keels_Drawing_ColorSetArgb(a, 0, 0, 0));
                Keels_Drawing_BrushSetAntiAlias(brush, (bool)aa);
                Keels_Drawing_CanvasAttachBrush(canvas, brush);
                Keels_Drawing_CanvasDrawPath(canvas, fPaths[p]);
                Keels_Drawing_CanvasDetachBrush(canvas);
            }
            Keels_Drawing_CanvasRestore(canvas);

            Keels_Drawing_CanvasTranslate(canvas, 110, 0); // 110距离
        }
    }
    Keels_Drawing_RectDestroy(bounds);
}

void ConicPaths::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    constexpr uint8_t kAlphaValue[] = { 0xFF, 0x40 };
    constexpr float margin = 15;
    Keels_Drawing_CanvasTranslate(canvas, margin, margin);

    Makepath();
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();

    for (int p = 0; p < fPaths.size(); ++p) {
        Keels_Drawing_CanvasSave(canvas);
        DrawSence(canvas, pen, brush, kAlphaValue[0], p);
        DrawSence(canvas, pen, brush, kAlphaValue[1], p);

        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasTranslate(canvas, 0, 110); // 110距离
    }
    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_CanvasDetachBrush(canvas);

    // draw fGiantCircle path
    Keels_Drawing_Path* fGiantCircle = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(fGiantCircle, 2.1e+11f, -1.05e+11f);
    Keels_Drawing_PathConicTo(fGiantCircle, 2.1e+11f, 0, 1.05e+11f, 0, WEIGHT);
    Keels_Drawing_PathConicTo(fGiantCircle, 0, 0, 0, -1.05e+11f, WEIGHT);
    Keels_Drawing_PathConicTo(fGiantCircle, 0, -2.1e+11f, 1.05e+11f, -2.1e+11f, WEIGHT);
    Keels_Drawing_PathConicTo(fGiantCircle, 2.1e+11f, -2.1e+11f, 2.1e+11f, -1.05e+11f, WEIGHT);
    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDrawPath(canvas, fGiantCircle);

    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_BrushDestroy(brush);

    Keels_Drawing_PathDestroy(fGiantCircle);
    for (int f = 0; f < fPaths.size(); ++f) {
        Keels_Drawing_PathDestroy(fPaths[f]);
    }
    fPaths.clear();
}
