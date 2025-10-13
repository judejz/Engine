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

#include "drawing_region.h"

#include "drawing_canvas_utils.h"

#include "utils/region.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static const Path* CastToPath(const CJMP_Drawing_Path* cPath)
{
    return reinterpret_cast<const Path*>(cPath);
}

static Region* CastToRegion(CJMP_Drawing_Region* cRegion)
{
    return reinterpret_cast<Region*>(cRegion);
}

static const Rect* CastToRect(const CJMP_Drawing_Rect* cRect)
{
    return reinterpret_cast<const Rect*>(cRect);
}

CJMP_Drawing_Region* CJMP_Drawing_RegionCreate()
{
    return (CJMP_Drawing_Region*)new Region();
}

bool CJMP_Drawing_RegionContains(CJMP_Drawing_Region* cRegion, int32_t x, int32_t y)
{
    Region* region = CastToRegion(cRegion);
    if (region == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return region->Contains(x, y);
}

bool CJMP_Drawing_RegionOp(CJMP_Drawing_Region* cRegion, const CJMP_Drawing_Region* cDst, CJMP_Drawing_RegionOpMode op)
{
    Region* region = CastToRegion(cRegion);
    Region* dst = CastToRegion(const_cast<CJMP_Drawing_Region*>(cDst));
    if (region == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    if (op < REGION_OP_MODE_DIFFERENCE || op > REGION_OP_MODE_REPLACE) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    return region->Op(*dst, static_cast<RegionOp>(op));
}

bool CJMP_Drawing_RegionSetRect(CJMP_Drawing_Region* cRegion, const CJMP_Drawing_Rect* cRect)
{
    const Rect* rect = CastToRect(cRect);
    Region* region = CastToRegion(cRegion);
    if (region == nullptr || rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    int left = rect->GetLeft();
    int right = rect->GetRight();
    int top = rect->GetTop();
    int bottom = rect->GetBottom();
    RectI rectI(left, top, right, bottom);
    return region->SetRect(rectI);
}

bool CJMP_Drawing_RegionSetPath(CJMP_Drawing_Region* cRegion, const CJMP_Drawing_Path* cPath, const CJMP_Drawing_Region* cClip)
{
    Region* region = CastToRegion(cRegion);
    const Path* path = CastToPath(cPath);
    Region* clip = CastToRegion(const_cast<CJMP_Drawing_Region*>(cClip));
    if (region == nullptr || path == nullptr || clip == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return region->SetPath(*path, *clip);
}

void CJMP_Drawing_RegionDestroy(CJMP_Drawing_Region* cRegion)
{
    if (cRegion == nullptr) {
        return;
    }
    delete CastToRegion(cRegion);
}
