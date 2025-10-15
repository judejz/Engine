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
#ifndef FILL_TYPES_PERSP_H
#define FILL_TYPES_PERSP_H
#include <bits/alltypes.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"

class FillTypePersp : public TestBase {
    typedef struct {
        int x;
        int y;
        Keels_Drawing_PathFillType ft;
        float scale;
    } DATA_PARAM;

public:
    FillTypePersp();
    ~FillTypePersp() override {};

protected:
    void MakePath();
    void ShowPath(Keels_Drawing_Canvas* canvas, DATA_PARAM param, Keels_Drawing_Brush* brush);
    void ShowFour(Keels_Drawing_Canvas* canvas, float scale, bool aa);
    void OnTestFunction(Keels_Drawing_Canvas* canvas) override;
    Keels_Drawing_Path* fPath = nullptr;
};
#endif // AA_RECT_MODES_H