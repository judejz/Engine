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

#include "matrix_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

#include "common/log_common.h"

void MatrixReset::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddRect(path, 0, 0, 100, 100, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW); // 100 矩形宽高
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, 50, 0, 0, 0, 50, 0, 0, 0, 50); // 50 matrix值

    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixReset(matrix);
    }
    Keels_Drawing_PathTransform(path, matrix);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_PathDestroy(path);
}

void MatrixConcat::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Matrix* matrix_a = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* matrix_b = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* total = Keels_Drawing_MatrixCreate();
    Keels_Drawing_PathAddRect(path, 0, 0, 100, 100, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW); // 100 宽高
    Keels_Drawing_MatrixSetMatrix(matrix_a, 50, 0, 0, 0, 50, 0, 0, 0, 50);                        // 50 matrix值
    Keels_Drawing_MatrixSetMatrix(matrix_b, 60, 0, 0, 0, 60, 0, 0, 0, 60);                        // 60 matrix值

    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixConcat(total, matrix_a, matrix_b);
    }
    Keels_Drawing_PathTransform(path, total);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_MatrixDestroy(total);
    Keels_Drawing_MatrixDestroy(matrix_a);
    Keels_Drawing_MatrixDestroy(matrix_b);
    Keels_Drawing_PathDestroy(path);
}

void MatrixInvert::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* inverse = Keels_Drawing_MatrixCreate();
    Keels_Drawing_PathAddRect(path, 0, 0, 100, 100, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW); // 100 宽高
    Keels_Drawing_MatrixSetMatrix(matrix, 50, 0, 0, 0, 50, 0, 0, 0, 50);                          // 50 matrix值

    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixInvert(matrix, inverse);
    }
    Keels_Drawing_PathTransform(path, inverse);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_MatrixDestroy(inverse);
    Keels_Drawing_PathDestroy(path);
}

void MatrixSetPolyToPoly::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    int count = 4;
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathAddRect(path, 0, 0, 100, 100, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW); // 100 宽高
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Point2D src[] = { { 0, 0 }, { 100, 0 }, { 0, 100 }, { 100, 100 } };     // 0, 100 坐标值
    Keels_Drawing_Point2D dst[] = { { 20, 20 }, { 20, 200 }, { 200, 20 }, { 200, 200 } }; // 20, 200 坐标值
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixSetPolyToPoly(matrix, src, dst, count);
    }
    Keels_Drawing_PathTransform(path, matrix);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_PathDestroy(path);
}
void MatrixPreRotate::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 性能测试:10000次4ms
    Keels_Drawing_Matrix* pMatrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, 2, -1, 2, 5, -4, 5, 8, -7, 8); // 2, -1, 2, 5, -4, 5, 8, -7, 8矩阵参数
    // 将矩阵设置为矩阵左乘围绕轴心点旋转一定角度的单位矩阵后得到的矩阵
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixSetMatrix(pMatrix, 1, 2, 3, 4, 5, 6, 7, 8, 9); // 1, 2, 3, 4, 5, 6, 7, 8, 9 矩阵参数
        Keels_Drawing_MatrixPreRotate(pMatrix, 90, 1, 0);                  // 90, 1矩阵角度和坐标
    };
    // 观察pMatrix转换后与matrix是否一样.来判断Keels_Drawing_MatrixPreRotate接口是否调用成功
    bool result = false;
    result = Keels_Drawing_MatrixIsEqual(pMatrix, matrix);
    if (result == true) {
        DRAWING_LOGI("The Keels_Drawing_MatrixPreRotate interface returns a value of true,result=%{public}s",
            result ? "true" : "false");
        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
        Keels_Drawing_CanvasDrawRect(canvas, rect);
        Keels_Drawing_RectDestroy(rect);
    } else {
        DRAWING_LOGI("The Keels_Drawing_MatrixPreRotate interface returns a value of failed,result=%{public}s",
            result ? "true" : "false");
    }
    // 释放
    Keels_Drawing_MatrixDestroy(pMatrix);
    Keels_Drawing_MatrixDestroy(matrix);
}

