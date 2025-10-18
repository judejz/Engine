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

#include "bitmap_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"

void ImageBuildFromBitmap::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_BitmapFormat format = { KEELS_COLOR_FORMAT_ALPHA_8, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, 256, 256, &format); // 256, 256 宽高
    Keels_Drawing_SamplingOptions* samplingOptions =
        Keels_Drawing_SamplingOptionsCreate(KEELS_FILTER_MODE_LINEAR, KEELS_MIPMAP_MODE_NEAREST);

    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_ImageBuildFromBitmap(image, bm);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
    Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, samplingOptions);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
    Keels_Drawing_BitmapDestroy(bm);
}

void BitmapReadPixels::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 性能测试:100000次66ms
    const unsigned int width = 100;  // 100 宽度
    const unsigned int height = 100; // 100 高度
    Keels_Drawing_Bitmap* cBitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat bitmapFormat { fCT, fAT };
    Keels_Drawing_BitmapBuild(cBitmap, width, height, &bitmapFormat);
    Keels_Drawing_Image_Info imageInfo { width, height, fCT, fAT };
    void* pixels = new uint32_t[width * height];
    bool resTrue = false;
    // 将位图中的矩形区域像素数据读取到指定的内存缓冲区中,循环攻击此接口
    for (int i = 0; i < testCount_; i++) {
        resTrue =
            Keels_Drawing_BitmapReadPixels(cBitmap, &imageInfo, pixels, width * 4, 0, 0); // 4目标像素数据每行的字节数
    }
    if (resTrue == true) {
        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, width, height);
        Keels_Drawing_CanvasDrawRect(canvas, rect);
        Keels_Drawing_RectDestroy(rect);
    }
    // 释放
    if (pixels != nullptr) {
        delete[] reinterpret_cast<uint32_t*>(pixels);
        pixels = nullptr;
    }
    Keels_Drawing_BitmapDestroy(cBitmap);
}

void BitmapBuild::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    int32_t w = 128;
    int32_t h = 128;
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    void* pixels = Keels_Drawing_BitmapGetPixels(bm);
    Keels_Drawing_Image_Info imageInfo { w, h, KEELS_COLOR_FORMAT_ARGB_4444, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_ARGB_4444, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, w, h);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_BitmapBuild(bm, w, h, &cFormat);
    }
    Keels_Drawing_Bitmap* cPixels = Keels_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, w);
    Keels_Drawing_CanvasBind(canvas, cPixels);  // 将画布与bitmap绑定
    Keels_Drawing_CanvasDrawRect(canvas, rect); // 画一个矩形
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BitmapDestroy(cPixels);
    Keels_Drawing_BitmapDestroy(bm);
}

void BitmapCreateFromPixels::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    int32_t w = 256;
    int32_t h = 256;
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    void* pixels = Keels_Drawing_BitmapGetPixels(bm);
    Keels_Drawing_Image_Info imageInfo { w, h, KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_PREMUL };
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_PREMUL };
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, w, h);
    Keels_Drawing_BitmapBuild(bm, w, h, &cFormat);
    Keels_Drawing_Bitmap* cPixels = 0;
    for (int i = 0; i < testCount_; i++) {
        cPixels = Keels_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, w);
    }
    Keels_Drawing_CanvasBind(canvas, cPixels);  // 将画布与bitmap绑定
    Keels_Drawing_CanvasDrawOval(canvas, rect); // 画一个椭圆
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BitmapDestroy(cPixels);
    Keels_Drawing_BitmapDestroy(bm);
}
