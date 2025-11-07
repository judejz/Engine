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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_shape_ffi.h"

#include "bridge/cj_frontend/cppview/shape_abstract.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "core/components/common/properties/paint_state.h"
#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/components_support.h"
#ifdef SHAPE_SUPPORTED
#include "core/components_ng/pattern/shape/shape_model_ng.h"
#endif
// [TODO] support pixelMap
// #ifndef _NON_OHOS_
// #include "foundation/multimedia/image_framework/frameworks/kits/cj/include/pixel_map_impl.h"
// #endif

using namespace Keels::Ace;

// clang-format off
IF_SHAPE_SUPPORTED(
    namespace {
    using VectorDoublePtr = void*;
    using VectorInt32Ptr = void*;
    const std::vector<LineCapStyle> LINE_CAP_STYLE_LIST = { LineCapStyle::BUTT, LineCapStyle::ROUND, LineCapStyle::SQUARE };
    const std::vector<LineJoinStyle> LINE_JOIN_STYLE_LIST = { LineJoinStyle::MITER, LineJoinStyle::ROUND,
        LineJoinStyle::BEVEL };
    } // namespace
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkShapeCreate()
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->Create();
        ViewAbstractModel::GetInstance()->SetFocusable(true);
        RefPtr<PixelMap> pixMapOhos = nullptr;
        ShapeModel::GetInstance()->InitBox(pixMapOhos);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeCreateWithPixelMap(int64_t pixelMapId)
{
    // clang-format off
IF_SHAPE_SUPPORTED(
    // [TODO] support pixelMap
    // #ifndef _NON_OHOS_
    //     ShapeModel::GetInstance()->Create();
    //     ViewAbstractModel::GetInstance()->SetFocusable(true);
    //     RefPtr<PixelMap> pixMapOhos = nullptr;
    //     do {
    //         if (pixelMapId <= 0) {
    //             LOGI("pixel map ID not valid");
    //             break;
    //         }
    //         auto instance = Keels::FFI::FFIData::GetData<Keels::Media::PixelMapImpl>(pixelMapId);
    //         if (instance == nullptr) {
    //             LOGE("create with pixel map error, Cannot get PixelMapProxy by id: %{public}" PRId64, pixelMapId);
    //             break;
    //         }
    //         std::shared_ptr<Keels::Media::PixelMap> pixelMap = instance->GetRealPixelMap();
    //         if (pixelMap == nullptr) {
    //             LOGE("create with pixel map error, Cannot get pixMap in PixelMapProxy");
    //             break;
    //         }
    //         pixMapOhos = PixelMap::CreatePixelMap(&pixelMap);
    //         if (pixMapOhos == nullptr) {
    //             LOGE("create with pixel map error, Cannot create PixelMapOhos by pixMap");
    //             break;
    //         }
    //     } while (false);
    //     ShapeModel::GetInstance()->InitBox(pixMapOhos);
    // #endif
)
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetViewPort(FFIAtCViewPort viewPort)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        Dimension dimLeft(viewPort.x, static_cast<DimensionUnit>(viewPort.unitX));
        Dimension dimTop(viewPort.y, static_cast<DimensionUnit>(viewPort.unitY));
        Dimension dimWidth(viewPort.width, static_cast<DimensionUnit>(viewPort.unitWidth));
        Dimension dimHeight(viewPort.height, static_cast<DimensionUnit>(viewPort.unitHeight));
        ShapeModel::GetInstance()->SetViewPort(dimLeft, dimTop, dimWidth, dimHeight);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetFill(uint32_t color)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetFill(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetFillOpacity(double fillOpacity)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        // Not display when fill opacity is negative
        if (fillOpacity < 0.0f) {
            fillOpacity = 0.0f;
        }
        ShapeModel::GetInstance()->SetFillOpacity(fillOpacity);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetForegroundColor(uint32_t color)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetFill(Color(color));
        ViewAbstractModel::GetInstance()->SetForegroundColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStroke(uint32_t color)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetStroke(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeDashArray(VectorFloat64Ptr vecValue, VectorInt32Ptr vecUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        const auto& dashValue = *reinterpret_cast<std::vector<double>*>(vecValue);
        const auto& dashUnit = *reinterpret_cast<std::vector<int32_t>*>(vecUnit);
        std::vector<Dimension> dashArray;

        for (size_t i = 0; i < dashValue.size(); ++i) {
            DimensionUnit defaultUnit = DimensionUnit::VP;
            if (i < dashUnit.size()) {
                defaultUnit = static_cast<DimensionUnit>(dashUnit.at(i));
            }
            dashArray.emplace_back(Dimension(dashValue.at(i), defaultUnit));
        }
        // if odd,add twice
        if ((static_cast<uint32_t>(dashValue.size()) & 1)) {
            for (size_t i = 0; i < dashValue.size(); i++) {
                dashArray.emplace_back(dashArray[i]);
            }
        }
        ShapeModel::GetInstance()->SetStrokeDashArray(dashArray);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeDashOffset(double offset, int32_t offsetUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        Dimension dimOffset(offset, static_cast<DimensionUnit>(offsetUnit));
        ShapeModel::GetInstance()->SetStrokeDashOffset(dimOffset);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeLineCap(int32_t lineCap)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetStrokeLineCap(static_cast<int32_t>(LINE_CAP_STYLE_LIST[lineCap]));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeLineJoin(int32_t lineJoin)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetStrokeLineJoin(static_cast<int32_t>(LINE_JOIN_STYLE_LIST[lineJoin]));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeMiterLimit(double miterLimit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetStrokeMiterLimit(miterLimit);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeOpacity(double strokeOpacity)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        // Not display when fill stroke is negative
        if (strokeOpacity < 0.0f) {
            strokeOpacity = 0.0f;
        }
        ShapeModel::GetInstance()->SetStrokeOpacity(strokeOpacity);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetStrokeWidth(double strokeWidth, int32_t widthUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        Dimension dimStrokeWidth(strokeWidth, static_cast<DimensionUnit>(widthUnit));
        ShapeModel::GetInstance()->SetStrokeWidth(dimStrokeWidth);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetAntiAlias(bool antiAlias)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        ShapeModel::GetInstance()->SetAntiAlias(antiAlias);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetMesh(VectorFloat64Ptr vecValue, uint32_t column, uint32_t row)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        if (vecValue == nullptr) {
            LOGE("mesh array is empty");
            return;
        }
        auto meshValue = *reinterpret_cast<std::vector<double>*>(vecValue);
        ShapeModel::GetInstance()->SetBitmapMesh(meshValue, static_cast<int32_t>(column), static_cast<int32_t>(row));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetWidth(double width, int32_t unit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        FfiOHOSAceFrameworkViewAbstractSetWidth(width, unit);
        ShapeModel::GetInstance()->SetWidth();
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetHeight(double height, int32_t unit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        FfiOHOSAceFrameworkViewAbstractSetHeight(height, unit);
        ShapeModel::GetInstance()->SetHeight();
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetSize(double width, int32_t widthUnit, double height, int32_t heightUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        FfiOHOSAceFrameworkShapeSetWidth(width, widthUnit);
        FfiOHOSAceFrameworkShapeSetHeight(height, heightUnit);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetInsWidth(int64_t shapeId, double value, int32_t unit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        auto context = Keels::FFI::FFIData::GetData<Keels::Ace::Framework::NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            Dimension dValue(value, static_cast<DimensionUnit>(unit));
            if (LessNotEqual(dValue.Value(), 0.0)) {
                dValue.SetValue(0.0);
            }
            context->SetWidth(dValue);
        } else {
            LOGI("set shape width error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetInsHeight(int64_t shapeId, double value, int32_t unit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        auto context = Keels::FFI::FFIData::GetData<Keels::Ace::Framework::NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            Dimension dValue(value, static_cast<DimensionUnit>(unit));
            if (LessNotEqual(dValue.Value(), 0.0)) {
                dValue.SetValue(0.0);
            }
            context->SetHeight(dValue);
        } else {
            LOGI("set shape height error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetInsSize(
    int64_t shapeId, double width, int32_t widthUnit, double height, int32_t heightUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        auto context = Keels::FFI::FFIData::GetData<Keels::Ace::Framework::NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            Dimension dWidth(width, static_cast<DimensionUnit>(widthUnit));
            Dimension dHeight(height, static_cast<DimensionUnit>(heightUnit));
            if (LessNotEqual(dWidth.Value(), 0.0)) {
                dWidth.SetValue(0.0);
            }
            if (LessNotEqual(dHeight.Value(), 0.0)) {
                dHeight.SetValue(0.0);
            }
            context->SetSize(dWidth, dHeight);
        } else {
            LOGI("set shape size error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetInsOffset(int64_t shapeId, double x, int32_t xUnit, double y, int32_t yUnit)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        Dimension offsetX(x, static_cast<DimensionUnit>(xUnit));
        Dimension offsetY(y, static_cast<DimensionUnit>(yUnit));
        auto context = Keels::FFI::FFIData::GetData<Keels::Ace::Framework::NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            context->SetOffset(offsetX, offsetY);
        } else {
            LOGI("set shape offset error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}

void FfiOHOSAceFrameworkShapeSetInsFill(int64_t shapeId, uint32_t color)
{
    // clang-format off
    IF_SHAPE_SUPPORTED(
        auto context = Keels::FFI::FFIData::GetData<Keels::Ace::Framework::NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            context->SetFill(Color(color));
        } else {
            LOGI("set shape fill error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}
}
