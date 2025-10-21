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
#include "anisotropic.h"
#include <linux/pcitest.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_surface.h>
#include "test_common.h"
#include "common/log_common.h"

enum SkAlphaType : int {
    K_UNKNOWN_SK_ALPHA_TYPE,                              // !< uninitialized
    K_OPAQUE_SK_ALPHA_TYPE,                               // !< pixel is opaque
    K_PREMUL_SK_ALPHA_TYPE,                               // !< pixel components are premultiplied by alpha
    K_UNPREMUL_SK_ALPHA_TYPE,                             // !< pixel components are independent of alpha
    K_LAST_ENUM_SK_ALPHA_TYPE = K_UNPREMUL_SK_ALPHA_TYPE, // !< last valid value
};

float g_scales[] = { 0.9f, 0.8f, 0.75f, 0.6f, 0.5f, 0.4f, 0.25f, 0.2f, 0.1f };

Anisotropic::~Anisotropic() {}

void Anisotropic::DrawImage(Keels_Drawing_Canvas* canvas, Keels_Drawing_Image* image, Keels_Drawing_Bitmap* bitmap)
{
    Keels_Drawing_SamplingOptions* fsampling = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_LINEAR);
    int size = sizeof(g_scales) / sizeof(g_scales[0]);
    Keels_Drawing_CanvasClear(canvas, 0xFFCCCCCC);

    for (int i = 0; i < size; ++i) {
        int height = (int)(Keels_Drawing_BitmapGetHeight(bitmap) * g_scales[i]);

        int yOff;
        if (i <= size / 2) { // 2cout
            yOff = kSpacer + i * (Keels_Drawing_BitmapGetHeight(bitmap) + kSpacer);
        } else {
            yOff = (size - i) * (Keels_Drawing_BitmapGetHeight(bitmap) + kSpacer) - height;
        }

        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate((float)kSpacer, (float)yOff,
            (float)Keels_Drawing_BitmapGetWidth(bitmap) + (float)kSpacer, (float)height + (float)yOff);
        Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, fsampling);
        Keels_Drawing_RectDestroy(rect);
    }

    for (int i = 0; i < size; ++i) {
        int width = (int)(Keels_Drawing_BitmapGetWidth(bitmap) * g_scales[i]);

        int xOff;
        int yOff;
        if (i <= size / 2) {                                        // 2被除数
            xOff = Keels_Drawing_BitmapGetWidth(bitmap) + 2 * kSpacer; // 2 cout
            yOff = kSpacer + i * (Keels_Drawing_BitmapGetHeight(bitmap) + kSpacer);
        } else {
            xOff = Keels_Drawing_BitmapGetWidth(bitmap) + 2 * kSpacer + Keels_Drawing_BitmapGetWidth(bitmap) - width; // 2cout
            yOff = kSpacer + (size - i - 1) * (Keels_Drawing_BitmapGetHeight(bitmap) + kSpacer);
        }

        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate((float)xOff, (float)yOff, (float)width + (float)xOff,
            (float)Keels_Drawing_BitmapGetHeight(bitmap) + (float)yOff);
        Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, fsampling);
        Keels_Drawing_RectDestroy(rect);
    }
    Keels_Drawing_SamplingOptionsDestroy(fsampling);
}

void Anisotropic::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_Canvas* bimap_canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bitmap, kImageSize, kImageSize, &cFormat);
    Keels_Drawing_CanvasBind(bimap_canvas, bitmap);
    Keels_Drawing_CanvasClear(bimap_canvas, 0xFFFFFFFF);
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    Keels_Drawing_CanvasAttachBrush(bimap_canvas, brush);
    Keels_Drawing_CanvasTranslate(bimap_canvas, kImageSize / 2.0f, kImageSize / 2.0f); // 2.0f距离
    for (int i = 0; i < kNumLines; ++i, angle += kAngleStep) {
        float sin = sinf(angle);
        float cos = cosf(angle);
        Keels_Drawing_CanvasDrawLine(
            bimap_canvas, cos * kInnerOffset, sin * kInnerOffset, cos * kImageSize / 2, sin * kImageSize / 2); // 2 cout
    }

    Keels_Drawing_CanvasDetachBrush(bimap_canvas);
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    DrawImage(canvas, image, bitmap);

    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_CanvasDestroy(bimap_canvas);
}
