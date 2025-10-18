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
#include "alpha_image.h"
#include <multimedia/image_framework/image_mdk_common.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_sampling_options.h>
#include "test_common.h"
#include "common/log_common.h"

enum {
    K_W = 152,
    K_H = 80,
};

Keels_Drawing_ColorFilter* make_color_filter()
{
    float colorMatrix[20] = { 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.5, 0.5, 0, 0, 0, 0.5, 0.5, 0 }; // mix G and A.
    return Keels_Drawing_ColorFilterCreateMatrix(colorMatrix);
}

Keels_Drawing_Image* make_alpha_image(int w, int h)
{
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat format = { Keels_Drawing_ColorFormat::KEELS_COLOR_FORMAT_ALPHA_8,
        Keels_Drawing_AlphaFormat::KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, w, h, &format);
    Keels_Drawing_Canvas* bmpCanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(bmpCanvas, bm);
    Keels_Drawing_CanvasClear(bmpCanvas, Keels_Drawing_ColorSetArgb(10, 0, 0, 0)); // 10 color

    for (int y = 0; y < h; ++y) {
        for (int x = y; x < w; ++x) {
            *DrawBitmapGetAddr8(bm, x, y) = 0xFF;
        }
    }
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_ImageBuildFromBitmap(image, bm);
    Keels_Drawing_CanvasDestroy(bmpCanvas);
    Keels_Drawing_BitmapDestroy(bm);
    return image;
}

AlphaImage::AlphaImage()
{
    // file gm/fontregen.cpp
    bitmapWidth_ = 256;  // 256宽度
    bitmapHeight_ = 256; // 256高度
    fileName_ = "alpha_image";
}

AlphaImage::~AlphaImage() {}

void AlphaImage::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    auto image = make_alpha_image(kSize, kSize);

    Keels_Drawing_MaskFilter* maskFilter = Keels_Drawing_MaskFilterCreateBlur(Keels_Drawing_BlurType::KEELS_NORMAL, 10.f, true);
    Keels_Drawing_SamplingOptions* option = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NONE);
    Keels_Drawing_ColorFilter* colorFilter = make_color_filter();
    Keels_Drawing_FilterSetColorFilter(filter, colorFilter);
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_FilterSetMaskFilter(filter, maskFilter);
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_Rect* dst = DrawCreateRect({ 16, 16, 16 + kSize, 16 + kSize });
    Keels_Drawing_CanvasDrawImageRect(canvas, image, dst, option);

    Keels_Drawing_FilterSetColorFilter(filter, nullptr);
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(144, 16);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(144 + kSize, 16 + kSize);
    uint32_t colors[] = { DRAW_COLORCYAN, DRAW_COLORCYAN };
    float pos[] = { 0.f, 1.f };
    Keels_Drawing_ShaderEffect* effect =
        Keels_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors, pos, 2, Keels_Drawing_TileMode::CLAMP);
    Keels_Drawing_BrushSetShaderEffect(brush, effect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    dst = DrawCreateRect({ 144, 16, 144 + kSize, 16 + kSize });
    Keels_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
    Keels_Drawing_RectDestroy(dst);

    Keels_Drawing_FilterSetColorFilter(filter, colorFilter);
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    dst = DrawCreateRect({ 16, 144, 16 + kSize, 144 + kSize });
    Keels_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
    Keels_Drawing_RectDestroy(dst);

    Keels_Drawing_FilterSetMaskFilter(filter, nullptr);
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    dst = DrawCreateRect({ 144, 144, 144 + kSize, 144 + kSize });
    Keels_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
    Keels_Drawing_RectDestroy(dst);

    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_SamplingOptionsDestroy(option);
    Keels_Drawing_MaskFilterDestroy(maskFilter);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushDestroy(brush);
}

AlphaImageAlphaTint::AlphaImageAlphaTint()
{
    // file gm/fontregen.cpp
    bitmapWidth_ = K_W;
    bitmapHeight_ = K_H;
    fileName_ = "alpha_image_alpha_tint";
}

AlphaImageAlphaTint::~AlphaImageAlphaTint() {}

void AlphaImageAlphaTint::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    uint32_t w = 64;
    uint32_t h = 64;
    Keels_Drawing_CanvasClear(canvas, DRAW_COLORGRAY);
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat format = { Keels_Drawing_ColorFormat::KEELS_COLOR_FORMAT_ALPHA_8,
        Keels_Drawing_AlphaFormat::KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, w, h, &format);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            *DrawBitmapGetAddr8(bm, x, y) = y * 4; // 4 cout
        }
    }

    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_ImageBuildFromBitmap(image, bm);
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();

    Keels_Drawing_BrushSetColor(brush, 0x8000FF00);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasTranslate(canvas, 8, 8); // 8平移距离
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, w, h);
    Keels_Drawing_SamplingOptions* option = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NONE);
    Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, option);

    Keels_Drawing_CanvasTranslate(canvas, 72, 0); // 72平移距离
    Keels_Drawing_ShaderEffect* effect = Keels_Drawing_ShaderEffectCreateImageShader(
        image, Keels_Drawing_TileMode::CLAMP, Keels_Drawing_TileMode::CLAMP, option, nullptr);
    Keels_Drawing_BrushSetShaderEffect(brush, effect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawRect(canvas, rect);

    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_BitmapDestroy(bm);
    Keels_Drawing_SamplingOptionsDestroy(option);
    Keels_Drawing_ShaderEffectDestroy(effect);

    brush = nullptr;
}
