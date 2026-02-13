/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
#include "path_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_matrix.h"
#include "drawing_path.h"
#include "drawing_rect.h"
#include "drawing_round_rect.h"
#include "drawing_types.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t PATH_DIRECTION_ENUM_SIZE = 2;
constexpr size_t PATH_ADD_MODE_ENUM_SIZE = 2;
constexpr size_t PATH_FILL_TYPE_ENUM_SIZE = 4;
constexpr size_t PATH_OP_MODE_ENUM_SIZE = 5;
constexpr size_t PATH_MATRIX_FLAGS_ENUM_SIZE = 3;
constexpr uint32_t MAX_ARRAY_SIZE = 5000;
} // namespace

namespace Drawing {
void NativeDrawingPathTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float x = GetObject<float>();
    float y = GetObject<float>();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(nullptr, x, y);
    Keels_Drawing_PathMoveTo(path, x, y);
    Keels_Drawing_PathRMoveTo(nullptr, x, y);
    Keels_Drawing_PathRMoveTo(path, x, y);
    Keels_Drawing_PathLineTo(nullptr, x, y);
    Keels_Drawing_PathLineTo(path, x, y);
    Keels_Drawing_PathRLineTo(nullptr, x, y);
    Keels_Drawing_PathRLineTo(path, x, y);
    Keels_Drawing_PathClose(nullptr);
    Keels_Drawing_PathClose(path);

    Keels_Drawing_Path* pathCopyNull = Keels_Drawing_PathCopy(nullptr);
    Keels_Drawing_Path* pathCopy = Keels_Drawing_PathCopy(path);

    Keels_Drawing_PathDestroy(pathCopyNull);
    Keels_Drawing_PathDestroy(pathCopy);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float x1 = GetObject<float>();
    float y1 = GetObject<float>();
    float x2 = GetObject<float>();
    float y2 = GetObject<float>();
    float weight = GetObject<float>();
    float endX = GetObject<float>();
    float endY = GetObject<float>();
    float startDeg = GetObject<float>();
    float sweepDeg = GetObject<float>();

    Keels_Drawing_Path* pathArcTo = Keels_Drawing_PathCreate();
    Keels_Drawing_PathArcTo(nullptr, x1, y1, x2, y2, startDeg, sweepDeg);
    Keels_Drawing_PathArcTo(pathArcTo, x1, y1, x2, y2, startDeg, sweepDeg);

    Keels_Drawing_Path* pathQuadTo = Keels_Drawing_PathCreate();
    Keels_Drawing_PathQuadTo(nullptr, x1, y1, x2, y2);
    Keels_Drawing_PathQuadTo(pathQuadTo, x1, y1, x2, y2);
    Keels_Drawing_PathRQuadTo(nullptr, x1, y1, x2, y2);
    Keels_Drawing_PathRQuadTo(pathQuadTo, x1, y1, x2, y2);

    Keels_Drawing_Path* pathConicTo = Keels_Drawing_PathCreate();
    Keels_Drawing_PathConicTo(nullptr, x1, y1, x2, y2, weight);
    Keels_Drawing_PathConicTo(pathConicTo, x1, y1, x2, y2, weight);
    Keels_Drawing_PathRConicTo(nullptr, x1, y1, x2, y2, weight);
    Keels_Drawing_PathRConicTo(pathConicTo, x1, y1, x2, y2, weight);

    Keels_Drawing_Path* pathCubicTo = Keels_Drawing_PathCreate();
    Keels_Drawing_PathCubicTo(nullptr, x1, y1, x2, y2, endX, endY);
    Keels_Drawing_PathCubicTo(pathCubicTo, x1, y1, x2, y2, endX, endY);
    Keels_Drawing_PathRCubicTo(nullptr, x1, y1, x2, y2, endX, endY);
    Keels_Drawing_PathRCubicTo(pathCubicTo, x1, y1, x2, y2, endX, endY);

