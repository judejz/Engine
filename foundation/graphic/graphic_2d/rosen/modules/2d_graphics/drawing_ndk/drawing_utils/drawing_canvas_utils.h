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

#ifndef DRAWING_CANVAS_H
#define DRAWING_CANVAS_H
#include "draw/canvas.h"
#include "drawing_error_code.h"
#include "utils/rect.h"
#include "utils/sampling_options.h"

namespace {
// Default typeface does not support chinese characters, needs to load chinese character ttf file.
static constexpr char ZH_CN_TTF[] = "/system/fonts/HarmonyOS_Sans_SC.ttf";
} // namespace

namespace Keels {
namespace Media {
class PixelMap;
}
} // namespace Keels

class DrawingCanvasUtils {
public:
    static void DrawPixelMapRect(Keels::Rosen::Drawing::Canvas* canvas, std::shared_ptr<Keels::Media::PixelMap> pixelMap,
        const Keels::Rosen::Drawing::Rect* src, const Keels::Rosen::Drawing::Rect* dst,
        const Keels::Rosen::Drawing::SamplingOptions* sampling);
};

inline std::shared_ptr<Keels::Rosen::Drawing::Typeface> g_LoadZhCnTypeface()
{
    auto typeface = Keels::Rosen::Drawing::Typeface::MakeFromFile(ZH_CN_TTF);
    if (typeface == nullptr) {
        typeface = Keels::Rosen::Drawing::Typeface::MakeDefault();
    }
    return typeface;
}

extern Keels_Drawing_ErrorCode g_drawingErrorCode;
#endif // DRAWING_CANVAS_H