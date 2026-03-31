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

#ifndef KEELS_C_INCLUDE_DRAWING_PATH_H
#define KEELS_C_INCLUDE_DRAWING_PATH_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 8
 * @version 1.0
 */

/**
 * @file drawing_path.h
 *
 * @brief Declares functions related to the <b>path</b> object in the drawing module.
 *
 * @since 8
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Direction for adding closed contours.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** clockwise direction for adding closed contours */
    KEELS_PATH_DIRECTION_CW,
    /** counter-clockwise direction for adding closed contours */
    KEELS_PATH_DIRECTION_CCW,
} Keels_Drawing_PathDirection;

/**
 * @brief FillType of path.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** Specifies that "inside" is computed by a non-zero sum of signed edge crossings */
    KEELS_PATH_FILL_TYPE_WINDING,
    /** Specifies that "inside" is computed by an odd number of edge crossings */
    KEELS_PATH_FILL_TYPE_EVEN_ODD,
    /** Same as Winding, but draws outside of the path, rather than inside */
    KEELS_PATH_FILL_TYPE_INVERSE_WINDING,
    /** Same as EvenOdd, but draws outside of the path, rather than inside */
    KEELS_PATH_FILL_TYPE_INVERSE_EVEN_ODD,
} Keels_Drawing_PathFillType;

/**
 * @brief Add mode of path.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** Appended to destination unaltered */
    KEELS_PATH_ADD_MODE_APPEND,
    /** Add line if prior contour is not closed */
    KEELS_PATH_ADD_MODE_EXTEND,
} Keels_Drawing_PathAddMode;

/**
 * @brief Operations when two paths object are combined.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * Difference operation.
     */
    KEELS_PATH_OP_MODE_DIFFERENCE,
    /**
     * Intersect operation.
     */
    KEELS_PATH_OP_MODE_INTERSECT,
    /**
     * Union operation.
     */
    KEELS_PATH_OP_MODE_UNION,
    /**
     * Xor operation.
     */
    KEELS_PATH_OP_MODE_XOR,
    /**
     * Reverse difference operation.
     */
    KEELS_PATH_OP_MODE_REVERSE_DIFFERENCE,
} Keels_Drawing_PathOpMode;

/**
 * @brief Enumerates the matrix information corresponding to the path measurements.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * Gets position.
     */
    KEELS_GET_POSITION_MATRIX,
    /**
     * Gets tangent.
     */
    KEELS_GET_TANGENT_MATRIX,
    /**
     * Gets both position and tangent.
     */
    KEELS_GET_POSITION_AND_TANGENT_MATRIX,
} Keels_Drawing_PathMeasureMatrixFlags;

/**
 * @brief Creates an <b>Keels_Drawing_Path</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_Path</b> object created.
 * @since 8
 * @version 1.0
 */
Keels_Drawing_Path* Keels_Drawing_PathCreate(void);

