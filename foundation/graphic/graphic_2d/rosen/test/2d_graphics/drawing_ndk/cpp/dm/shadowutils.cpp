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
#include "shadowutils.h"

#include <array>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <vector>

#include "test_common.h"

#include "common/log_common.h"

enum { K_W = 800, K_H = 960 };
const uint32_t AMBIENT_COLOR = Keels_Drawing_ColorSetArgb(0.1 * 255, 0, 0, 0); // 0.1 * 255 ambientColor
const uint32_t SPOT_COLOR = Keels_Drawing_ColorSetArgb(0.25 * 255, 0, 0, 0);   // 0.25 * 255  spotColor
typedef struct {
    float height;
    uint32_t color;
    Keels_Drawing_Point3D lightPos;
    float lightR;
    bool isAmbient;
    Keels_Drawing_CanvasShadowFlags flags;
} DRAW_PARAM;

typedef struct {
    std::vector<Keels_Drawing_Path*>& paths;
    std::vector<DrawRect>& pathsBounds;
    std::vector<Keels_Drawing_Matrix*>& matrices;
    ShadowUtils::ShadowMode mode;
    Keels_Drawing_Point3D lightPos;
    float kHeight;
    float kLightR;
    float kPad;
    float dy;
    float x;
    Keels_Drawing_CanvasShadowFlags flags;
    Keels_Drawing_Matrix* m;
} DRAW_RECT_PARAM;

void draw_shadow(Keels_Drawing_Canvas* canvas, Keels_Drawing_Path* path, DRAW_PARAM param)
{
    float height = param.height;
    uint32_t color = param.color;
    Keels_Drawing_Point3D lightPos = param.lightPos;
    float lightR = param.lightR;
    bool isAmbient = param.isAmbient;
    Keels_Drawing_CanvasShadowFlags flags = param.flags;

    float ambientAlpha = isAmbient ? 0.5f : 0.f; // 0.5f ambient alpha
    float spotAlpha = isAmbient ? 0.f : 0.5f;    // 0.5f spot alpha
    uint8_t a = (color >> 24) & 0xFF;            // 24 颜色值 偏移量
    uint8_t r = (color >> 16) & 0xFF;            // 16 颜色值 偏移量
    uint8_t g = (color >> 8) & 0xFF;             // 8 颜色值 偏移量
    uint8_t b = color & 0xFF;

    uint32_t ambientColor = Keels_Drawing_ColorSetArgb(a * ambientAlpha, r, g, b);
    uint32_t spotColor = Keels_Drawing_ColorSetArgb(a * spotAlpha, r, g, b);
    Keels_Drawing_Point3D planeParams = { 0, 0, height };

    Keels_Drawing_CanvasDrawShadow(canvas, path, planeParams, lightPos, lightR, ambientColor, spotColor, flags);
}

void make_path_rect(std::vector<Keels_Drawing_Path*>& paths, std::vector<DrawRect>& pathsBounds)
{
    float rSize = 50.f;
    // add rrect
    Keels_Drawing_Path* path1 = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, rSize, rSize);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 10.f, 10.00002f); // 10.f, 10.00002f 圆角矩形rad
    Keels_Drawing_PathAddRoundRect(path1, roundRect, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CCW);
    paths.push_back(path1);
    pathsBounds.push_back({ 0, 0, rSize, rSize });

    // add rrect 这里应该是不规则的圆角矩形，四个圆角不同，oh暂不支持，先用普通圆角代替
    Keels_Drawing_RoundRect* addRRect = Keels_Drawing_RoundRectCreate(rect, 9.f, 13.f); // 9.f, 13.f 圆角矩形rad
    Keels_Drawing_Path* path2 = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddRoundRect(path2, addRRect, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CCW);
    paths.push_back(path2);
    pathsBounds.push_back({ 0, 0, rSize, rSize });
    Keels_Drawing_RoundRectDestroy(addRRect);

    // add rect
    Keels_Drawing_Path* path3 = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddRect(path3, 0, 0, rSize, rSize, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CCW);
    paths.push_back(path3);
    pathsBounds.push_back({ 0, 0, rSize, rSize });

    // add circle
    Keels_Drawing_Path* path4 = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddArc(path4, rect, 0, 360.f); // 360.f 旋转角度
    paths.push_back(path4);
    pathsBounds.push_back({ 0, 0, rSize, rSize });
    Keels_Drawing_RectDestroy(rect);

    Keels_Drawing_Path* path5 = Keels_Drawing_PathCreate();
    Keels_Drawing_PathCubicTo(path5, 100, 50, 20, 100, 0, 0); // 100, 50, 20, 100, 0, 0 gm 要求的图形坐标
    paths.push_back(path5);
    pathsBounds.push_back({ 0, 0, 100.f, 100.f }); // 100.f, 100.f 矩形参数

    // add oval
    Keels_Drawing_Path* path6 = Keels_Drawing_PathCreate();
    rect = Keels_Drawing_RectCreate(0, 0, 20.f, 60.f); // 20.f, 60.f 矩形参数
    Keels_Drawing_PathAddArc(path6, rect, 0, 360.f);   // 360.f 旋转角度
    paths.push_back(path6);
    pathsBounds.push_back({ 0, 0, 20.f, 60.f }); // 20.f, 60.f 矩形参数
    Keels_Drawing_RectDestroy(rect);
}