void MatrixPostScale::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 性能测试:10000次27ms
    Keels_Drawing_Matrix* pMatrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, -37, -11, -3, -99, -23, -23, 3, 1, 1); // -37, -11, -3, -99, -23, 3, 1矩阵参数
    // 将矩阵设置为矩阵右乘围绕轴心点按一定缩放因子缩放后的单位矩阵后得到的矩阵
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixSetMatrix(pMatrix, 2, 1, 3, 1, 2, 2, 3, 1, 1); // 2, 1, 3, 1, 2, 2, 3, 1矩阵参数
        Keels_Drawing_MatrixPostScale(pMatrix, 4, 6, 5, 7);                // 4, 6, 5, 7缩放比例因子和坐标
    };
    // 观察pMatrix转换后与matrix是否一样.来判断Keels_Drawing_MatrixPostScale接口是否调用成功
    bool result = false;
    result = Keels_Drawing_MatrixIsEqual(pMatrix, matrix);
    if (result == true) {
        DRAWING_LOGI("The Keels_Drawing_MatrixPostScale interface returns a value of true,result=%{public}s",
            result ? "true" : "false");
        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
        Keels_Drawing_CanvasDrawRect(canvas, rect);
        Keels_Drawing_RectDestroy(rect);
    } else {
        DRAWING_LOGI("The Keels_Drawing_MatrixPostScale interface returns a value of failed,result=%{public}s",
            result ? "true" : "false");
    }
    // 释放
    Keels_Drawing_MatrixDestroy(pMatrix);
    Keels_Drawing_MatrixDestroy(matrix);
}

void MatrixPostTranslate::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 性能测试:10000次2ms
    Keels_Drawing_Matrix* pMatrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_MatrixSetMatrix(matrix, 8, 3, 5, 13, 6, 6, 3, 1, 1); // 8, 3, 5, 13, 6, 6, 3, 1矩阵参数
    // 将矩阵设置为矩阵右乘平移一定距离后的单位矩阵后得到的矩阵.
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_MatrixSetMatrix(pMatrix, 2, 1, 3, 1, 2, 2, 3, 1, 1); // 2, 1, 3, 1, 2, 2, 3, 1矩阵参数
        Keels_Drawing_MatrixPostTranslate(pMatrix, 2, 4);                  // 2, 4平移距离
    }
    // 观察pMatrix转换后与matrix是否一样.来判断Keels_Drawing_MatrixPostTranslate接口是否调用成功
    bool result = false;
    result = Keels_Drawing_MatrixIsEqual(pMatrix, matrix);
    if (result == true) {
        DRAWING_LOGI("The Keels_Drawing_MatrixPostTranslate interface returns a value of true,result=%{public}s",
            result ? "true" : "false");
        Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
        Keels_Drawing_CanvasDrawRect(canvas, rect);
        Keels_Drawing_RectDestroy(rect);
    } else {
        DRAWING_LOGI("The Keels_Drawing_MatrixPostTranslate interface returns a value of failed,result=%{public}s",
            result ? "true" : "false");
    }
    // 释放
    Keels_Drawing_MatrixDestroy(pMatrix);
    Keels_Drawing_MatrixDestroy(matrix);
}

void MatrixIsEqual::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Matrix* matrix1 = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Matrix* matrix2 = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    bool matrixIsEqual = false;
    for (int i = 0; i < testCount_; i++) {
        matrixIsEqual = Keels_Drawing_MatrixIsEqual(matrix1, matrix2);
    }
    if (matrixIsEqual) {
        Keels_Drawing_CanvasDrawRect(canvas, rect);
    }
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_MatrixDestroy(matrix1);
    Keels_Drawing_MatrixDestroy(matrix2);
}