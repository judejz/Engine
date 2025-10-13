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

#include "drawing_matrix.h"

#include <vector>

#include "drawing_canvas_utils.h"

#include "utils/matrix.h"
#include "utils/rect.h"

static constexpr int POLY_POINT_COUNT_MAX = 4;
using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Matrix* CastToMatrix(CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<Matrix*>(cMatrix);
}

static const Matrix* CastToMatrix(const CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static Point* CastToPoint(CJMP_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static const Point* CastToPoint(const CJMP_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

static Rect& CastToRect(CJMP_Drawing_Rect& cRect)
{
    return reinterpret_cast<Rect&>(cRect);
}

static const Rect& CastToRect(const CJMP_Drawing_Rect& cRect)
{
    return reinterpret_cast<const Rect&>(cRect);
}

CJMP_Drawing_Matrix* CJMP_Drawing_MatrixCreate()
{
    return (CJMP_Drawing_Matrix*)new Matrix();
}

CJMP_Drawing_Matrix* CJMP_Drawing_MatrixCreateRotation(float deg, float x, float y)
{
    Matrix* matrix = new Matrix();
    matrix->Rotate(deg, x, y);
    return (CJMP_Drawing_Matrix*)matrix;
}

CJMP_Drawing_Matrix* CJMP_Drawing_MatrixCreateScale(float sx, float sy, float px, float py)
{
    Matrix* matrix = new Matrix();
    matrix->Scale(sx, sy, px, py);
    return (CJMP_Drawing_Matrix*)matrix;
}

CJMP_Drawing_Matrix* CJMP_Drawing_MatrixCreateTranslation(float dx, float dy)
{
    Matrix* matrix = new Matrix();
    matrix->Translate(dx, dy);
    return (CJMP_Drawing_Matrix*)matrix;
}

void CJMP_Drawing_MatrixSetMatrix(CJMP_Drawing_Matrix* cMatrix, float scaleX, float skewX, float transX, float skewY,
    float scaleY, float transY, float persp0, float persp1, float persp2)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->SetMatrix(scaleX, skewX, transX, skewY, scaleY, transY, persp0, persp1, persp2);
}

bool CJMP_Drawing_MatrixSetRectToRect(
    CJMP_Drawing_Matrix* cMatrix, const CJMP_Drawing_Rect* src, const CJMP_Drawing_Rect* dst, CJMP_Drawing_ScaleToFit stf)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr || src == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return matrix->SetRectToRect(CastToRect(*src), CastToRect(*dst), static_cast<ScaleToFit>(stf));
}

void CJMP_Drawing_MatrixPreScale(CJMP_Drawing_Matrix* cMatrix, float sx, float sy, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PreScale(sx, sy, px, py);
}

void CJMP_Drawing_MatrixPreTranslate(CJMP_Drawing_Matrix* cMatrix, float dx, float dy)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PreTranslate(dx, dy);
}

void CJMP_Drawing_MatrixPreRotate(CJMP_Drawing_Matrix* cMatrix, float degree, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PreRotate(degree, px, py);
}

void CJMP_Drawing_MatrixPostScale(CJMP_Drawing_Matrix* cMatrix, float sx, float sy, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PostScale(sx, sy, px, py);
}

void CJMP_Drawing_MatrixPostTranslate(CJMP_Drawing_Matrix* cMatrix, float dx, float dy)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PostTranslate(dx, dy);
}

void CJMP_Drawing_MatrixPostRotate(CJMP_Drawing_Matrix* cMatrix, float degree, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->PostRotate(degree, px, py);
}

void CJMP_Drawing_MatrixReset(CJMP_Drawing_Matrix* cMatrix)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->Reset();
}

