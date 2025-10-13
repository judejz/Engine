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

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Point* CastToPoint(CJMP_Drawing_Point* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static const Point* CastToPoint(const CJMP_Drawing_Point* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

CJMP_Drawing_Point* CJMP_Drawing_PointCreate(float x, float y)
{
    return (CJMP_Drawing_Point*)new Point(x, y);
}

void CJMP_Drawing_PointDestroy(CJMP_Drawing_Point* cPoint)
{
    if (!cPoint) {
        return;
    }
    delete CastToPoint(cPoint);
}

CJMP_Drawing_ErrorCode CJMP_Drawing_PointGetX(const CJMP_Drawing_Point* cPoint, float* x)
{
    const Point* point = CastToPoint(cPoint);
    if (point == nullptr || x == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    *x = point->GetX();
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_PointGetY(const CJMP_Drawing_Point* cPoint, float* y)
{
    const Point* point = CastToPoint(cPoint);
    if (point == nullptr || y == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    *y = point->GetY();
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_PointSet(CJMP_Drawing_Point* cPoint, float x, float y)
{
    Point* point = CastToPoint(cPoint);
    if (point == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    point->Set(x, y);
    return CJMP_DRAWING_SUCCESS;
}