void make_path_star(std::vector<Keels_Drawing_Path*>& paths, std::vector<DrawRect>& pathsBounds)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path, 0.0, -33.3333);       // 0.0, -33.3333 gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 9.62, -16.6667);      // 9.62, -16.6667 gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 28.867f, -16.6667f);  // 28.867f, -16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 19.24f, 0.0f);        // 19.24f, 0.0f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 28.867f, 16.6667f);   // 28.867f, 16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 9.62f, 16.6667f);     // 9.62f, 16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, 0.0f, 33.3333f);      // 0.0f, 33.3333f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, -9.62f, 16.6667f);    // -9.62f, 16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, -28.867f, 16.6667f);  // -28.867f, 16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, -19.24f, 0.0f);       // -19.24f, 0.0f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, -28.867f, -16.6667f); // -28.867f, -16.6667f gm 要求的图形坐标
    Keels_Drawing_PathLineTo(path, -9.62f, -16.6667f);   // -9.62f, -16.6667f gm 要求的图形坐标
    Keels_Drawing_PathClose(path);
    paths.push_back(path);
    pathsBounds.push_back(
        { -28.867f, -33.3333, 28.867f, 33.3333f }); //  -28.867f, -33.3333, 28.867f, 33.3333f gm 要求的图形坐

    // dumbbell
    Keels_Drawing_Path* path1 = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path1, 50.0, 0);                 // 50.0, 0 gm 要求的图形坐标
    Keels_Drawing_PathCubicTo(path1, 100, 25, 60, 50, 50, 0); // 100, 25, 60, 50, 50, 0 gm 要求的图形坐标
    Keels_Drawing_PathCubicTo(path1, 0, -25, 40, -50, 50, 0); // 0, -25, 40, -50, 50, 0 gm 要求的图形坐标
    paths.push_back(path1);
    pathsBounds.push_back({ 0, -50, 100, 50 }); // 0, -50, 100, 50  gm 要求的图形坐标
}

void destory_path(std::vector<Keels_Drawing_Path*>& paths, std::vector<Keels_Drawing_Path*>& concavePaths,
    std::vector<Keels_Drawing_Matrix*>& matrices)
{
    for (auto p : paths) {
        Keels_Drawing_PathDestroy(p);
    }
    for (auto p : concavePaths) {
        Keels_Drawing_PathDestroy(p);
    }
    for (auto m : matrices) {
        Keels_Drawing_MatrixDestroy(m);
    }
    paths.clear();
    concavePaths.clear();
    matrices.clear();
}

void draw_rect_path(
    Keels_Drawing_Canvas* canvas, Keels_Drawing_Path* path, ShadowUtils::ShadowMode mode, Keels_Drawing_CanvasShadowFlags flags)
{
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAntiAlias(pen, true);
    if (ShadowUtils::K_NO_OCCLUDERS == mode) {
        if (flags & SHADOW_FLAGS_TRANSPARENT_OCCLUDER) {
            Keels_Drawing_PenSetColor(pen, 0xFF00FFFF); // SK_ColorCYAN
        } else {
            Keels_Drawing_PenSetColor(pen, 0xFF00FF00); // SK_ColorGREEN
        }
        Keels_Drawing_PenSetWidth(pen, 0);
        Keels_Drawing_CanvasAttachPen(canvas, pen);
    } else {
        Keels_Drawing_BrushSetColor(brush, ShadowUtils::K_OCCLUDERS == mode ? 0xFFCCCCCC : 0xFFFFFFFF);
        if (flags & SHADOW_FLAGS_TRANSPARENT_OCCLUDER)
            Keels_Drawing_BrushSetAlpha(brush, 0x80); // 0.5 alpha
        Keels_Drawing_CanvasAttachBrush(canvas, brush);
    }
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_BrushDestroy(brush);
}