void CJMP_Drawing_MatrixConcat(CJMP_Drawing_Matrix* cTotal, const CJMP_Drawing_Matrix* cA, const CJMP_Drawing_Matrix* cB)
{
    if (cTotal == nullptr || cA == nullptr || cB == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Matrix* total = CastToMatrix(cTotal);
    Matrix* a = CastToMatrix(const_cast<CJMP_Drawing_Matrix*>(cA));
    Matrix* b = CastToMatrix(const_cast<CJMP_Drawing_Matrix*>(cB));
    *total = *a;
    total->PreConcat(*b);
}

float CJMP_Drawing_MatrixGetValue(CJMP_Drawing_Matrix* cMatrix, int index)
{
    if (cMatrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }

    // 3x3 matrix index is between 0-8
    if (index < 0 || index > 8) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return 0;
    }
    Matrix* matrix = CastToMatrix(cMatrix);
    return matrix->Get(index);
}

void CJMP_Drawing_MatrixRotate(CJMP_Drawing_Matrix* cMatrix, float degree, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->Rotate(degree, px, py);
}

void CJMP_Drawing_MatrixTranslate(CJMP_Drawing_Matrix* cMatrix, float dx, float dy)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->Translate(dx, dy);
}

void CJMP_Drawing_MatrixScale(CJMP_Drawing_Matrix* cMatrix, float sx, float sy, float px, float py)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    matrix->Scale(sx, sy, px, py);
}

bool CJMP_Drawing_MatrixInvert(CJMP_Drawing_Matrix* cMatrix, CJMP_Drawing_Matrix* inverse)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Matrix* inverseMatrix = CastToMatrix(inverse);
    if (inverseMatrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return matrix->Invert(*inverseMatrix);
}

bool CJMP_Drawing_MatrixIsEqual(CJMP_Drawing_Matrix* cMatrix, CJMP_Drawing_Matrix* other)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Matrix* otherMatrix = CastToMatrix(other);
    if (otherMatrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return (*matrix == *otherMatrix);
}

bool CJMP_Drawing_MatrixSetPolyToPoly(
    CJMP_Drawing_Matrix* cMatrix, const CJMP_Drawing_Point2D* src, const CJMP_Drawing_Point2D* dst, uint32_t count)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    if (count > POLY_POINT_COUNT_MAX) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    return matrix->SetPolyToPoly(CastToPoint(src), CastToPoint(dst), count);
}

void CJMP_Drawing_MatrixMapPoints(
    const CJMP_Drawing_Matrix* cMatrix, const CJMP_Drawing_Point2D* src, CJMP_Drawing_Point2D* dst, int count)
{
    if (src == nullptr || dst == nullptr || count <= 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Point* srcTemp = CastToPoint(src);
    Point* dstTemp = CastToPoint(dst);
    std::vector<Point> srcPoints(count);
    std::vector<Point> dstPoints(count);
    for (int idx = 0; idx < count; idx++) {
        srcPoints[idx] = srcTemp[idx];
        dstPoints[idx] = dstTemp[idx];
    }
    matrix->MapPoints(dstPoints, srcPoints, count);
    for (int idx = 0; idx < count; idx++) {
        dstTemp[idx] = dstPoints[idx];
    }
}

bool CJMP_Drawing_MatrixMapRect(const CJMP_Drawing_Matrix* cMatrix, const CJMP_Drawing_Rect* src, CJMP_Drawing_Rect* dst)
{
    if (src == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return matrix->MapRect(CastToRect(*dst), CastToRect(*src));
}

bool CJMP_Drawing_MatrixIsIdentity(CJMP_Drawing_Matrix* cMatrix)
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return matrix->IsIdentity();
}

CJMP_Drawing_ErrorCode CJMP_Drawing_MatrixGetAll(CJMP_Drawing_Matrix* cMatrix, float value[9])
{
    Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr || value == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    std::array<float, 9> buffer; // 9:size of buffer
    matrix->GetAll(buffer);
    for (int i = 0; i < 9; ++i) { // 9:size of value
        value[i] = buffer[i];
    }
    return CJMP_DRAWING_SUCCESS;
}

void CJMP_Drawing_MatrixDestroy(CJMP_Drawing_Matrix* cMatrix)
{
    if (!cMatrix) {
        return;
    }
    delete CastToMatrix(cMatrix);
}