/**
 * @brief Creates an <b>Keels_Drawing_Path</b> copy object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_Path</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_Path* Keels_Drawing_PathCopy(Keels_Drawing_Path*);

/**
 * @brief Destroys an <b>Keels_Drawing_Path</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathDestroy(Keels_Drawing_Path*);

/**
 * @brief Sets the start point of a path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x coordinate of the start point.
 * @param y Indicates the y coordinate of the start point.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathMoveTo(Keels_Drawing_Path*, float x, float y);

/**
 * @brief Draws a line segment from the last point of a path to the target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x coordinate of the target point.
 * @param y Indicates the y coordinate of the target point.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathLineTo(Keels_Drawing_Path*, float x, float y);

/**
 * @brief Draws an arc to a path.
 *
 * This is done by using angle arc mode. In this mode, a rectangle that encloses an ellipse is specified first,
 * and then a start angle and a sweep angle are specified.
 * The arc is a portion of the ellipse defined by the start angle and the sweep angle.
 * By default, a line segment from the last point of the path to the start point of the arc is also added.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x1 Indicates the x coordinate of the upper left corner of the rectangle.
 * @param y1 Indicates the y coordinate of the upper left corner of the rectangle.
 * @param x2 Indicates the x coordinate of the lower right corner of the rectangle.
 * @param y2 Indicates the y coordinate of the lower right corner of the rectangle.
 * @param startDeg Indicates the start angle, in degrees.
 * @param sweepDeg Indicates the angle to sweep, in degrees.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathArcTo(Keels_Drawing_Path*, float x1, float y1, float x2, float y2, float startDeg, float sweepDeg);

/**
 * @brief Draws a quadratic Bezier curve from the last point of a path to the target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX Indicates the x coordinate of the control point.
 * @param ctrlY Indicates the y coordinate of the control point.
 * @param endX Indicates the x coordinate of the target point.
 * @param endY Indicates the y coordinate of the target point.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathQuadTo(Keels_Drawing_Path*, float ctrlX, float ctrlY, float endX, float endY);

/**
 * @brief Draws a conic from the last point of a path to the target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX Indicates the x coordinate of the control point.
 * @param ctrlY Indicates the y coordinate of the control point.
 * @param endX Indicates the x coordinate of the target point.
 * @param endY Indicates the y coordinate of the target point.
 * @param weight Indicates the weight of added conic.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathConicTo(Keels_Drawing_Path*, float ctrlX, float ctrlY, float endX, float endY, float weight);

/**
 * @brief Draws a cubic Bezier curve from the last point of a path to the target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX1 Indicates the x coordinate of the first control point.
 * @param ctrlY1 Indicates the y coordinate of the first control point.
 * @param ctrlX2 Indicates the x coordinate of the second control point.
 * @param ctrlY2 Indicates the y coordinate of the second control point.
 * @param endX Indicates the x coordinate of the target point.
 * @param endY Indicates the y coordinate of the target point.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathCubicTo(
    Keels_Drawing_Path*, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY);

/**
 * @brief Sets the relative starting point of a path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x coordinate of the relative starting point.
 * @param y Indicates the y coordinate of the relative starting point.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathRMoveTo(Keels_Drawing_Path*, float x, float y);

/**
 * @brief Draws a line segment from the last point of a path to the relative target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x coordinate of the relative target point.
 * @param y Indicates the y coordinate of the relative target point.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathRLineTo(Keels_Drawing_Path*, float x, float y);

/**
 * @brief Draws a quadratic bezier curve from the last point of a path to the relative target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX Indicates the x coordinate of the relative control point.
 * @param ctrlY Indicates the y coordinate of the relative control point.
 * @param endX Indicates the x coordinate of the relative target point.
 * @param endY Indicates the y coordinate of the relative target point.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathRQuadTo(Keels_Drawing_Path*, float ctrlX, float ctrlY, float endX, float endY);

/**
 * @brief Draws a conic from the last point of a path to the relative target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX Indicates the x coordinate of the relative control point.
 * @param ctrlY Indicates the y coordinate of the relative control point.
 * @param endX Indicates the x coordinate of the relative target point.
 * @param endY Indicates the y coordinate of the relative target point.
 * @param weight Indicates the weight of added conic.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathRConicTo(Keels_Drawing_Path*, float ctrlX, float ctrlY, float endX, float endY, float weight);

/**
 * @brief Draws a cubic bezier curve from the last point of a path to the relative target point.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param ctrlX1 Indicates the x coordinate of the first relative control point.
 * @param ctrlY1 Indicates the y coordinate of the first relative control point.
 * @param ctrlX2 Indicates the x coordinate of the second relative control point.
 * @param ctrlY2 Indicates the y coordinate of the second relative control point.
 * @param endX Indicates the x coordinate of the relative target point.
 * @param endY Indicates the y coordinate of the relative target point.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathRCubicTo(
    Keels_Drawing_Path*, float ctrlX1, float ctrlY1, float ctrlX2, float ctrlY2, float endX, float endY);

/**
 * @brief Adds a new contour to the path, defined by the rect, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param left Indicates the left coordinate of the upper left corner of the rectangle.
 * @param top Indicates the top coordinate of the upper top corner of the rectangle.
 * @param right Indicates the right coordinate of the lower right corner of the rectangle.
 * @param bottom Indicates the bottom coordinate of the lower bottom corner of the rectangle.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddRect(
    Keels_Drawing_Path*, float left, float top, float right, float bottom, Keels_Drawing_PathDirection);

/**
 * @brief Adds a new contour to the path, defined by the rect, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @param start Indicates initial corner of rect to add.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddRectWithInitialCorner(
    Keels_Drawing_Path*, const Keels_Drawing_Rect*, Keels_Drawing_PathDirection, uint32_t start);

/**
 * @brief Adds a new contour to the path, defined by the round rect, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_RoundRect Indicates the pointer to an <b>Keels_Drawing_RoundRect</b> object.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddRoundRect(Keels_Drawing_Path*, const Keels_Drawing_RoundRect* roundRect, Keels_Drawing_PathDirection);

/**
 * @brief Adds a oval to the path, defined by the rect, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @param start Index of initial point of ellipse.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddOvalWithInitialPoint(
    Keels_Drawing_Path*, const Keels_Drawing_Rect*, uint32_t start, Keels_Drawing_PathDirection);

/**
 * @brief Appends arc to path, as the start of new contour.Arc added is part of ellipse bounded by oval,
 * from startAngle through sweepAngle. Both startAngle and sweepAngle are measured in degrees, where zero degrees
 * is aligned with the positive x-axis, and positive sweeps extends arc clockwise.If sweepAngle <= -360, or
 * sweepAngle >= 360; and startAngle modulo 90 is nearly zero, append oval instead of arc. Otherwise, sweepAngle
 * values are treated modulo 360, and arc may or may not draw depending on numeric rounding.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @param startAngle Indicates the starting angle of arc in degrees.
 * @param sweepAngle Indicates the sweep, in degrees. Positive is clockwise.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddArc(Keels_Drawing_Path*, const Keels_Drawing_Rect*, float startAngle, float sweepAngle);

/**
 * @brief Appends src path to path, transformed by matrix. Transformed curves may have different verbs,
 * point, and conic weights.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param src Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Matrix Indicates the length of the <b>Keels_Drawing_Matrix</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddPath(Keels_Drawing_Path*, const Keels_Drawing_Path* src, const Keels_Drawing_Matrix*);

/**
 * @brief Appends src path to path, transformed by matrix and mode. Transformed curves may have different verbs,
 * point, and conic weights.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param src Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Matrix Indicates the length of the <b>Keels_Drawing_Matrix</b> object.
 * @param Keels_Drawing_PathAddMode Indicates the add path's add mode.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddPathWithMatrixAndMode(
    Keels_Drawing_Path* path, const Keels_Drawing_Path* src, const Keels_Drawing_Matrix*, Keels_Drawing_PathAddMode);

/**
 * @brief Appends src path to path, transformed by mode. Transformed curves may have different verbs,
 * point, and conic weights.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param src Indicates the pointer to an <b>Keels_Drawing_Path</b> object, which is Appends src path to path.
 * @param Keels_Drawing_PathAddMode Indicates the add path's add mode.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddPathWithMode(Keels_Drawing_Path* path, const Keels_Drawing_Path* src, Keels_Drawing_PathAddMode);

/**
 * @brief Appends src path to path, transformed by offset and mode. Transformed curves may have different verbs,
 * point, and conic weights.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param src Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param dx Indicates offset added to src path x-axis coordinates.
 * @param dy Indicates offset added to src path y-axis coordinates.
 * @param Keels_Drawing_PathAddMode Indicates the add path's add mode.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddPathWithOffsetAndMode(
    Keels_Drawing_Path* path, const Keels_Drawing_Path* src, float dx, float dy, Keels_Drawing_PathAddMode);

/**
 * @brief Adds a oval to the path, defined by the rect, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddOval(Keels_Drawing_Path*, const Keels_Drawing_Rect*, Keels_Drawing_PathDirection);

/**
 * @brief Adds contour created from point array, adding (count - 1) line segments.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param points Indicates the point array.
 * @param count Indicates the size of point array.
 * @param isClosed Indicates Whether to add lines that connect the end and start.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddPolygon(Keels_Drawing_Path* path, const Keels_Drawing_Point2D* points, uint32_t count, bool isClosed);

/**
 * @brief  Adds a circle to the path, and wound in the specified direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x coordinate of the center of the circle.
 * @param y Indicates the y coordinate of the center of the circle.
 * @param radius Indicates the radius of the circle.
 * @param Keels_Drawing_PathDirection Indicates the path direction.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathAddCircle(Keels_Drawing_Path* path, float x, float y, float radius, Keels_Drawing_PathDirection);

/**
 * @brief Parses the svg path from the string.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param str Indicates the string of the SVG path.
 * @return Returns true if build path is successful, returns false otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathBuildFromSvgString(Keels_Drawing_Path* path, const char* str);

/**
 * @brief Return the status that point (x, y) is contained by path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param x Indicates the x-axis value of containment test.
 * @param y Indicates the y-axis value of containment test.
 * @return Returns true if the point (x, y) is contained by path.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathContains(Keels_Drawing_Path*, float x, float y);

/**
 * @brief Transforms verb array, point array, and weight by matrix. transform may change verbs
 * and increase their number. path is replaced by transformed data.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Matrix Indicates the pointer to an <b>Keels_Drawing_Matrix</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathTransform(Keels_Drawing_Path*, const Keels_Drawing_Matrix*);

/**
 * @brief Transforms verb array, point array, and weight by matrix.
 * Transform may change verbs and increase their number.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param src Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Matrix Indicates the pointer to an <b>Keels_Drawing_Matrix</b> object.
 * @param dst Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param applyPerspectiveClip Indicates whether to apply perspective clip.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathTransformWithPerspectiveClip(
    Keels_Drawing_Path* src, const Keels_Drawing_Matrix*, Keels_Drawing_Path* dst, bool applyPerspectiveClip);

/**
 * @brief Sets FillType, the rule used to fill path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_PathFillType Indicates the add path's fill type.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathSetFillType(Keels_Drawing_Path*, Keels_Drawing_PathFillType);

/**
 * @brief Gets the length of the current path object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param forceClosed Indicates whether free to modify/delete the path after this call.
 * @return Returns the length of the current path object.
 * @since 12
 * @version 1.0
 */
