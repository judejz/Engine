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

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static Path* CastToPath(Keels_Drawing_Path* cPath)
{
    return reinterpret_cast<Path*>(cPath);
}

static const Matrix* CastToMatrix(const Keels_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<const Matrix*>(cMatrix);
}

static Matrix* CastToMatrix(Keels_Drawing_Matrix* cMatrix)
{
    return reinterpret_cast<Matrix*>(cMatrix);
}

static const Rect& CastToRect(const Keels_Drawing_Rect& cRect)
{
    return reinterpret_cast<const Rect&>(cRect);
}

static Rect* CastToRect(Keels_Drawing_Rect* cRect)
{
    return reinterpret_cast<Rect*>(cRect);
}

static const RoundRect& CastToRoundRect(const Keels_Drawing_RoundRect& cRoundRect)
{
    return reinterpret_cast<const RoundRect&>(cRoundRect);
}

static Point* CastToPoint(Keels_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<Point*>(cPoint);
}

static const Point* CastToPoint(const Keels_Drawing_Point2D* cPoint)
{
    return reinterpret_cast<const Point*>(cPoint);
}

Keels_Drawing_Path* Keels_Drawing_PathCreate()
{
    return (Keels_Drawing_Path*)new Path;
}

Keels_Drawing_Path* Keels_Drawing_PathCopy(Keels_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (Keels_Drawing_Path*)new Path(*path);
}

void Keels_Drawing_PathDestroy(Keels_Drawing_Path* cPath)
{
    if (!cPath) {
        return;
    }
    delete CastToPath(cPath);
}

void Keels_Drawing_PathMoveTo(Keels_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->MoveTo(x, y);
}

void Keels_Drawing_PathRMoveTo(Keels_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RMoveTo(x, y);
}

void Keels_Drawing_PathLineTo(Keels_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->LineTo(x, y);
}

void Keels_Drawing_PathRLineTo(Keels_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RLineTo(x, y);
}

void Keels_Drawing_PathArcTo(
    Keels_Drawing_Path* cPath, float x1, float y1, float x2, float y2, float startDeg, float sweepDeg)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->ArcTo(x1, y1, x2, y2, startDeg, sweepDeg);
}

void Keels_Drawing_PathQuadTo(Keels_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->QuadTo(ctrlX, ctrlY, endX, endY);
}

void Keels_Drawing_PathRQuadTo(Keels_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RQuadTo(ctrlX, ctrlY, endX, endY);
}

void Keels_Drawing_PathConicTo(Keels_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY, float weight)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->ConicTo(ctrlX, ctrlY, endX, endY, weight);
}

void Keels_Drawing_PathRConicTo(Keels_Drawing_Path* cPath, float ctrlX, float ctrlY, float endX, float endY, float weight)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RConicTo(ctrlX, ctrlY, endX, endY, weight);
}

