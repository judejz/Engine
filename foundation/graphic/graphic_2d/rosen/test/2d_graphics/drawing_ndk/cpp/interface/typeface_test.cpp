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

#include "typeface_test.h"

#include <bits/alltypes.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_memory_stream.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>
#include <native_drawing/drawing_typeface.h>

#include "test_common.h"
#include "typeface_test.h"

#include "common/log_common.h"

const float_t NUM_50 = (50);
const float_t NUM_100 = (100);
const float_t NUM_200 = (200);

void TypefaceCreateDefault::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    const char* text = "hello";
    size_t len = strlen(text);
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_Typeface* typeface;
    Keels_Drawing_FontSetTextSize(font, NUM_50);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        typeface = Keels_Drawing_TypefaceCreateDefault();
        Keels_Drawing_TypefaceDestroy(typeface);
    }
    typeface = Keels_Drawing_TypefaceCreateDefault();
    Keels_Drawing_FontSetTypeface(font, typeface);

    Keels_Drawing_TextBlob* textblob = Keels_Drawing_TextBlobCreateFromText(text, len, font, KEELS_TEXT_ENCODING_UTF8);

    Keels_Drawing_CanvasAttachPen(canvas, pen);

    Keels_Drawing_CanvasDrawTextBlob(canvas, textblob, NUM_200, NUM_200);
    Keels_Drawing_TextBlobDestroy(textblob);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_TypefaceDestroy(typeface);
}

void TypefaceCreateFromFile::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    const char* text = "hello";
    size_t len = strlen(text);
    const char path[] = "D:/pic/MyApplication_c_perf_demo/entry/src/main/cpp/hello.cpp";
    int index = 10;
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_FontSetTextSize(font, NUM_50);

    Keels_Drawing_Typeface* typeface;
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    for (int i = 0; i < testCount_; i++) {
        typeface = Keels_Drawing_TypefaceCreateFromFile(path, index);
        Keels_Drawing_TypefaceDestroy(typeface);
    }
    typeface = Keels_Drawing_TypefaceCreateFromFile(path, index);
    Keels_Drawing_FontSetTypeface(font, typeface);
    Keels_Drawing_TextBlob* textblob = Keels_Drawing_TextBlobCreateFromText(text, len, font, KEELS_TEXT_ENCODING_UTF8);
    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDrawTextBlob(canvas, textblob, NUM_100, NUM_100);

    Keels_Drawing_TypefaceDestroy(typeface);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_TypefaceDestroy(typeface);
}

void TypefaceCreateFromStream::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_FontSetTextSize(font, NUM_50);

    char data[] = "Hello, World!";
    size_t length = sizeof(data) - 1;

    Keels_Drawing_MemoryStream* memoryStream;
    Keels_Drawing_Typeface* typeface;
    for (int i = 0; i < testCount_; i++) {
        memoryStream = Keels_Drawing_MemoryStreamCreate(data, length, true);
        typeface = Keels_Drawing_TypefaceCreateFromStream(memoryStream, 0);
        Keels_Drawing_TypefaceDestroy(typeface);
        Keels_Drawing_MemoryStreamDestroy(memoryStream);
    }
    memoryStream = Keels_Drawing_MemoryStreamCreate(data, length, true);
    typeface = Keels_Drawing_TypefaceCreateFromStream(memoryStream, 0);

    Keels_Drawing_FontSetTypeface(font, typeface);
    Keels_Drawing_TextBlob* textblob = Keels_Drawing_TextBlobCreateFromText(data, length, font, KEELS_TEXT_ENCODING_UTF8);
    Keels_Drawing_CanvasDrawTextBlob(canvas, textblob, NUM_100, NUM_100);

    Keels_Drawing_TextBlobDestroy(textblob);
    Keels_Drawing_TypefaceDestroy(typeface);
    Keels_Drawing_MemoryStreamDestroy(memoryStream);
    Keels_Drawing_FontDestroy(font);
}