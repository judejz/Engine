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

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Rect* CastToRect(Keels_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

Keels_Drawing_Rect* Keels_Drawing_RectCreate(float left, float top, float right, float bottom)
{
    return (Keels_Drawing_Rect*)new Rect(left, top, right, bottom);
}

bool Keels_Drawing_RectIntersect(Keels_Drawing_Rect* cRect, const Keels_Drawing_Rect* other)
{
    Rect* rect = CastToRect(cRect);
    const Rect* otherRect = reinterpret_cast<const Rect*>(other);
    if (rect == nullptr || otherRect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return rect->Intersect(*otherRect);
}

bool Keels_Drawing_RectJoin(Keels_Drawing_Rect* cRect, const Keels_Drawing_Rect* other)
{
    Rect* rect = CastToRect(cRect);
    const Rect* otherRect = reinterpret_cast<const Rect*>(other);
    if (rect == nullptr || otherRect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return rect->Join(*otherRect);
}

void Keels_Drawing_RectSetTop(Keels_Drawing_Rect* cRect, float top)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetTop(top);
}

void Keels_Drawing_RectSetBottom(Keels_Drawing_Rect* cRect, float bottom)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetBottom(bottom);
}

void Keels_Drawing_RectSetLeft(Keels_Drawing_Rect* cRect, float left)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetLeft(left);
}

void Keels_Drawing_RectSetRight(Keels_Drawing_Rect* cRect, float right)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    rect->SetRight(right);
}

float Keels_Drawing_RectGetTop(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetTop();
}

float Keels_Drawing_RectGetBottom(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetBottom();
}

float Keels_Drawing_RectGetLeft(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetLeft();
}

float Keels_Drawing_RectGetRight(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetRight();
}

float Keels_Drawing_RectGetHeight(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetHeight();
}

float Keels_Drawing_RectGetWidth(Keels_Drawing_Rect* cRect)
{
    Rect* rect = CastToRect(cRect);
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0.f;
    }
    return rect->GetWidth();
}

void Keels_Drawing_RectCopy(Keels_Drawing_Rect* sRect, Keels_Drawing_Rect* dRect)
{
    Rect* rectSrc = CastToRect(dRect);
    if (rectSrc == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    Rect* rectDst = CastToRect(sRect);
    if (rectDst == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    rectSrc->SetLeft(rectDst->GetLeft());
    rectSrc->SetTop(rectDst->GetTop());
    rectSrc->SetRight(rectDst->GetRight());
    rectSrc->SetBottom(rectDst->GetBottom());
}

void Keels_Drawing_RectDestroy(Keels_Drawing_Rect* cRect)
{
    if (!cRect) {
        return;
    }
    delete CastToRect(cRect);
}
