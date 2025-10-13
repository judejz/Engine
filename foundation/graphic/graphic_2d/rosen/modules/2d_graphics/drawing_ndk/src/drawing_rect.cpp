/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "drawing_rect.h"

#include "drawing_canvas_utils.h"

#include "utils/rect.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Rect* CastToRect(CJMP_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

CJMP_Drawing_Rect* CJMP_Drawing_RectCreate(float left, float top, float right, float bottom)
{
    return (CJMP_Drawing_Rect*)new Rect(left, top, right, bottom);
}

bool CJMP_Drawing_RectIntersect(CJMP_Drawing_Rect* cRect, const CJMP_Drawing_Rect* other)
{
    Rect* rect = CastToRect(cRect);
    const Rect* otherRect = reinterpret_cast<const Rect*>(other);
    if (rect == nullptr || otherRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return rect->Intersect(*otherRect);
}

bool CJMP_Drawing_RectJoin(CJMP_Drawing_Rect* cRect, const CJMP_Drawing_Rect* other)
{
    Rect* rect = CastToRect(cRect);
    const Rect* otherRect = reinterpret_cast<const Rect*>(other);
    if (rect == nullptr || otherRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return rect->Join(*otherRect);
}

void CJMP_Drawing_RectSetTop(CJMP_Drawing_Rect* cRect, float top)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetTop(top);
}

void CJMP_Drawing_RectSetBottom(CJMP_Drawing_Rect* cRect, float bottom)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetBottom(bottom);
}

void CJMP_Drawing_RectSetLeft(CJMP_Drawing_Rect* cRect, float left)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetLeft(left);
}

void CJMP_Drawing_RectSetRight(CJMP_Drawing_Rect* cRect, float right)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetRight(right);
}

float CJMP_Drawing_RectGetTop(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetTop();
}

float CJMP_Drawing_RectGetBottom(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetBottom();
}

float CJMP_Drawing_RectGetLeft(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetLeft();
}

float CJMP_Drawing_RectGetRight(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetRight();
}

float CJMP_Drawing_RectGetHeight(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetHeight();
}

float CJMP_Drawing_RectGetWidth(CJMP_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetWidth();
}

void CJMP_Drawing_RectCopy(CJMP_Drawing_Rect* sRect, CJMP_Drawing_Rect* dRect)
{
    Rect* rectSrc = CastToRect(dRect);
    if (rectSrc == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    Rect* rectDst = CastToRect(sRect);
    if (rectDst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    rectSrc->SetLeft(rectDst->GetLeft());
    rectSrc->SetTop(rectDst->GetTop());
    rectSrc->SetRight(rectDst->GetRight());
    rectSrc->SetBottom(rectDst->GetBottom());
}

void CJMP_Drawing_RectDestroy(CJMP_Drawing_Rect* cRect)
{
    if (!cRect) {
        return;
    }
    delete CastToRect(cRect);
}
