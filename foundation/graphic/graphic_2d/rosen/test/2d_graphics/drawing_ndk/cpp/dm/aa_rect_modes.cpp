/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "aa_rect_modes.h"
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_sampling_options.h>

#include "test_common.h"
#include "common/log_common.h"

char g_verbs[] = { 0, 1, 1, 1, 4, 0, 1, 1, 1, 4, 0, 1, 1, 1, 4, 0, 1, 1, 1, 4 };

static void test4(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_Point2D pts[] = { { 10, 160 }, { 610, 160 }, { 610, 160 }, { 10, 160 }, { 610, 160 }, { 610, 160 },
        { 610, 199 }, { 610, 199 }, { 10, 198 }, { 610, 198 }, { 610, 199 }, { 10, 199 }, { 10, 160 }, { 10, 160 },
        { 10, 199 }, { 10, 199 } };

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Point2D* ptPtr = pts;
    for (size_t i = 0; i < sizeof(g_verbs); ++i) {
        switch (g_verbs[i]) {
            case 0: // SkPath::kMove_Verb:
                Keels_Drawing_PathMoveTo(path, ptPtr->x, ptPtr->y);
                ++ptPtr;
                break;
            case 1: // 1 SkPath::kLine_Verb:
                Keels_Drawing_PathLineTo(path, ptPtr->x, ptPtr->y);
                ++ptPtr;
                break;
            case 4: // 4 SkPath::kClose_Verb:
                Keels_Drawing_PathClose(path);
                break;
            default:
                break;
        }
    }
    Keels_Drawing_Rect* clip = Keels_Drawing_RectCreate(0, 130, 772, 531); // 0, 130, 772, 531正方形
    Keels_Drawing_CanvasClipRect(canvas, clip, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, true);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_RectDestroy(clip);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_PathDestroy(path);
}

constexpr Keels_Drawing_BlendMode gModes[] = {
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_CLEAR,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_DST,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC_OVER,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_DST_OVER,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC_IN,

    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_DST_IN,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC_OUT,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_DST_OUT,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC_ATOP,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_DST_ATOP,
    Keels_Drawing_BlendMode::KEELS_BLEND_MODE_XOR,
};

const float W = 64;
const float H = 64;

static float drawCell(Keels_Drawing_Canvas* canvas, Keels_Drawing_BlendMode mode, uint8_t a0, uint8_t a1)
{
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);

    Keels_Drawing_Rect* r = Keels_Drawing_RectCreate(W / 10, H / 10, W - W / 10, H - H / 10); // 10正方形

    Keels_Drawing_BrushSetColor(brush, 0xFF0000FF);
    Keels_Drawing_BrushSetAlpha(brush, a0);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawOval(canvas, r);

    Keels_Drawing_BrushSetColor(brush, 0xFFFF0000);
    Keels_Drawing_BrushSetAlpha(brush, a1);
    Keels_Drawing_BrushSetBlendMode(brush, mode);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);

    float offset = 1.0 / 3;
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(W / 4 + offset, H / 4 + offset, W / 4 + offset + W / 2,
        H / 4 + offset + H / 2); // 4,2正方形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(r);
    return H;
}

Keels_Drawing_ShaderEffect* make_bg_shader()
{
    Keels_Drawing_BitmapFormat format = { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapBuild(bitmap, 2, 2, &format); // 2,2 width and height
    *DrawBitmapGetAddr32(bitmap, 0, 0) = 0xFFFFFFFF;
    *DrawBitmapGetAddr32(bitmap, 1, 1) = 0xFFFFFFFF;
    *DrawBitmapGetAddr32(bitmap, 1, 0) = 0xFFCECFCE;
    *DrawBitmapGetAddr32(bitmap, 0, 1) = 0xFFCECFCE;

    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    Keels_Drawing_SamplingOptions* option = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NONE);

    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreateScale(6, 6, 0, 0);
    Keels_Drawing_ShaderEffect* shaderEffect = Keels_Drawing_ShaderEffectCreateImageShader(
        image, Keels_Drawing_TileMode::REPEAT, Keels_Drawing_TileMode::REPEAT, option, matrix);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_MatrixDestroy(matrix);

    return shaderEffect;
}

AARectModes::AARectModes()
{
    bitmapWidth_ = 640;  // 640宽度
    bitmapHeight_ = 480; // 480高度
    fileName_ = "aarectmodes";
}

AARectModes::~AARectModes() {}

void AARectModes::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Brush* bgBrush = Keels_Drawing_BrushCreate();
    Keels_Drawing_ShaderEffect* shaderEffect = make_bg_shader();
    Keels_Drawing_BrushSetShaderEffect(bgBrush, shaderEffect);
    if (false)
        test4(canvas);

    Keels_Drawing_Rect* bounds = Keels_Drawing_RectCreate(0, 0, W, H);
    uint8_t gAlphaValue[] = { 0xFF, 0x88, 0x88 };
    Keels_Drawing_CanvasTranslate(canvas, 4.0, 4.0); // 4.0距离

    for (int alpha = 0; alpha < 4; ++alpha) { // 4max
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasSave(canvas);

        for (size_t i = 0; i < 12; ++i) { // 12 max
            if (6 == i) {                 // 6 cout
                Keels_Drawing_CanvasRestore(canvas);
                Keels_Drawing_CanvasTranslate(canvas, W * 5.0, 0); // 5.0距离
                Keels_Drawing_CanvasSave(canvas);
            }
            Keels_Drawing_CanvasAttachBrush(canvas, bgBrush);
            Keels_Drawing_CanvasDrawRect(canvas, bounds);
            Keels_Drawing_CanvasSaveLayer(canvas, bounds, nullptr);
            float dy = drawCell(canvas, gModes[i], gAlphaValue[alpha & 1], gAlphaValue[alpha & 2]);
            Keels_Drawing_CanvasRestore(canvas);
            Keels_Drawing_CanvasTranslate(canvas, 0, dy * 5.0f / 4.0f); // dy * 5.0f / 4.0f距离
        }
        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasTranslate(canvas, W * 5.0f / 4.0f, 0); // W * 5.0f / 4.0f 距离
    }
    Keels_Drawing_RectDestroy(bounds);
    Keels_Drawing_BrushDestroy(bgBrush);
    Keels_Drawing_ShaderEffectDestroy(shaderEffect);
}

void AARectModes::OnTestStability(Keels_Drawing_Canvas* canvas)
{
    for (size_t i = 0; i < testCount_; i++) {
        OnTestFunction(canvas);
    }
}