    Keels_Drawing_PathDestroy(pathArcTo);
    Keels_Drawing_PathDestroy(pathQuadTo);
    Keels_Drawing_PathDestroy(pathConicTo);
    Keels_Drawing_PathDestroy(pathCubicTo);
}

void NativeDrawingPathTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    float xRad = GetObject<float>();
    float yRad = GetObject<float>();
    uint32_t start = GetObject<uint32_t>();
    uint32_t pathDirection = GetObject<uint32_t>();

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddRect(path, left, top, right, bottom, static_cast<Keels_Drawing_PathDirection>(pathDirection));
    Keels_Drawing_PathAddRect(nullptr, left, top, right, bottom,
        static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddRect(path, left, top, right, bottom,
        static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));

    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_PathAddRectWithInitialCorner(path, rect, static_cast<Keels_Drawing_PathDirection>(pathDirection), start);
    Keels_Drawing_PathAddRectWithInitialCorner(
        nullptr, rect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE), start);
    Keels_Drawing_PathAddRectWithInitialCorner(
        path, nullptr, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE), start);
    Keels_Drawing_PathAddRectWithInitialCorner(
        path, rect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE), start);

    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, xRad, yRad);
    Keels_Drawing_PathAddRoundRect(path, roundRect, static_cast<Keels_Drawing_PathDirection>(pathDirection));
    Keels_Drawing_PathAddRoundRect(
        nullptr, roundRect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddRoundRect(
        path, nullptr, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddRoundRect(
        path, roundRect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));

    Keels_Drawing_PathAddOvalWithInitialPoint(
        nullptr, rect, start, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddOvalWithInitialPoint(
        path, nullptr, start, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddOvalWithInitialPoint(
        path, rect, start, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));

    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
}

void NativeDrawingPathTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    float startAngle = GetObject<float>();
    float sweepAngle = GetObject<float>();
    uint32_t pathAddMode = GetObject<uint32_t>();
    float scaleX = GetObject<float>();
    float skewX = GetObject<float>();
    float transX = GetObject<float>();
    float skewY = GetObject<float>();
    float scaleY = GetObject<float>();
    float transY = GetObject<float>();
    float persp0 = GetObject<float>();
    float persp1 = GetObject<float>();
    float persp2 = GetObject<float>();

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_PathAddArc(nullptr, rect, startAngle, sweepAngle);
    Keels_Drawing_PathAddArc(path, nullptr, startAngle, sweepAngle);
    Keels_Drawing_PathAddArc(path, rect, startAngle, sweepAngle);

    Keels_Drawing_Path* destPath = Keels_Drawing_PathCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, scaleX, skewX, transX, skewY, scaleY, transY, persp0, persp1, persp2);

    Keels_Drawing_PathAddPath(nullptr, path, matrix);
    Keels_Drawing_PathAddPath(destPath, nullptr, matrix);
    Keels_Drawing_PathAddPath(destPath, path, nullptr);
    Keels_Drawing_PathAddPath(destPath, path, matrix);

    Keels_Drawing_PathAddPathWithMatrixAndMode(
        nullptr, path, matrix, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithMatrixAndMode(
        destPath, nullptr, matrix, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithMatrixAndMode(
        destPath, path, nullptr, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithMatrixAndMode(
        destPath, path, matrix, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));

    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_PathDestroy(destPath);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_MatrixDestroy(matrix);
}

void NativeDrawingPathTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();
    float dx = GetObject<float>();
    float dy = GetObject<float>();
    uint32_t pathAddMode = GetObject<uint32_t>();
    uint32_t pathDirection = GetObject<uint32_t>();

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Path* dstPath = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);

    Keels_Drawing_PathAddOval(
        nullptr, rect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddOval(
        path, nullptr, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddOval(path, rect, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));

    Keels_Drawing_PathAddPathWithMode(
        nullptr, path, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithMode(
        dstPath, nullptr, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithMode(
        dstPath, path, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));

    Keels_Drawing_PathAddPathWithOffsetAndMode(
        nullptr, path, dx, dy, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithOffsetAndMode(
        dstPath, nullptr, dx, dy, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));
    Keels_Drawing_PathAddPathWithOffsetAndMode(
        dstPath, path, dx, dy, static_cast<Keels_Drawing_PathAddMode>(pathAddMode % PATH_ADD_MODE_ENUM_SIZE));

    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_PathDestroy(dstPath);
    Keels_Drawing_RectDestroy(rect);
}

void NativeDrawingPathTest006(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t count = GetObject<uint32_t>() % MAX_ARRAY_SIZE + 1;
    bool isValue = GetObject<bool>();
    Keels_Drawing_Point2D* point = new Keels_Drawing_Point2D[count];
    for (size_t i = 0; i < count; i++) {
        point[i] = { GetObject<float>(), GetObject<float>() };
    }
    char* str = new char[count];
    for (size_t i = 0; i < count; i++) {
        str[i] = GetObject<char>();
    }
    str[count - 1] = '\0';
    float x = GetObject<float>();
    float y = GetObject<float>();
    float radius = GetObject<float>();
    uint32_t pathDirection = GetObject<uint32_t>();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();

    Keels_Drawing_PathAddPolygon(nullptr, point, count, isValue);
    Keels_Drawing_PathAddPolygon(path, nullptr, count, isValue);
    Keels_Drawing_PathAddPolygon(path, point, 0, isValue);
    Keels_Drawing_PathAddPolygon(path, point, count, isValue);
    if (point != nullptr) {
        delete[] point;
        point = nullptr;
    }

    Keels_Drawing_PathAddCircle(
        nullptr, x, y, radius, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddCircle(
        nullptr, x, y, 0, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));
    Keels_Drawing_PathAddCircle(
        path, x, y, radius, static_cast<Keels_Drawing_PathDirection>(pathDirection % PATH_DIRECTION_ENUM_SIZE));

    Keels_Drawing_PathBuildFromSvgString(nullptr, str);
    Keels_Drawing_PathBuildFromSvgString(path, nullptr);
    Keels_Drawing_PathBuildFromSvgString(path, str);
    if (str != nullptr) {
        delete[] str;
        str = nullptr;
    }
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathTest007(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float x = GetObject<float>();
    float y = GetObject<float>();
    bool isValue = GetObject<bool>();
    float scaleX = GetObject<float>();
    float skewX = GetObject<float>();
    float transX = GetObject<float>();
    float skewY = GetObject<float>();
    float scaleY = GetObject<float>();
    float transY = GetObject<float>();
    float persp0 = GetObject<float>();
    float persp1 = GetObject<float>();
    float persp2 = GetObject<float>();
    uint32_t pathFillType = GetObject<uint32_t>();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathContains(nullptr, x, y);
    Keels_Drawing_PathContains(path, x, y);

    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, scaleX, skewX, transX, skewY, scaleY, transY, persp0, persp1, persp2);
    Keels_Drawing_PathTransform(nullptr, matrix);
    Keels_Drawing_PathTransform(path, nullptr);
    Keels_Drawing_PathTransform(path, matrix);

    Keels_Drawing_Path* dstPath = Keels_Drawing_PathCreate();
    Keels_Drawing_PathTransformWithPerspectiveClip(nullptr, matrix, dstPath, isValue);
    Keels_Drawing_PathTransformWithPerspectiveClip(path, nullptr, dstPath, isValue);
    Keels_Drawing_PathTransformWithPerspectiveClip(path, matrix, dstPath, isValue);

    Keels_Drawing_PathSetFillType(nullptr, static_cast<Keels_Drawing_PathFillType>(pathFillType % PATH_FILL_TYPE_ENUM_SIZE));
    Keels_Drawing_PathSetFillType(path, static_cast<Keels_Drawing_PathFillType>(pathFillType));
    Keels_Drawing_PathSetFillType(path, static_cast<Keels_Drawing_PathFillType>(pathFillType % PATH_FILL_TYPE_ENUM_SIZE));

    Keels_Drawing_PathGetLength(nullptr, GetObject<bool>());
    Keels_Drawing_PathGetLength(path, GetObject<bool>());
    Keels_Drawing_PathClose(nullptr);
    Keels_Drawing_PathClose(path);

    Keels_Drawing_PathOffset(nullptr, dstPath, GetObject<float>(), GetObject<float>());
    Keels_Drawing_PathOffset(path, dstPath, GetObject<float>(), GetObject<float>());

    Keels_Drawing_PathReset(nullptr);
    Keels_Drawing_PathReset(path);

    Keels_Drawing_PathDestroy(dstPath);
    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_MatrixDestroy(matrix);
}

void NativeDrawingPathTest008(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    float left = GetObject<float>();
    float top = GetObject<float>();
    float right = GetObject<float>();
    float bottom = GetObject<float>();

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(left, top, right, bottom);
    Keels_Drawing_PathGetBounds(nullptr, rect);
    Keels_Drawing_PathGetBounds(path, nullptr);
    Keels_Drawing_PathGetBounds(path, rect);

    Keels_Drawing_PathIsClosed(nullptr, GetObject<bool>());
    Keels_Drawing_PathIsClosed(path, GetObject<bool>());

    Keels_Drawing_Path* pathGetPosition = Keels_Drawing_PathCreate();
    Keels_Drawing_Point2D tangent;
    Keels_Drawing_Point2D position;
    Keels_Drawing_PathGetPositionTangent(nullptr, GetObject<bool>(), GetObject<float>(), &position, &tangent);
    Keels_Drawing_PathGetPositionTangent(pathGetPosition, GetObject<bool>(), GetObject<float>(), &position, &tangent);
    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_PathDestroy(pathGetPosition);
    Keels_Drawing_RectDestroy(rect);
}

void NativeDrawingPathTest009(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;
    uint32_t pathOpMode = GetObject<uint32_t>();
    uint32_t pathMatrixFlags = GetObject<uint32_t>();
    float scaleX = GetObject<float>();
    float skewX = GetObject<float>();
    float transX = GetObject<float>();
    float skewY = GetObject<float>();
    float scaleY = GetObject<float>();
    float transY = GetObject<float>();
    float persp0 = GetObject<float>();
    float persp1 = GetObject<float>();
    float persp2 = GetObject<float>();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Path* srcPath = Keels_Drawing_PathCreate();

    Keels_Drawing_PathOp(nullptr, srcPath, static_cast<Keels_Drawing_PathOpMode>(pathOpMode % PATH_OP_MODE_ENUM_SIZE));
    Keels_Drawing_PathOp(path, srcPath, static_cast<Keels_Drawing_PathOpMode>(pathOpMode % PATH_OP_MODE_ENUM_SIZE));

    Keels_Drawing_Path* pathGetMatrix = Keels_Drawing_PathCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, scaleX, skewX, transX, skewY, scaleY, transY, persp0, persp1, persp2);

    Keels_Drawing_PathGetMatrix(nullptr, GetObject<bool>(), GetObject<float>(), matrix,
        static_cast<Keels_Drawing_PathMeasureMatrixFlags>(pathMatrixFlags % PATH_MATRIX_FLAGS_ENUM_SIZE));
    Keels_Drawing_PathGetMatrix(pathGetMatrix, GetObject<bool>(), GetObject<float>(), matrix,
        static_cast<Keels_Drawing_PathMeasureMatrixFlags>(pathMatrixFlags % PATH_MATRIX_FLAGS_ENUM_SIZE));

    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_PathDestroy(srcPath);
    Keels_Drawing_PathDestroy(pathGetMatrix);
    Keels_Drawing_MatrixDestroy(matrix);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeDrawingPathTest001(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest002(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest003(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest004(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest005(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest006(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest007(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest008(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathTest009(data, size);
    return 0;
}
