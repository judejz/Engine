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
#include "filltypes.h"

#include <array>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

FillType::FillType()
{
    bitmapWidth_ = 835;  // 835 is bitmapWidth
    bitmapHeight_ = 840; // 840 is bitmapHeight
    fileName_ = "filltypes";
}

void FillType::showPath(Keels_Drawing_Canvas* canvas, DATA_PARAM param, Keels_Drawing_Brush* brush)
{
    int x = param.x;
    int y = param.y;
    Keels_Drawing_PathFillType ft = param.ft;
    float scale = param.scale;

    float right = 150;                                                       // 150 矩阵创建参数
    float bottom = 150;                                                      // 150 矩阵创建参数
    Keels_Drawing_Rect* rectAngLe = Keels_Drawing_RectCreate(0, 0, right, bottom); // 0, 0, 创建矩阵对象参数
    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_CanvasTranslate(canvas, x, y);
    Keels_Drawing_CanvasClipRect(canvas, rectAngLe, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, false);
    // 使用指定白色清空画布底色
    Keels_Drawing_CanvasClear(canvas, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));

    Keels_Drawing_PathSetFillType(path, ft);
    // 其中这里平移画布的x=rectAngLe.left + rectAngLe.right.y=rectAngLe.top + rectAngLe.bottom
    Keels_Drawing_CanvasTranslate(canvas, right * 0.5, bottom * 0.5); // 0.5 0.5 平移到中点
    Keels_Drawing_CanvasScale(canvas, scale, scale);
    Keels_Drawing_CanvasTranslate(canvas, -(right * 0.5), -(bottom * 0.5)); // 0.5 0.5 平移到中点
    // 上画布
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_RectDestroy(rectAngLe);
}

// FillTypeGM::showFour 左上角、右上角、左下角、右下角四个为一组选择枚举类型进行变换
void FillType::showFour(Keels_Drawing_Canvas* canvas, float scale, Keels_Drawing_Brush* brush)
{
    showPath(canvas, { 0, 0, Keels_Drawing_PathFillType::KEELS_PATH_FILL_TYPE_WINDING, scale }, brush);    // 0, 0 showPath
    showPath(canvas, { 200, 0, Keels_Drawing_PathFillType::KEELS_PATH_FILL_TYPE_EVEN_ODD, scale }, brush); // 200, 0 showPath
    showPath(
        canvas, { 0, 200, Keels_Drawing_PathFillType::KEELS_PATH_FILL_TYPE_INVERSE_WINDING, scale }, brush); // 0, 200 showPath
    showPath(canvas, { 200, 200, Keels_Drawing_PathFillType::KEELS_PATH_FILL_TYPE_INVERSE_EVEN_ODD, scale },
        brush); //  200, 200 showPath
}

void FillType::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    // 创建画刷brush对象
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    // 使用指定颜色设置清空画布底色:
    // sk源代码色度是0xFFDDDDDD为RGB221图像出来0xFFD9D9D9灰度RGB217，测试功能代码设置xFFD9D9D9
    Keels_Drawing_CanvasClear(canvas, 0xFFDDDDDD);
    // 创建矩形对象并将弧添加到路径中
    float x = 50; // 50 矩阵创建参数
    float y = 50; // 50 矩阵创建参数
    float r = 45; // 45 矩阵创建参数
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(x - r, y - r, x + r, y + r);
    x = 100; // 100 矩阵创建参数
    y = 100; // 100 矩阵创建参数
    r = 45;  // 45矩阵创建参数
    Keels_Drawing_Rect* rects = Keels_Drawing_RectCreate(x - r, y - r, x + r, y + r);
    float startAngle = 0;     // 0 PathAddArc参数
    float sweepAngle = 360.0; // 360.0 PathAddArc参数
    path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddArc(path, rect, startAngle, sweepAngle);
    Keels_Drawing_PathAddArc(path, rects, startAngle, sweepAngle);

    Keels_Drawing_CanvasTranslate(canvas, 20, 20); // 20,20 Indicates the distance to translate on x-axis、y-axis
    const float scale = 1.25;                   // 1.25：左侧两个与右侧两个的图像放大缩小
    Keels_Drawing_BrushSetAntiAlias(brush, false);
    showFour(canvas, 1.0, brush);               // 1.0 scale
    Keels_Drawing_CanvasTranslate(canvas, 450, 0); // 450, 0 Translate参数
    showFour(canvas, scale, brush);
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    Keels_Drawing_CanvasTranslate(canvas, -450, 450); //-450, 450 Translate参数
    showFour(canvas, 1.0, brush);                  // 1.0 scale
    Keels_Drawing_CanvasTranslate(canvas, 450, 0);    // 450, 0 Translate参数
    showFour(canvas, scale, brush);

    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(rects);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_PathDestroy(path);
    path = nullptr;
}
