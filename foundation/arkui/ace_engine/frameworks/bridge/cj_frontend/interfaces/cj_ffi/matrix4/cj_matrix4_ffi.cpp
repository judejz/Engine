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

#include "bridge/cj_frontend/interfaces/cj_ffi/matrix4/cj_matrix4_ffi.h"

#include <algorithm>
#include <vector>

#include "base/utils/utils.h"
#include "utils/matrix.h"

namespace Keels::Matrix4 {

NativeMatrix::NativeMatrix() : FFIData()
{
    LOGI("Native NativeMatrix constructed");
}
} // namespace Keels::Matrix4

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Matrix4;
using namespace Keels::Ace::Framework;

namespace {
Keels::Ace::Matrix4 SetMatrix4PolyToPoly(
    const Keels::Ace::Matrix4& matrix, const VectorPoints& srcPoints, const VectorPoints& dstPoints)
{
    auto matrix3d = Keels::Rosen::Drawing::Matrix();
    /**
     * Mapping between a 2D 3x3 homogeneous matrix and Matrix4:
     * [a b c]    [a b 0 c]
     * [d e f] -> [d e 0 f]
     * [g h i]    [0 0 1 0]
     *            [g h 0 i]
     * This function extracts the 2D part from Matrix4, applies SetPolyToPoly,
     * and maps the result back to Matrix4.
     */
    matrix3d.SetMatrix(matrix.Get(0, 0), matrix.Get(1, 0), matrix.Get(3, 0), matrix.Get(0, 1), matrix.Get(1, 1),
        matrix.Get(3, 1), matrix.Get(0, 3), matrix.Get(1, 3), matrix.Get(3, 3));

    size_t arrayLength = srcPoints.size();
    std::vector<Keels::Rosen::Drawing::Point> src(arrayLength);
    std::vector<Keels::Rosen::Drawing::Point> dst(arrayLength);
    for (size_t i = 0; i < arrayLength; i++) {
        const auto& srcPoint = srcPoints[i];
        const auto& dstPoint = dstPoints[i];
        src[i] = Keels::Rosen::Drawing::Point(srcPoint.GetX(), srcPoint.GetY());
        dst[i] = Keels::Rosen::Drawing::Point(dstPoint.GetX(), dstPoint.GetY());
    }

    matrix3d.SetPolyToPoly(src.data(), dst.data(), arrayLength);
    return Keels::Ace::Matrix4(matrix3d.Get(0), matrix3d.Get(1), 0, matrix3d.Get(2), matrix3d.Get(3),
        matrix3d.Get(4), 0, matrix3d.Get(5), 0, 0, 1, 0, matrix3d.Get(6), matrix3d.Get(7), 0, matrix3d.Get(8));
}
} // namespace

extern "C" {
int64_t FfiOHOSMatrix4Init(VectorFloat32Ptr array)
{
    auto nativeMatrix = FFIData::Create<NativeMatrix>();
    Matrix4 matrix = Matrix4::CreateIdentity();

    const auto& vector = *reinterpret_cast<std::vector<float>*>(array);
    if (vector.size() != Matrix4::DIMENSION * Matrix4::DIMENSION) {
        LOGE("FfiOHOSMatrix4Init: invalid size of matrix4 array");
        nativeMatrix->SetMatrix4(std::move(matrix));
        return nativeMatrix->GetID();
    }
    for (int32_t i = 0; i < Matrix4::DIMENSION; i++) {
        for (int32_t j = 0; j < Matrix4::DIMENSION; j++) {
            size_t index = static_cast<size_t>(i * Matrix4::DIMENSION + j);
            if (index < vector.size()) {
                matrix.Set(j, i, vector[index]);
            }
        }
    }

    nativeMatrix->SetMatrix4(std::move(matrix));
    return nativeMatrix->GetID();
}

int64_t FfiOHOSMatrix4Identity()
{
    auto nativeMatrix = FFIData::Create<NativeMatrix>();
    nativeMatrix->SetMatrix4(Matrix4::CreateIdentity());
    return nativeMatrix->GetID();
}

int64_t FfiOHOSMatrix4Copy(int64_t id)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto copyMatrix = nativeMatrix->GetMatrix4();
        auto result = FFIData::Create<NativeMatrix>();
        result->SetMatrix4(std::move(copyMatrix));
        return result->GetID();
    } else {
        LOGE("FfiOHOSMatrix4Copy: invalid id of Matrix");
        return FFI_ERROR_CODE;
    }
}

void FfiOHOSMatrix4Invert(int64_t id)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto invertMatrix = Matrix4::Invert(nativeMatrix->GetMatrix4());
        nativeMatrix->SetMatrix4(std::move(invertMatrix));
    } else {
        LOGE("FfiOHOSMatrix4Invert: invalid id of Matrix");
    }
}

void FfiOHOSMatrix4Combine(int64_t origin, int64_t target)
{
    auto nativeMatrixOrigin = FFIData::GetData<NativeMatrix>(origin);
    auto nativeMatrixTarget = FFIData::GetData<NativeMatrix>(target);
    if (nativeMatrixOrigin == nullptr) {
        LOGE("FfiOHOSMatrix4Combine: invalid id of MatrixResult");
        return;
    }
    if (nativeMatrixTarget == nullptr) {
        LOGE("FfiOHOSMatrix4Combine: invalid id of MatrixTarge");
        return;
    }
    Matrix4 originMatrix4 = nativeMatrixOrigin->GetMatrix4();
    auto result = originMatrix4 * nativeMatrixTarget->GetMatrix4();
    nativeMatrixOrigin->SetMatrix4(std::move(result));
}