void Keels_Drawing_PathCubicTo(
    Keels_Drawing_Path* cPath, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->CubicTo(ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
}

void Keels_Drawing_PathRCubicTo(
    Keels_Drawing_Path* cPath, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->RCubicTo(ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
}

void Keels_Drawing_PathAddRect(
    Keels_Drawing_Path* cPath, float left, float top, float right, float bottom, Keels_Drawing_PathDirection dir)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRect(left, top, right, bottom, static_cast<PathDirection>(dir));
}

void Keels_Drawing_PathAddRectWithInitialCorner(
    Keels_Drawing_Path* cPath, const Keels_Drawing_Rect* cRect, Keels_Drawing_PathDirection dir, uint32_t start)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (cRect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRect(CastToRect(*cRect), start, static_cast<PathDirection>(dir));
}

void Keels_Drawing_PathAddRoundRect(
    Keels_Drawing_Path* cPath, const Keels_Drawing_RoundRect* roundRect, Keels_Drawing_PathDirection dir)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (roundRect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddRoundRect(CastToRoundRect(*roundRect), static_cast<PathDirection>(dir));
}

void Keels_Drawing_PathAddOvalWithInitialPoint(
    Keels_Drawing_Path* cPath, const Keels_Drawing_Rect* oval, uint32_t start, Keels_Drawing_PathDirection dir)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (oval == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddOval(CastToRect(*oval), start, static_cast<PathDirection>(dir));
}

void Keels_Drawing_PathAddArc(Keels_Drawing_Path* cPath, const Keels_Drawing_Rect* arc, float startAngle, float sweepAngle)
{
    if (arc == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddArc(CastToRect(*arc), startAngle, sweepAngle);
}

void Keels_Drawing_PathAddPath(Keels_Drawing_Path* cPath, const Keels_Drawing_Path* src, const Keels_Drawing_Matrix* matrix)
{
    if (src == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<Keels_Drawing_Path*>(src));
    if (matrix == nullptr) {
        path->AddPath(*srcPath);
        return;
    }
    path->AddPath(*srcPath, *CastToMatrix(matrix));
}

void Keels_Drawing_PathAddPathWithMatrixAndMode(
    Keels_Drawing_Path* cPath, const Keels_Drawing_Path* src, const Keels_Drawing_Matrix* cMatrix, Keels_Drawing_PathAddMode mode)
{
    if (mode < KEELS_PATH_ADD_MODE_APPEND || mode > KEELS_PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<Keels_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        path->AddPath(*srcPath, static_cast<PathAddMode>(mode));
        return;
    }
    path->AddPath(*srcPath, *matrix, static_cast<PathAddMode>(mode));
}

void Keels_Drawing_PathAddPathWithMode(Keels_Drawing_Path* cPath, const Keels_Drawing_Path* src, Keels_Drawing_PathAddMode mode)
{
    if (mode < KEELS_PATH_ADD_MODE_APPEND || mode > KEELS_PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<Keels_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddPath(*srcPath, static_cast<PathAddMode>(mode));
}

void Keels_Drawing_PathAddPathWithOffsetAndMode(
    Keels_Drawing_Path* cPath, const Keels_Drawing_Path* src, float dx, float dy, Keels_Drawing_PathAddMode mode)
{
    if (mode < KEELS_PATH_ADD_MODE_APPEND || mode > KEELS_PATH_ADD_MODE_EXTEND) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* srcPath = CastToPath(const_cast<Keels_Drawing_Path*>(src));
    if (srcPath == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddPath(*srcPath, dx, dy, static_cast<PathAddMode>(mode));
}

void Keels_Drawing_PathAddOval(Keels_Drawing_Path* cPath, const Keels_Drawing_Rect* oval, Keels_Drawing_PathDirection dir)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (oval == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddOval(CastToRect(*oval), static_cast<PathDirection>(dir));
}

void Keels_Drawing_PathAddPolygon(Keels_Drawing_Path* cPath, const Keels_Drawing_Point2D* cPoints, uint32_t count, bool isClosed)
{
    if (cPoints == nullptr || count == 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Point* points = CastToPoint(cPoints);
    std::vector<Point> pointsTemp(count);
    for (uint32_t idx = 0; idx < count; idx++) {
        pointsTemp[idx] = points[idx];
    }
    path->AddPoly(pointsTemp, count, isClosed);
}

void Keels_Drawing_PathAddCircle(Keels_Drawing_Path* cPath, float x, float y, float radius, Keels_Drawing_PathDirection dir)
{
    if (dir < KEELS_PATH_DIRECTION_CW || dir > KEELS_PATH_DIRECTION_CCW) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    if (radius <= 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->AddCircle(x, y, radius, static_cast<PathDirection>(dir));
}

bool Keels_Drawing_PathBuildFromSvgString(Keels_Drawing_Path* cPath, const char* str)
{
    if (str == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->BuildFromSVGString(str);
}

bool Keels_Drawing_PathContains(Keels_Drawing_Path* cPath, float x, float y)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->Contains(x, y);
}

void Keels_Drawing_PathTransform(Keels_Drawing_Path* cPath, const Keels_Drawing_Matrix* matrix)
{
    if (matrix == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Transform(*CastToMatrix(matrix));
}

void Keels_Drawing_PathTransformWithPerspectiveClip(
    Keels_Drawing_Path* cPath, const Keels_Drawing_Matrix* cMatrix, Keels_Drawing_Path* dstPath, bool applyPerspectiveClip)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Matrix* matrix = CastToMatrix(cMatrix);
    if (matrix == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->TransformWithPerspectiveClip(*matrix, CastToPath(dstPath), applyPerspectiveClip);
}

void Keels_Drawing_PathSetFillType(Keels_Drawing_Path* cPath, Keels_Drawing_PathFillType fillstyle)
{
    if (fillstyle < KEELS_PATH_FILL_TYPE_WINDING || fillstyle > KEELS_PATH_FILL_TYPE_INVERSE_EVEN_ODD) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->SetFillStyle(static_cast<PathFillType>(fillstyle));
}

void Keels_Drawing_PathClose(Keels_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Close();
}

void Keels_Drawing_PathOffset(Keels_Drawing_Path* cPath, Keels_Drawing_Path* dst, float dx, float dy)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Path* dstPath = CastToPath(const_cast<Keels_Drawing_Path*>(dst));
    path->Offset(dstPath, dx, dy);
}

void Keels_Drawing_PathReset(Keels_Drawing_Path* cPath)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    path->Reset();
}

float Keels_Drawing_PathGetLength(Keels_Drawing_Path* cPath, bool forceClosed)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return -1;
    }
    return path->GetLength(forceClosed);
}

bool Keels_Drawing_PathIsClosed(Keels_Drawing_Path* cPath, bool forceClosed)
{
    Path* path = CastToPath(cPath);
    if (path == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->IsClosed(forceClosed);
}

bool Keels_Drawing_PathGetPositionTangent(Keels_Drawing_Path* cPath, bool forceClosed, float distance,
    Keels_Drawing_Point2D* cPosition, Keels_Drawing_Point2D* cTangent)
{
    Path* path = CastToPath(cPath);
    Point* position = CastToPoint(cPosition);
    Point* tangent = CastToPoint(cTangent);
    if (path == nullptr || position == nullptr || tangent == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->GetPositionAndTangent(distance, *position, *tangent, forceClosed);
}

bool Keels_Drawing_PathOp(Keels_Drawing_Path* cPath, const Keels_Drawing_Path* src, Keels_Drawing_PathOpMode op)
{
    if (op < KEELS_PATH_OP_MODE_DIFFERENCE || op > KEELS_PATH_OP_MODE_REVERSE_DIFFERENCE) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    Path* path = CastToPath(cPath);
    Path* srcPath = CastToPath(const_cast<Keels_Drawing_Path*>(src));
    if (path == nullptr || srcPath == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->Op(*path, *srcPath, static_cast<PathOp>(op));
}

bool Keels_Drawing_PathGetMatrix(Keels_Drawing_Path* cPath, bool forceClosed, float distance, Keels_Drawing_Matrix* cMatrix,
    Keels_Drawing_PathMeasureMatrixFlags flag)
{
    if (flag < KEELS_GET_POSITION_MATRIX || flag > KEELS_GET_POSITION_AND_TANGENT_MATRIX) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return false;
    }
    Path* path = CastToPath(cPath);
    Matrix* matrix = CastToMatrix(cMatrix);
    if (path == nullptr || matrix == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return path->GetMatrix(forceClosed, distance, matrix, static_cast<PathMeasureMatrixFlags>(flag));
}

void Keels_Drawing_PathGetBounds(Keels_Drawing_Path* cPath, Keels_Drawing_Rect* cRect)
{
    Path* path = CastToPath(cPath);
    Rect* rect = CastToRect(cRect);
    if (path == nullptr || rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *rect = path->GetBounds();
}