void draw_rect_path_shadow(Keels_Drawing_Canvas* canvas, DRAW_RECT_PARAM& param, float& dy, float& x)
{
    ShadowUtils::ShadowMode mode = param.mode;
    Keels_Drawing_Point3D lightPos = param.lightPos;
    float kHeight = param.kHeight;
    float kLightR = param.kLightR;
    float kPad = param.kPad;
    Keels_Drawing_CanvasShadowFlags flags = param.flags;
    Keels_Drawing_Matrix* m = param.m;
    int pathCounter = 0;
    for (const auto path : param.paths) {
        DrawRect pathBound = param.pathsBounds[pathCounter];
        float dx = pathBound.Width() + kHeight + kPad;
        if (x + dx > K_W - 3 * kPad) { // 3倍间距
            Keels_Drawing_CanvasRestore(canvas);
            Keels_Drawing_CanvasTranslate(canvas, 0, dy);
            Keels_Drawing_CanvasSave(canvas);
            x = 0;
            dy = 0;
        }
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasConcatMatrix(canvas, m);
        if (SHADOW_FLAGS_TRANSPARENT_OCCLUDER == flags && 0 == pathCounter % 3) { // 3个图形换行
            Keels_Drawing_CanvasSave(canvas);
            Keels_Drawing_CanvasRotate(canvas, 180.f, 25.f, 25.f); // 180.f 旋转角度, 25.f x偏移 , 25.f y偏移
        }
        if (ShadowUtils::K_NO_OCCLUDERS == mode || ShadowUtils::K_OCCLUDERS == mode) {
            draw_shadow(canvas, path, { kHeight, 0xFFFF0000, lightPos, kLightR, true, flags });
            draw_shadow(canvas, path, { kHeight, 0xFF0000FF, lightPos, kLightR, false, flags });
        } else if (ShadowUtils::K_GRAY_SCALE == mode) {
            Keels_Drawing_CanvasDrawShadow(
                canvas, path, { 0, 0, kHeight }, lightPos, kLightR, AMBIENT_COLOR, SPOT_COLOR, flags);
        }
        draw_rect_path(canvas, path, mode, flags);
        if (SHADOW_FLAGS_TRANSPARENT_OCCLUDER == flags && 0 == pathCounter % 3) { // 3个图形换行
            Keels_Drawing_CanvasRestore(canvas);
        }
        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasTranslate(canvas, dx, 0);
        x += dx;
        dy = std::max(dy, pathBound.Height() + kPad + kHeight);
        ++pathCounter;
    }
}

void draw_rect(Keels_Drawing_Canvas* canvas, DRAW_RECT_PARAM& param)
{
    float dy = 0;
    float x = 0;
    for (auto m : param.matrices) {
        for (Keels_Drawing_CanvasShadowFlags flags : { SHADOW_FLAGS_NONE, SHADOW_FLAGS_TRANSPARENT_OCCLUDER }) {
            param.flags = flags;
            param.m = m;
            draw_rect_path_shadow(canvas, param, dy, x);
        }
    }
}

void draw_star(Keels_Drawing_Canvas* canvas, DRAW_RECT_PARAM& param)
{
    ShadowUtils::ShadowMode mode = param.mode;
    Keels_Drawing_Point3D lightPos = param.lightPos;
    float kHeight = param.kHeight;
    float kLightR = param.kLightR;
    float kPad = param.kPad;
    float x = kPad;
    float dy = 0;
    for (auto m : param.matrices) {
        int pathCounter = 0;
        for (const auto path : param.paths) {
            DrawRect pathBounds = param.pathsBounds[pathCounter];
            float dx = pathBounds.Width() + kHeight + kPad;
            Keels_Drawing_CanvasSave(canvas);
            Keels_Drawing_CanvasConcatMatrix(canvas, m);
            if (ShadowUtils::K_NO_OCCLUDERS == mode || ShadowUtils::K_OCCLUDERS == mode) {
                draw_shadow(canvas, path, { kHeight, 0xFFFF0000, lightPos, kLightR, true, SHADOW_FLAGS_NONE });
                draw_shadow(canvas, path, { kHeight, 0xFF0000FF, lightPos, kLightR, false, SHADOW_FLAGS_NONE });
            } else if (ShadowUtils::K_GRAY_SCALE == mode) {
                Keels_Drawing_CanvasDrawShadow(
                    canvas, path, { 0, 0, kHeight }, lightPos, kLightR, AMBIENT_COLOR, SPOT_COLOR, SHADOW_FLAGS_NONE);
            }
            Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
            Keels_Drawing_BrushSetAntiAlias(brush, true);
            Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
            Keels_Drawing_PenSetAntiAlias(pen, true);
            if (ShadowUtils::K_NO_OCCLUDERS == mode) {
                Keels_Drawing_PenSetColor(pen, 0xFF00FF00);
                Keels_Drawing_PenSetWidth(pen, 0);
                Keels_Drawing_CanvasAttachPen(canvas, pen);
            } else {
                Keels_Drawing_BrushSetColor(brush,
                    ShadowUtils::K_OCCLUDERS == mode ? 0xFFCCCCCC : 0xFFFFFFFF); // SK_ColorLTGRAY : SK_ColorWHITE
                Keels_Drawing_CanvasAttachBrush(canvas, brush);
            }
            Keels_Drawing_CanvasDrawPath(canvas, path);
            Keels_Drawing_CanvasDetachPen(canvas);
            Keels_Drawing_CanvasDetachBrush(canvas);
            Keels_Drawing_PenDestroy(pen);
            Keels_Drawing_BrushDestroy(brush);
            Keels_Drawing_CanvasRestore(canvas);
            Keels_Drawing_CanvasTranslate(canvas, dx, 0);
            x += dx;
            dy = std::max(dy, pathBounds.Height() + kPad + kHeight);
            pathCounter++;
        }
    }
}