void FfiOHOSMatrix4Translate(int64_t id, float x, float y, float z)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto result = Matrix4::CreateTranslate(x, y, z) * nativeMatrix->GetMatrix4();
        nativeMatrix->SetMatrix4(std::move(result));
    } else {
        LOGE("FfiOHOSMatrix4Translate: invalid id of Matrix4");
    }
}

void FfiOHOSMatrix4Scale(int64_t id, FfiScaleParams params)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto scaleMatrix = Matrix4::CreateScale(params.x, params.y, params.z);
        if (!NearZero(params.centerX) || !NearZero(params.centerY)) {
            auto translate1 = Matrix4::CreateTranslate(params.centerX, params.centerY, 0.0);
            auto translate2 = Matrix4::CreateTranslate(-params.centerX, -params.centerY, 0.0);
            scaleMatrix = scaleMatrix * translate2;
            scaleMatrix = translate1 * scaleMatrix;
        }
        auto result = scaleMatrix * nativeMatrix->GetMatrix4();
        nativeMatrix->SetMatrix4(std::move(result));
    } else {
        LOGE("FfiOHOSMatrix4Scale: invalid id of Matrix4");
    }
}

void FfiOHOSMatrix4Rotate(int64_t id, FfiRotateParams params)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto rotateMatrix = Matrix4::CreateRotate(params.angle, params.x, params.y, params.z);
        if (!NearZero(params.centerX) || !NearZero(params.centerY)) {
            auto translate1 = Matrix4::CreateTranslate(params.centerX, params.centerY, 0.0);
            auto translate2 = Matrix4::CreateTranslate(-params.centerX, -params.centerY, 0.0);
            rotateMatrix = rotateMatrix * translate2;
            rotateMatrix = translate1 * rotateMatrix;
        }
        auto result = rotateMatrix * nativeMatrix->GetMatrix4();
        nativeMatrix->SetMatrix4(std::move(result));
    } else {
        LOGE("FfiOHOSMatrix4Scale: invalid id of Matrix4");
    }
}

FfiPoint FfiOHOSMatrix4TransformPoint(int64_t id, FfiPoint ffiPoint)
{
    FfiPoint result = { 0.0, 0.0 };
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto matrix = nativeMatrix->GetMatrix4();
        Point point { ffiPoint.x, ffiPoint.y };
        Point target = matrix * point;
        result.x = target.GetX();
        result.y = target.GetY();
        return result;
    } else {
        LOGE("FfiOHOSMatrix4TransformPoint: invalid id of Matrix4");
        return result;
    }
}
 
void FfiOHOSMatrix4Skew(int64_t id, float x, float y)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix != nullptr) {
        auto result = Matrix4::CreateFactorSkew(x, y) * nativeMatrix->GetMatrix4();
        nativeMatrix->SetMatrix4(std::move(result));
    } else {
        LOGE("FfiOHOSMatrix4Skew: invalid id of Matrix4");
    }
}

void FfiOHOSMatrix4SetPolyToPoly(int64_t id, FfiPolyToPolyOptions option)
{
    auto nativeMatrix = FFIData::GetData<NativeMatrix>(id);
    if (nativeMatrix == nullptr) {
        LOGE("FfiOHOSMatrix4SetPolyToPoly: invalid id of Matrix4");
        return;
    }
    if (option.srcX == nullptr || option.srcY == nullptr || option.dstX == nullptr || option.dstY == nullptr) {
        LOGE("FfiOHOSMatrix4SetPolyToPoly: null source or target points");
        return;
    }

    const auto& srcX = *reinterpret_cast<std::vector<int32_t>*>(option.srcX);
    const auto& srcY = *reinterpret_cast<std::vector<int32_t>*>(option.srcY);
    const auto& dstX = *reinterpret_cast<std::vector<int32_t>*>(option.dstX);
    const auto& dstY = *reinterpret_cast<std::vector<int32_t>*>(option.dstY);
    int32_t srcIndex = std::max(option.srcIndex, 0);
    int32_t dstIndex = std::max(option.dstIndex, 0);
    int32_t pointCount = std::clamp(option.pointCount, 0, 4);
    if (pointCount <= 0) {
        return;
    }

    auto srcNeed = static_cast<size_t>(srcIndex + pointCount);
    auto dstNeed = static_cast<size_t>(dstIndex + pointCount);
    if (srcX.size() < srcNeed || srcY.size() < srcNeed || dstX.size() < dstNeed || dstY.size() < dstNeed) {
        LOGE("FfiOHOSMatrix4SetPolyToPoly: invalid source or target points");
        return;
    }

    VectorPoints srcPoints;
    VectorPoints dstPoints;
    srcPoints.reserve(static_cast<size_t>(pointCount));
    dstPoints.reserve(static_cast<size_t>(pointCount));
    for (int32_t i = 0; i < pointCount; i++) {
        srcPoints.emplace_back(srcX[srcIndex + i], srcY[srcIndex + i]);
        dstPoints.emplace_back(dstX[dstIndex + i], dstY[dstIndex + i]);
    }
    nativeMatrix->SetMatrix4(SetMatrix4PolyToPoly(nativeMatrix->GetMatrix4(), srcPoints, dstPoints));
}
}
