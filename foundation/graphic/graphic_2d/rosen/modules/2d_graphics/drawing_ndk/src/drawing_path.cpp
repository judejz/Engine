/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "drawing_path.h"

#include "drawing_canvas_utils.h"

#include "draw/path.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Path* CastToPath(CJMP_Drawing_Path* cPath)
{
    return reinterpret_cast<Path*>(cPath);
}

static const Matrix* CastToMatrix(const CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static Matrix* CastToMatrix(CJMP_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<Matrix*>(cMatrix);
}

static const Rect& CastToRect(const CJMP_Drawing_Rect& cRect)
{
    return reinterpret_cast<const Rect&>(cRect);
}

static Rect* CastToRect(CJMP_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

static const RoundRect& CastToRoundRect(const CJMP_Drawing_RoundRect& cRoundRect)
{
    return reinterpret_cast<const RoundRect&>(cRoundRect);
}

static Point* CastToPoint(CJMP_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static const Point* CastToPoint(const CJMP_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

CJMP_Drawing_Path* CJMP_Drawing_PathCreate()
{
    return (CJMP_Drawing_Path*)new Path;
}

CJMP_Drawing_Path* CJMP_Drawing_PathCopy(CJMP_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (CJMP_Drawing_Path*)new Path(*path);
}

void CJMP_Drawing_PathDestroy(CJMP_Drawing_Path* cPath)
{
    if (!cPath) {
        return;
    }
    delete CastToPath(cPath);
}

void CJMP_Drawing_PathMoveTo(CJMP_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->MoveTo(x, y);
}

void CJMP_Drawing_PathRMoveTo(CJMP_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RMoveTo(x, y);
}

void CJMP_Drawing_PathLineTo(CJMP_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->LineTo(x, y);
}

void CJMP_Drawing_PathRLineTo(CJMP_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RLineTo(x, y);
}

void CJMP_Drawing_PathArcTo(
    CJMP_Drawing_Path* cPath, float x1, float y1, float x2, float y2, float startDeg, float sweepDeg)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->ArcTo(x1, y1, x2, y2, startDeg, sweepDeg);
}

void CJMP_Drawing_PathQuadTo(CJMP_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->QuadTo(ctrlX, ctrlY, endX, endY);
}

void CJMP_Drawing_PathRQuadTo(CJMP_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RQuadTo(ctrlX, ctrlY, endX, endY);
}

void CJMP_Drawing_PathConicTo(CJMP_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY, float weight)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->ConicTo(ctrlX, ctrlY, endX, endY, weight);
}

void CJMP_Drawing_PathRConicTo(CJMP_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY, float weight)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RConicTo(ctrlX, ctrlY, endX, endY, weight);
}

void CJMP_Drawing_PathCubicTo(
    CJMP_Drawing_Path* cPath, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->CubicTo(ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
}

void CJMP_Drawing_PathRCubicTo(
    CJMP_Drawing_Path* cPath, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RCubicTo(ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
}

void CJMP_Drawing_PathAddRect(
    CJMP_Drawing_Path* cPath, float left, float top, float right, float bottom, CJMP_Drawing_PathDirection dir)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRect(left, top, right, bottom, static_cast<PathDirection>(dir));
}

void CJMP_Drawing_PathAddRectWithInitialCorner(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_Rect* cRect, CJMP_Drawing_PathDirection dir, uint32_t start)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRect(CastToRect(*cRect), start, static_cast<PathDirection>(dir));
}

void CJMP_Drawing_PathAddRoundRect(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_RoundRect* roundRect, CJMP_Drawing_PathDirection dir)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (roundRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRoundRect(CastToRoundRect(*roundRect), static_cast<PathDirection>(dir));
}

void CJMP_Drawing_PathAddOvalWithInitialPoint(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_Rect* oval, uint32_t start, CJMP_Drawing_PathDirection dir)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (oval == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddOval(CastToRect(*oval), start, static_cast<PathDirection>(dir));
}

void CJMP_Drawing_PathAddArc(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Rect* arc, float startAngle, float sweepAngle)
{
    if (arc == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddArc(CastToRect(*arc), startAngle, sweepAngle);
}

void CJMP_Drawing_PathAddPath(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Path* src, const CJMP_Drawing_Matrix* matrix)
{
    if (src == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<CJMP_Drawing_Path*>(src));
    if (matrix == nullptr) {
        path->AddPath(*srcPath);
        return;
    }
    path->AddPath(*srcPath, *CastToMatrix(matrix));
}

void CJMP_Drawing_PathAddPathWithMatrixAndMode(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_Path* src, const CJMP_Drawing_Matrix* cMatrix, CJMP_Drawing_PathAddMode mode)
{
    if (mode < PATH_ADD_MODE_APPEND || mode > PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<CJMP_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        path->AddPath(*srcPath, static_cast<PathAddMode>(mode));
        return;
    }
    path->AddPath(*srcPath, *matrix, static_cast<PathAddMode>(mode));
}

void CJMP_Drawing_PathAddPathWithMode(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Path* src, CJMP_Drawing_PathAddMode mode)
{
    if (mode < PATH_ADD_MODE_APPEND || mode > PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<CJMP_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddPath(*srcPath, static_cast<PathAddMode>(mode));
}

void CJMP_Drawing_PathAddPathWithOffsetAndMode(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_Path* src, float dx, float dy, CJMP_Drawing_PathAddMode mode)
{
    if (mode < PATH_ADD_MODE_APPEND || mode > PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<CJMP_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddPath(*srcPath, dx, dy, static_cast<PathAddMode>(mode));
}

void CJMP_Drawing_PathAddOval(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Rect* oval, CJMP_Drawing_PathDirection dir)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (oval == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddOval(CastToRect(*oval), static_cast<PathDirection>(dir));
}

void CJMP_Drawing_PathAddPolygon(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Point2D* cPoints, uint32_t count, bool isClosed)
{
    if (cPoints == nullptr || count == 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Point* points = CastToPoint(cPoints);
    std::vector<Point> pointsTemp(count);
    for (uint32_t idx = 0; idx < count; idx++) {
        pointsTemp[idx] = points[idx];
    }
    path->AddPoly(pointsTemp, count, isClosed);
}

void CJMP_Drawing_PathAddCircle(CJMP_Drawing_Path* cPath, float x, float y, float radius, CJMP_Drawing_PathDirection dir)
{
    if (dir < PATH_DIRECTION_CW || dir > PATH_DIRECTION_CCW) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (radius <= 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddCircle(x, y, radius, static_cast<PathDirection>(dir));
}

bool CJMP_Drawing_PathBuildFromSvgString(CJMP_Drawing_Path* cPath, const char* str)
{
    if (str == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->BuildFromSVGString(str);
}

bool CJMP_Drawing_PathContains(CJMP_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->Contains(x, y);
}

void CJMP_Drawing_PathTransform(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Matrix* matrix)
{
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Transform(*CastToMatrix(matrix));
}

void CJMP_Drawing_PathTransformWithPerspectiveClip(
    CJMP_Drawing_Path* cPath, const CJMP_Drawing_Matrix* cMatrix, CJMP_Drawing_Path* dstPath, bool applyPerspectiveClip)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->TransformWithPerspectiveClip(*matrix, CastToPath(dstPath), applyPerspectiveClip);
}

void CJMP_Drawing_PathSetFillType(CJMP_Drawing_Path* cPath, CJMP_Drawing_PathFillType fillstyle)
{
    if (fillstyle < PATH_FILL_TYPE_WINDING || fillstyle > PATH_FILL_TYPE_INVERSE_EVEN_ODD) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->SetFillStyle(static_cast<PathFillType>(fillstyle));
}

void CJMP_Drawing_PathClose(CJMP_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Close();
}

void CJMP_Drawing_PathOffset(CJMP_Drawing_Path* cPath, CJMP_Drawing_Path* dst, float dx, float dy)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* dstPath = CastToPath(const_cast<CJMP_Drawing_Path*>(dst));
    path->Offset(dstPath, dx, dy);
}

void CJMP_Drawing_PathReset(CJMP_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Reset();
}

float CJMP_Drawing_PathGetLength(CJMP_Drawing_Path* cPath, bool forceClosed)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return path->GetLength(forceClosed);
}

bool CJMP_Drawing_PathIsClosed(CJMP_Drawing_Path* cPath, bool forceClosed)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->IsClosed(forceClosed);
}

bool CJMP_Drawing_PathGetPositionTangent(CJMP_Drawing_Path* cPath, bool forceClosed, float distance,
    CJMP_Drawing_Point2D* cPosition, CJMP_Drawing_Point2D* cTangent)
{
    Path* path = CastToPath(cPath);
    Point* position = CastToPoint(cPosition);
    Point* tangent = CastToPoint(cTangent);
    if (path == nullptr || position == nullptr || tangent == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->GetPositionAndTangent(distance, *position, *tangent, forceClosed);
}

bool CJMP_Drawing_PathOp(CJMP_Drawing_Path* cPath, const CJMP_Drawing_Path* src, CJMP_Drawing_PathOpMode op)
{
    if (op < PATH_OP_MODE_DIFFERENCE || op > PATH_OP_MODE_REVERSE_DIFFERENCE) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    Path* path = CastToPath(cPath);
    Path* srcPath = CastToPath(const_cast<CJMP_Drawing_Path*>(src));
    if (path == nullptr || srcPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->Op(*path, *srcPath, static_cast<PathOp>(op));
}

bool CJMP_Drawing_PathGetMatrix(CJMP_Drawing_Path* cPath, bool forceClosed, float distance, CJMP_Drawing_Matrix* cMatrix,
    CJMP_Drawing_PathMeasureMatrixFlags flag)
{
    if (flag < GET_POSITION_MATRIX || flag > GET_POSITION_AND_TANGENT_MATRIX) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    Path* path = CastToPath(cPath);
    Matrix* matrix = CastToMatrix(cMatrix);
    if (path == nullptr || matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->GetMatrix(forceClosed, distance, matrix, static_cast<PathMeasureMatrixFlags>(flag));
}

void CJMP_Drawing_PathGetBounds(CJMP_Drawing_Path* cPath, CJMP_Drawing_Rect* cRect)
{
    Path* path = CastToPath(cPath);
    Rect* rect = CastToRect(cRect);
    if (path == nullptr || rect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *rect = path->GetBounds();
}