float Keels_Drawing_PathGetLength(Keels_Drawing_Path*, bool forceClosed);

/**
 * @brief Gets the smallest bounding box that contains the path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathGetBounds(Keels_Drawing_Path*, Keels_Drawing_Rect*);

/**
 * @brief Closes a path. A line segment from the start point to the last point of the path is added.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathClose(Keels_Drawing_Path*);

/**
 * @brief Offset path replaces dst.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param dst Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param dx Indicates offset added to dst path x-axis coordinates.
 * @param dy Indicates offset added to dst path y-axis coordinates.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PathOffset(Keels_Drawing_Path* path, Keels_Drawing_Path* dst, float dx, float dy);

/**
 * @brief Resets path data.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_PathReset(Keels_Drawing_Path*);

/**
 * @brief Determines whether the path current contour is closed.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param forceClosed Whether to close the Path.
 * @return Returns <b>true</b> if the path current contour is closed; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathIsClosed(Keels_Drawing_Path* path, bool forceClosed);

/**
 * @brief Gets the position and tangent of the distance from the starting position of the Path.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param forceClosed Whether to close the Path.
 * @param distance The distance from the start of the Path.
 * @param position Sets to the position of distance from the starting position of the Path.
 * @param tangent Sets to the tangent of distance from the starting position of the Path.
 * @return Returns <b>true</b> if succeeded; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathGetPositionTangent(
    Keels_Drawing_Path* path, bool forceClosed, float distance, Keels_Drawing_Point2D* position, Keels_Drawing_Point2D* tangent);

/**
 * @brief Combines two paths.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param srcPath Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param op Indicates the operation to apply to combine.
 * @return Returns <b>true</b> if constructed path is not empty; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathOp(Keels_Drawing_Path* path, const Keels_Drawing_Path* srcPath, Keels_Drawing_PathOpMode op);

/**
 * @brief Computes the corresponding matrix at the specified distance.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param forceClosed Whether to close the Path.
 * @param distance The distance from the start of the Path.
 * @param matrix Indicates the pointer to an <b>Keels_Drawing_Matrix</b> object.
 * @param flag Indicates what should be returned in the matrix.
 * @return Returns <b>false</b> if path is nullptr or zero-length;
 *         returns <b>true</b> if path is not nullptr and not zero-length.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_PathGetMatrix(Keels_Drawing_Path* path, bool forceClosed, float distance, Keels_Drawing_Matrix* matrix,
    Keels_Drawing_PathMeasureMatrixFlags flag);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
