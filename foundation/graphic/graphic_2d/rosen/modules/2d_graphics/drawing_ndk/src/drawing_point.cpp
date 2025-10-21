/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "drawing_point.h"

#include "utils/point.h"
#include "utils/point3.h"
#include "drawing_canvas_utils.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Point* CastToPoint(Keels_Drawing_Point* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static const Point* CastToPoint(const Keels_Drawing_Point* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

Keels_Drawing_Point* Keels_Drawing_PointCreate(float x, float y)
{
    return (Keels_Drawing_Point*)new Point(x, y);
}

void Keels_Drawing_PointDestroy(Keels_Drawing_Point* cPoint)
{
    if (!cPoint) {
        return;
    }
    delete CastToPoint(cPoint);
}

Keels_Drawing_ErrorCode Keels_Drawing_PointGetX(const Keels_Drawing_Point* cPoint, float* x)
{
    const Point* point = CastToPoint(cPoint);
    if (point == nullptr || x == nullptr) {
        return KEELS_DRAWING_ERROR_INVALID_PARAMETER;
    }
    *x = point->GetX();
    return KEELS_DRAWING_SUCCESS;
}

Keels_Drawing_ErrorCode Keels_Drawing_PointGetY(const Keels_Drawing_Point* cPoint, float* y)
{
    const Point* point = CastToPoint(cPoint);
    if (point == nullptr || y == nullptr) {
        return KEELS_DRAWING_ERROR_INVALID_PARAMETER;
    }
    *y = point->GetY();
    return KEELS_DRAWING_SUCCESS;
}

Keels_Drawing_ErrorCode Keels_Drawing_PointSet(Keels_Drawing_Point* cPoint, float x, float y)
{
    Point* point = CastToPoint(cPoint);
    if (point == nullptr) {
        return KEELS_DRAWING_ERROR_INVALID_PARAMETER;
    }
    point->Set(x, y);
    return KEELS_DRAWING_SUCCESS;
}
