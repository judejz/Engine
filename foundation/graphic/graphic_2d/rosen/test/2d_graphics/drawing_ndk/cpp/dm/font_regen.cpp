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
#include "font_regen.h"

#include <array>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

#include "common/log_common.h"

enum { WIDTH = 512, HEIGHT = 512, N = 10 };
Keels_Drawing_TextBlob* make_blob(const std::string& text, Keels_Drawing_Font* font)
{
    size_t len = text.length();
    std::array<float, N> pos;
    Keels_Drawing_TextBlobBuilder* builder = Keels_Drawing_TextBlobBuilderCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, WIDTH, HEIGHT); // 0, 0 矩阵对象创建参数

    int count = Keels_Drawing_FontCountText(font, text.c_str(), len, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    Keels_Drawing_TextBlobBuilderAllocRunPos(builder, font, count, rect);
    Keels_Drawing_TextBlob* blob = Keels_Drawing_TextBlobBuilderMake(builder);
    Keels_Drawing_TextBlobBuilderDestroy(builder);
    Keels_Drawing_RectDestroy(rect);
    return blob;
}

BadApple::BadApple()
{
    bitmapWidth_ = WIDTH;
    bitmapHeight_ = HEIGHT;
    fileName_ = "badapple";
}

void BadApple::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    static const std::string kTexts[] = {
        ("Meet"),
        ("iPad Pro"),
    };
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    float textSize = 256; //  256 FontSetTextSize 参数
    Keels_Drawing_FontSetTextSize(font, textSize);
    Keels_Drawing_TextBlob* fBlobs[3];         // Keels_Drawing_TextBlob* 3个元素
    fBlobs[0] = make_blob(kTexts[0], font); // return Keels_Drawing_TextBlobBuilderMake(builder)
    fBlobs[1] = make_blob(kTexts[1], font); // return Keels_Drawing_TextBlobBuilderMake(builder)

    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetColor(pen, 0xFF111111);
    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDrawTextBlob(canvas, fBlobs[0], 10, 260); // 10, 260 CanvasDrawTextBlob参数
    Keels_Drawing_CanvasDrawTextBlob(canvas, fBlobs[1], 10, 500); // 10, 500 CanvasDrawTextBlob参数

    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_TextBlobDestroy(fBlobs[0]);
    Keels_Drawing_TextBlobDestroy(fBlobs[1]);
    Keels_Drawing_FontDestroy(font);
}