void draw_black_point(Keels_Drawing_Canvas* canvas, Keels_Drawing_Point3D lightPos, float kLightR)
{
    Keels_Drawing_Matrix* invCanvasM = Keels_Drawing_MatrixCreate();
    Keels_Drawing_CanvasGetTotalMatrix(canvas, invCanvasM);
    Keels_Drawing_Matrix* invert = Keels_Drawing_MatrixCreate();

    bool ret1 = Keels_Drawing_MatrixIsIdentity(invCanvasM);
    bool ret2 = Keels_Drawing_MatrixInvert(invCanvasM, invert);
    if (ret1 || ret2) {
        if (ret1)
            Keels_Drawing_MatrixSetMatrix(invCanvasM, 1, 0, 0, 0, 1, 0, 0, 0, 1); // 1, 0, 0, 0, 1, 0, 0, 0, 1 单位矩阵
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasConcatMatrix(canvas, invert);
        Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
        Keels_Drawing_BrushSetAntiAlias(brush, true);
        Keels_Drawing_BrushSetColor(brush, 0xFF000000);
        Keels_Drawing_CanvasAttachBrush(canvas, brush);
        Keels_Drawing_Point* center = Keels_Drawing_PointCreate(lightPos.x, lightPos.y);
        float fDiv = 10.f;
        Keels_Drawing_CanvasDrawCircle(canvas, center, kLightR / fDiv);
        Keels_Drawing_CanvasDetachBrush(canvas);
        Keels_Drawing_BrushDestroy(brush);
        Keels_Drawing_CanvasRestore(canvas);
    }
}
ShadowUtils::ShadowUtils(ShadowMode m) : sMode(m)
{
    bitmapWidth_ = K_W;
    bitmapHeight_ = K_H;
    fileName_ = "shadow_utils";
}

void ShadowUtils::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    draw_paths(canvas, sMode);
}

void ShadowUtils::draw_paths(Keels_Drawing_Canvas* canvas, ShadowMode mode)
{
    // rect
    std::vector<Keels_Drawing_Path*> paths;
    std::vector<DrawRect> pathsBounds;
    make_path_rect(paths, pathsBounds);

    // star
    std::vector<Keels_Drawing_Path*> concavePaths;
    std::vector<DrawRect> concavePathsBounds;
    make_path_star(concavePaths, concavePathsBounds);

    static constexpr float kPad = 15.f;
    static constexpr float kLightR = 100.f;
    static constexpr float kHeight = 50.f;

    // transform light position relative to canvas to handle tiling
    Keels_Drawing_Point2D lightXY = { 250.f, 400.f };                 // 250.f, 400.f 坐标参数
    Keels_Drawing_Point3D lightPos = { lightXY.x, lightXY.y, 500.f }; // 500.f 坐标参数

    Keels_Drawing_CanvasTranslate(canvas, 3 * kPad, 3 * kPad); // 3 3 个xy平移单位
    Keels_Drawing_CanvasSave(canvas);
    float x = 0;
    float dy = 0;
    std::vector<Keels_Drawing_Matrix*> matrices;
    Keels_Drawing_Matrix* mI = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixReset(mI);
    matrices.push_back(mI);

    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreateRotation(33.0, 25.0, 25.0); // 33.0, 25.0, 25.0 gm 要求的矩阵参数
    Keels_Drawing_MatrixPostScale(matrix, 1.2, 0.8, 25.0, 25.0); // 1.2, 0.8, 25.0, 25.0 gm 要求的矩阵参数
    matrices.push_back(matrix);

    float n = 80;
    DRAW_RECT_PARAM param = { paths, pathsBounds, matrices, mode, lightPos, kHeight, kLightR, kPad };
    draw_rect(canvas, param);

    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_CanvasTranslate(canvas, 0, 3 * n); // 3个平移单位
    Keels_Drawing_CanvasSave(canvas);

    DRAW_RECT_PARAM concaveParam = { concavePaths, concavePathsBounds, matrices, mode, lightPos, kHeight, kLightR,
        kPad };
    draw_star(canvas, concaveParam);

    draw_black_point(canvas, lightPos, kLightR);
    destory_path(paths, concavePaths, matrices);
}