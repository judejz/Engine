/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "core/components_ng/render/adapter/pixelmap_image_ohos_fusion.h"

#include "draw/core_canvas.h"
#include "image_painter_utils.h"

#include "base/image/pixel_map.h"
#include "base/utils/utils.h"
#include "core/components_ng/image_provider/image_data.h"
#include "core/components_ng/property/calc_length.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/components_ng/render/canvas_image.h"
#include "core/components_ng/render/drawing.h"
#include "core/pipeline_ng/pipeline_context.h"
#ifdef USE_ROSEN_DRAWING
#include "render_service_base/include/pipeline/rs_recording_canvas.h"
#endif
#ifdef ENABLE_ROSEN_BACKEND
#include "render_service_client/core/ui/rs_node.h"
#include "render_service_client/core/ui/rs_surface_node.h"
#include "render_service_client/core/ui/rs_ui_director.h"
#endif

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_round_rect.h>

extern "C" {
OH_Drawing_ErrorCode OH_Drawing_CanvasDrawPixelMapNine(OH_Drawing_Canvas* canvas, OH_Drawing_PixelMap* pixelMap,
    const OH_Drawing_Rect* center, const OH_Drawing_Rect* dst, OH_Drawing_FilterMode mode);
}

namespace Keels::Ace::NG {
namespace {
void PrintDrawingLatticeConfig(const Rosen::Drawing::Lattice& lattice, const RSRect& dstRect)
{
    std::string drawingConfigStr;
    drawingConfigStr.append("dstRect = " + dstRect.ToString());
    drawingConfigStr.append("fXCount = " + std::to_string(lattice.fXCount));
    drawingConfigStr.append("fXDivs = [");
    for (int32_t idx = 0; idx < lattice.fXCount; ++idx) {
        drawingConfigStr.append(std::to_string(lattice.fXDivs[idx]) + " ");
    }
    drawingConfigStr.append("] ");
    drawingConfigStr.append("fYCount = " + std::to_string(lattice.fYCount));
    drawingConfigStr.append("fYDivs = [");
    for (int32_t idx = 0; idx < lattice.fYCount; ++idx) {
        drawingConfigStr.append(std::to_string(lattice.fYDivs[idx]) + " ");
    }
    drawingConfigStr.append("] ");
    TAG_LOGD(AceLogTag::ACE_IMAGE, "Begin to draw image with lattice : %{public}s", drawingConfigStr.c_str());
}

OH_Drawing_RoundRect* CreateNativeRoundRect(const RSRect& rect, const BorderRadiusArray& radiusXY)
{
    auto drawingRect = OH_Drawing_RectCreate(rect.GetLeft(), rect.GetTop(), rect.GetRight(), rect.GetBottom());
    CHECK_NULL_RETURN(drawingRect, nullptr);
    auto roundRect = OH_Drawing_RoundRectCreate(drawingRect, 0.0f, 0.0f);
    OH_Drawing_RectDestroy(drawingRect);
    CHECK_NULL_RETURN(roundRect, nullptr);
    if (radiusXY.size() != ImagePainterUtils::RADIUS_POINTS_SIZE) {
        return roundRect;
    }

    OH_Drawing_Corner_Radii topLeft { radiusXY[0].GetX(), radiusXY[0].GetY() };
    OH_Drawing_Corner_Radii topRight { radiusXY[1].GetX(), radiusXY[1].GetY() };
    OH_Drawing_Corner_Radii bottomRight { radiusXY[3].GetX(), radiusXY[3].GetY() };
    OH_Drawing_Corner_Radii bottomLeft { radiusXY[2].GetX(), radiusXY[2].GetY() };
    OH_Drawing_RoundRectSetCorner(roundRect, CORNER_POS_TOP_LEFT, topLeft);
    OH_Drawing_RoundRectSetCorner(roundRect, CORNER_POS_TOP_RIGHT, topRight);
    OH_Drawing_RoundRectSetCorner(roundRect, CORNER_POS_BOTTOM_RIGHT, bottomRight);
    OH_Drawing_RoundRectSetCorner(roundRect, CORNER_POS_BOTTOM_LEFT, bottomLeft);
    return roundRect;
}

void DestroyNativeImageDrawResources(OH_Drawing_Brush* brush, OH_Drawing_SamplingOptions* option,
    OH_Drawing_Filter* filter, OH_Drawing_ColorFilter* colorFilter, OH_Drawing_RoundRect* roundRect)
{
    if (roundRect != nullptr) {
        OH_Drawing_RoundRectDestroy(roundRect);
    }
    if (colorFilter != nullptr) {
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    if (filter != nullptr) {
        OH_Drawing_FilterDestroy(filter);
    }
    if (option != nullptr) {
        OH_Drawing_SamplingOptionsDestroy(option);
    }
    if (brush != nullptr) {
        OH_Drawing_BrushDestroy(brush);
    }
}

OH_Drawing_FilterMode GetNativeFilterMode(ImageInterpolation interpolation)
{
    switch (interpolation) {
        case ImageInterpolation::LOW:
        case ImageInterpolation::MEDIUM:
            return FILTER_MODE_LINEAR;
        case ImageInterpolation::HIGH:
        default:
            return FILTER_MODE_NEAREST;
    }
}

std::vector<float> BuildLatticeStops(float start, float end, const std::vector<int>& divs, int count)
{
    std::vector<float> stops;
    stops.emplace_back(start);
    for (int i = 0; i < count && i < static_cast<int>(divs.size()); ++i) {
        stops.emplace_back(static_cast<float>(divs[i]));
    }
    stops.emplace_back(end);
    return stops;
}

std::vector<float> ComputeDstSegmentSizes(const std::vector<float>& srcStops, float dstLength)
{
    std::vector<float> sizes;
    if (srcStops.size() < 2) {
        return sizes;
    }
    sizes.resize(srcStops.size() - 1, 0.0f);
    float fixedTotal = 0.0f;
    float scalableTotal = 0.0f;
    for (size_t i = 0; i + 1 < srcStops.size(); ++i) {
        auto segment = srcStops[i + 1] - srcStops[i];
        if ((i % 2) == 0) {
            fixedTotal += segment;
        } else {
            scalableTotal += segment;
        }
    }

    float fixedScale = 1.0f;
    float scalableScale = 0.0f;
    if (fixedTotal > 0.0f && dstLength < fixedTotal) {
        fixedScale = dstLength / fixedTotal;
    } else if (scalableTotal > 0.0f) {
        scalableScale = (dstLength - fixedTotal) / scalableTotal;
    }

    for (size_t i = 0; i + 1 < srcStops.size(); ++i) {
        auto segment = srcStops[i + 1] - srcStops[i];
        sizes[i] = (i % 2) == 0 ? segment * fixedScale : segment * scalableScale;
    }
    return sizes;
}

bool DrawNativeLattice(OH_Drawing_Canvas* canvas, OH_Drawing_PixelMap* pixelMap, OH_Drawing_Brush* brush,
    OH_Drawing_SamplingOptions* option, const Rosen::Drawing::Lattice& lattice, const RSRect& dstRect,
    int32_t pixelMapWidth, int32_t pixelMapHeight)
{
    CHECK_NULL_RETURN(canvas, false);
    CHECK_NULL_RETURN(pixelMap, false);
    CHECK_NULL_RETURN(brush, false);
    float srcLeft = 0.0f;
    float srcTop = 0.0f;
    float srcRight = static_cast<float>(pixelMapWidth);
    float srcBottom = static_cast<float>(pixelMapHeight);
    if (!lattice.fBounds.empty()) {
        srcLeft = static_cast<float>(lattice.fBounds[0].GetLeft());
        srcTop = static_cast<float>(lattice.fBounds[0].GetTop());
        srcRight = static_cast<float>(lattice.fBounds[0].GetRight());
        srcBottom = static_cast<float>(lattice.fBounds[0].GetBottom());
    }

    auto srcStopsX = BuildLatticeStops(srcLeft, srcRight, lattice.fXDivs, lattice.fXCount);
    auto srcStopsY = BuildLatticeStops(srcTop, srcBottom, lattice.fYDivs, lattice.fYCount);
    auto dstSizesX = ComputeDstSegmentSizes(srcStopsX, dstRect.GetWidth());
    auto dstSizesY = ComputeDstSegmentSizes(srcStopsY, dstRect.GetHeight());
    if (dstSizesX.empty() || dstSizesY.empty()) {
        return false;
    }

    size_t colorIndex = 0;
    float dstTop = dstRect.GetTop();
    auto columns = srcStopsX.size() - 1;
    for (size_t row = 0; row + 1 < srcStopsY.size(); ++row) {
        float dstLeft = dstRect.GetLeft();
        for (size_t col = 0; col + 1 < srcStopsX.size(); ++col) {
            size_t cellIndex = row * columns + col;
            auto srcWidth = srcStopsX[col + 1] - srcStopsX[col];
            auto srcHeight = srcStopsY[row + 1] - srcStopsY[row];
            auto dstWidth = dstSizesX[col];
            auto dstHeight = dstSizesY[row];
            if (srcWidth <= 0.0f || srcHeight <= 0.0f || dstWidth <= 0.0f || dstHeight <= 0.0f) {
                dstLeft += dstWidth;
                continue;
            }

            auto rectType = Rosen::Drawing::Lattice::RectType::DEFAULT;
            if (cellIndex < lattice.fRectTypes.size()) {
                rectType = lattice.fRectTypes[cellIndex];
            }
            if (rectType == Rosen::Drawing::Lattice::RectType::TRANSPARENT) {
                dstLeft += dstWidth;
                continue;
            }

            auto dst = OH_Drawing_RectCreate(dstLeft, dstTop, dstLeft + dstWidth, dstTop + dstHeight);
            CHECK_NULL_RETURN(dst, false);
            if (rectType == Rosen::Drawing::Lattice::RectType::FIXEDCOLOR && colorIndex < lattice.fColors.size()) {
                OH_Drawing_BrushSetColor(brush, lattice.fColors[colorIndex].CastToColorQuad());
                OH_Drawing_CanvasDrawRect(canvas, dst);
                ++colorIndex;
            } else {
                auto src = OH_Drawing_RectCreate(
                    srcStopsX[col], srcStopsY[row], srcStopsX[col + 1], srcStopsY[row + 1]);
                CHECK_NULL_RETURN(src, false);
                OH_Drawing_CanvasDrawPixelMapRect(canvas, pixelMap, src, dst, option);
                OH_Drawing_RectDestroy(src);
            }
            OH_Drawing_RectDestroy(dst);
            dstLeft += dstWidth;
        }
        dstTop += dstSizesY[row];
    }
    return true;
}

bool ConvertSlice(const ImagePaintConfig& config, RectF& result, float rawImageWidth, float rawImageHeight)
{
    const auto& slice = config.resizableSlice_;
    CHECK_NULL_RETURN(slice.Valid(), false);
    TAG_LOGD(AceLogTag::ACE_IMAGE, "Draw image with slice = %{public}s.", slice.ToString().c_str());
    result.SetLeft(ConvertToPx(slice.left, ScaleProperty::CreateScaleProperty(), rawImageWidth).value_or(0.0f));
    result.SetTop(ConvertToPx(slice.top, ScaleProperty::CreateScaleProperty(), rawImageHeight).value_or(0.0f));
    auto rightSliceValue = ConvertToPx(slice.right, ScaleProperty::CreateScaleProperty(), rawImageWidth).value_or(0.0f);
    auto bottomSliceValue =
        ConvertToPx(slice.bottom, ScaleProperty::CreateScaleProperty(), rawImageHeight).value_or(0.0f);
    // illegal case if left position if larger than right, then rect has negative width
    if (GreatNotEqual(rawImageWidth - rightSliceValue - result.GetX(), 0.0f)) {
        result.SetWidth(rawImageWidth - rightSliceValue - result.GetX());
    } else {
        return false;
    }
    // same illegal case for height
    if (GreatNotEqual(rawImageHeight - bottomSliceValue - result.GetY(), 0.0f)) {
        result.SetHeight(rawImageHeight - bottomSliceValue - result.GetY());
    } else {
        return false;
    }
    return true;
}

std::string GetDynamicModeString(DynamicRangeMode dynamicMode)
{
    switch (dynamicMode) {
        case DynamicRangeMode::HIGH:
            return "HIGH";
        case DynamicRangeMode::CONSTRAINT:
            return "CONSTRAINT";
        case DynamicRangeMode::STANDARD:
            return "STANDARD";
        default:
            return "STANDARD";
    }
}

} // namespace

RefPtr<CanvasImage> CanvasImage::Create(const RefPtr<PixelMap>& pixelMap)
{
    return AceType::MakeRefPtr<PixelMapImage>(pixelMap);
}

RefPtr<CanvasImage> PixelMapImage::Clone()
{
    return MakeRefPtr<PixelMapImage>(pixelMap_);
}

int32_t PixelMapImage::GetWidth() const
{
    auto pixmap = GetPixelMap();
    if (pixmap) {
        return pixmap->GetWidth();
    }
    TAG_LOGW(AceLogTag::ACE_IMAGE, "pixelMap_ is nullptr, return width 0.");
    return 0;
}

int32_t PixelMapImage::GetHeight() const
{
    auto pixmap = GetPixelMap();
    if (pixmap) {
        return pixmap->GetHeight();
    }
    TAG_LOGW(AceLogTag::ACE_IMAGE, "rsCanvas is nullptr, return height 0.");
    return 0;
}

bool PixelMapImage::DrawImageLattice(
    RSCanvas& canvas, const RSRect& srcRect, const RSRect& dstRect, const BorderRadiusArray& radiusXY)
{
    (void)srcRect;
    auto pixmap = GetPixelMap();
    CHECK_NULL_RETURN(pixmap, false);
    const auto& config = GetPaintConfig();
    auto drawingLattice = config.resizableLattice_;
    CHECK_NULL_RETURN(drawingLattice, false);
    auto latticeSptrAddr =
        static_cast<std::shared_ptr<Rosen::Drawing::Lattice>*>(drawingLattice->GetDrawingLatticeSptrAddr());
    CHECK_NULL_RETURN((latticeSptrAddr && (*latticeSptrAddr)), false);
    auto& recordingCanvas = static_cast<Rosen::Drawing::RecordingCanvas&>(canvas);
    CHECK_NULL_RETURN(recordingCanvas.ohRecordCanvas, false);
    CHECK_NULL_RETURN(pixmap->GetDrawingPixelmap(), false);

    auto brush = OH_Drawing_BrushCreate();
    CHECK_NULL_RETURN(brush, false);
    OH_Drawing_SamplingOptions* option = nullptr;
    OH_Drawing_Filter* filter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = nullptr;
    ImagePainterUtils::AddFilter(brush, option, filter, colorFilter, config);
    auto roundRect = CreateNativeRoundRect(dstRect, radiusXY);
    auto lattice = *(*latticeSptrAddr);
    if (SystemProperties::GetDebugEnabled()) {
        PrintDrawingLatticeConfig(lattice, dstRect);
    }
    OH_Drawing_CanvasSave(recordingCanvas.ohRecordCanvas);
    if (roundRect != nullptr) {
        OH_Drawing_CanvasClipRoundRect(recordingCanvas.ohRecordCanvas, roundRect, INTERSECT, true);
    }
    OH_Drawing_CanvasScale(recordingCanvas.ohRecordCanvas, config.scaleX_, config.scaleY_);
    OH_Drawing_CanvasAttachBrush(recordingCanvas.ohRecordCanvas, brush);
    auto result = DrawNativeLattice(recordingCanvas.ohRecordCanvas,
        static_cast<OH_Drawing_PixelMap*>(pixmap->GetDrawingPixelmap()), brush, option, lattice, dstRect,
        pixmap->GetWidth(), pixmap->GetHeight());
    OH_Drawing_CanvasDetachBrush(recordingCanvas.ohRecordCanvas);
    OH_Drawing_CanvasRestore(recordingCanvas.ohRecordCanvas);
    DestroyNativeImageDrawResources(brush, option, filter, colorFilter, roundRect);
    return result;
}

bool PixelMapImage::DrawImageNine(
    RSCanvas& canvas, const RSRect& srcRect, const RSRect& dstRect, const BorderRadiusArray& radiusXY)
{
    (void)srcRect;
    auto pixmap = GetPixelMap();
    CHECK_NULL_RETURN(pixmap, false);
    const auto& config = GetPaintConfig();
    const auto& slice = GetPaintConfig().resizableSlice_;
    CHECK_NULL_RETURN(slice.Valid(), false);
    RectF centerRect;
    CHECK_NULL_RETURN(ConvertSlice(config, centerRect, pixmap->GetWidth(), pixmap->GetHeight()), false);
    auto& recordingCanvas = static_cast<Rosen::Drawing::RecordingCanvas&>(canvas);
    CHECK_NULL_RETURN(recordingCanvas.ohRecordCanvas, false);
    CHECK_NULL_RETURN(pixmap->GetDrawingPixelmap(), false);

    auto brush = OH_Drawing_BrushCreate();
    CHECK_NULL_RETURN(brush, false);
    OH_Drawing_SamplingOptions* option = nullptr;
    OH_Drawing_Filter* filter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = nullptr;
    ImagePainterUtils::AddFilter(brush, option, filter, colorFilter, config);
    auto roundRect = CreateNativeRoundRect(dstRect, radiusXY);
    auto nativeDst = OH_Drawing_RectCreate(dstRect.GetLeft(), dstRect.GetTop(), dstRect.GetRight(), dstRect.GetBottom());
    auto nativeCenter = OH_Drawing_RectCreate(
        centerRect.GetX(), centerRect.GetY(), centerRect.GetX() + centerRect.Width(), centerRect.GetY() + centerRect.Height());
    auto filterMode = GetNativeFilterMode(config.imageInterpolation_);

    OH_Drawing_CanvasSave(recordingCanvas.ohRecordCanvas);
    if (roundRect != nullptr) {
        OH_Drawing_CanvasClipRoundRect(recordingCanvas.ohRecordCanvas, roundRect, INTERSECT, true);
    }
    OH_Drawing_CanvasScale(recordingCanvas.ohRecordCanvas, config.scaleX_, config.scaleY_);
    OH_Drawing_CanvasAttachBrush(recordingCanvas.ohRecordCanvas, brush);
    auto result = OH_Drawing_CanvasDrawPixelMapNine(recordingCanvas.ohRecordCanvas,
        static_cast<OH_Drawing_PixelMap*>(pixmap->GetDrawingPixelmap()), nativeCenter, nativeDst, filterMode);
    OH_Drawing_CanvasDetachBrush(recordingCanvas.ohRecordCanvas);
    OH_Drawing_CanvasRestore(recordingCanvas.ohRecordCanvas);
    if (nativeCenter != nullptr) {
        OH_Drawing_RectDestroy(nativeCenter);
    }
    if (nativeDst != nullptr) {
        OH_Drawing_RectDestroy(nativeDst);
    }
    DestroyNativeImageDrawResources(brush, option, filter, colorFilter, roundRect);
    return result == OH_DRAWING_SUCCESS;
}

void PixelMapImage::DrawToRSCanvas(
    RSCanvas& canvas, const RSRect& srcRect, const RSRect& dstRect, const BorderRadiusArray& radiusXY)
{
    auto pixmap = GetPixelMap();
    CHECK_NULL_VOID(pixmap);

    const auto& config = GetPaintConfig();
    if (config.frameCount_ == 1 && config.resizableLattice_ && DrawImageLattice(canvas, srcRect, dstRect, radiusXY)) {
        return;
    }
    if (config.frameCount_ == 1 && config.resizableSlice_.Valid() &&
        DrawImageNine(canvas, srcRect, dstRect, radiusXY)) {
        return;
    }
    auto& recordingCanvas = static_cast<Rosen::Drawing::RecordingCanvas&>(canvas);

    //---------------------------
    auto radii = ImagePainterUtils::ToRSRadius(radiusXY);
    std::vector<RSPoint> radius;
    for (int ii = 0; ii < 4; ii++) {
        RSPoint point(radii[ii].GetX(), radii[ii].GetY());
        radius.emplace_back(point);
    }
    recordingCanvas.ClipAdaptiveRoundRect(radius);
    //---------------------------

    CHECK_NULL_VOID(recordingCanvas.ohRecordCanvas);
    CHECK_NULL_VOID(pixmap->GetDrawingPixelmap());

    auto brush = OH_Drawing_BrushCreate();
    CHECK_NULL_VOID(brush);
    OH_Drawing_SamplingOptions* option = nullptr;
    OH_Drawing_Filter* filter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = nullptr;
    ImagePainterUtils::AddFilter(brush, option, filter, colorFilter, config);
    auto nativeDst = OH_Drawing_RectCreate(dstRect.GetLeft(), dstRect.GetTop(), dstRect.GetRight(), dstRect.GetBottom());
    auto nativeSrc = OH_Drawing_RectCreate(srcRect.GetLeft(), srcRect.GetTop(), srcRect.GetRight(), srcRect.GetBottom());
    auto roundRect = CreateNativeRoundRect(dstRect, radiusXY);

    OH_Drawing_CanvasSave(recordingCanvas.ohRecordCanvas);
    if (roundRect != nullptr) {
        OH_Drawing_CanvasClipRoundRect(recordingCanvas.ohRecordCanvas, roundRect, INTERSECT, true);
    }
    OH_Drawing_CanvasScale(recordingCanvas.ohRecordCanvas, config.scaleX_, config.scaleY_);
    OH_Drawing_CanvasAttachBrush(recordingCanvas.ohRecordCanvas, brush);
    if (SystemProperties::GetDebugPixelMapSaveEnabled()) {
        TAG_LOGI(AceLogTag::ACE_IMAGE,
            "pixmap, sourceInfo:%{public}s ,width=%{public}d * height=%{public}d, dynamicRangeMode = %{public}s",
            config.sourceInfo_.ToString().c_str(), pixmap->GetWidth(), pixmap->GetHeight(),
            GetDynamicModeString(config.dynamicMode).c_str());
        pixmap->SavePixelMapToFile("_ToRS_");
    }
    OH_Drawing_CanvasDrawPixelMapRect(recordingCanvas.ohRecordCanvas,
        static_cast<OH_Drawing_PixelMap*>(pixmap->GetDrawingPixelmap()), nativeSrc, nativeDst, option);
    OH_Drawing_CanvasDetachBrush(recordingCanvas.ohRecordCanvas);
    OH_Drawing_CanvasRestore(recordingCanvas.ohRecordCanvas);
    if (roundRect != nullptr) {
        OH_Drawing_RoundRectDestroy(roundRect);
    }
    if (nativeSrc != nullptr) {
        OH_Drawing_RectDestroy(nativeSrc);
    }
    if (nativeDst != nullptr) {
        OH_Drawing_RectDestroy(nativeDst);
    }
    if (colorFilter != nullptr) {
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    if (filter != nullptr) {
        OH_Drawing_FilterDestroy(filter);
    }
    if (option != nullptr) {
        OH_Drawing_SamplingOptionsDestroy(option);
    }
    OH_Drawing_BrushDestroy(brush);
}

void PixelMapImage::DrawRect(RSCanvas& canvas, const RSRect& dstRect)
{
    auto pixelMapPtr = GetPixelMap();
    auto& recordingCanvas = static_cast<Rosen::Drawing::RecordingCanvas&>(canvas);
    auto brush = OH_Drawing_BrushCreate();
    OH_Drawing_SamplingOptions* option = nullptr;
    OH_Drawing_Filter* filter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = nullptr;
    ImagePainterUtils::AddFilter(brush, option, filter, colorFilter, GetPaintConfig());
    auto dst = OH_Drawing_RectCreate(dstRect.GetLeft(), dstRect.GetTop(), dstRect.GetRight(), dstRect.GetBottom());
    auto src = OH_Drawing_RectCreate(0, 0, pixelMapPtr->GetWidth(), pixelMapPtr->GetHeight());
    OH_Drawing_CanvasAttachBrush(recordingCanvas.ohRecordCanvas,brush);
    OH_Drawing_CanvasDrawPixelMapRect(recordingCanvas.ohRecordCanvas,
                                      (OH_Drawing_PixelMap*)pixelMapPtr->GetDrawingPixelmap(),
                                      src,dst, option);
    OH_Drawing_CanvasDetachBrush(recordingCanvas.ohRecordCanvas);
    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
    if (colorFilter != nullptr) {
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    if (filter != nullptr) {
        OH_Drawing_FilterDestroy(filter);
    }
    if (option != nullptr) {
        OH_Drawing_SamplingOptionsDestroy(option);
    }
    OH_Drawing_BrushDestroy(brush);
}

void PixelMapImage::DrawRect(RSCanvas& canvas, const RSRect& srcRect, const RSRect& dstRect)
{
    auto pixelMapPtr = GetPixelMap();
    auto& recordingCanvas = static_cast<Rosen::Drawing::RecordingCanvas&>(canvas);
    auto brush = OH_Drawing_BrushCreate();
    OH_Drawing_SamplingOptions* option = nullptr;
    OH_Drawing_Filter* filter = nullptr;
    OH_Drawing_ColorFilter* colorFilter = nullptr;
    ImagePainterUtils::AddFilter(brush, option, filter, colorFilter, GetPaintConfig());
    auto dst = OH_Drawing_RectCreate(dstRect.GetLeft(), dstRect.GetTop(), dstRect.GetRight(), dstRect.GetBottom());
    auto src = OH_Drawing_RectCreate(srcRect.GetLeft(), srcRect.GetTop(), srcRect.GetRight(), srcRect.GetBottom());
    OH_Drawing_CanvasAttachBrush(recordingCanvas.ohRecordCanvas,brush);
    OH_Drawing_CanvasDrawPixelMapRect(recordingCanvas.ohRecordCanvas,
                                      (OH_Drawing_PixelMap*)pixelMapPtr->GetDrawingPixelmap(),
                                      src,dst, option);
    OH_Drawing_CanvasDetachBrush(recordingCanvas.ohRecordCanvas);
    OH_Drawing_RectDestroy(src);
    OH_Drawing_RectDestroy(dst);
    if (colorFilter != nullptr) {
        OH_Drawing_ColorFilterDestroy(colorFilter);
    }
    if (filter != nullptr) {
        OH_Drawing_FilterDestroy(filter);
    }
    if (option != nullptr) {
        OH_Drawing_SamplingOptionsDestroy(option);
    }
    OH_Drawing_BrushDestroy(brush);
}

void PixelMapImage::Cache(const std::string& key)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto cache = pipeline->GetImageCache();
    CHECK_NULL_VOID(cache);
    cache->CacheImageData(key, MakeRefPtr<PixmapData>(GetPixelMap()));
}

RefPtr<CanvasImage> PixelMapImage::QueryFromCache(const std::string& key)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_RETURN(pipeline, nullptr);
    auto cache = pipeline->GetImageCache();
    CHECK_NULL_RETURN(cache, nullptr);
    auto data = DynamicCast<PixmapData>(cache->GetCacheImageData(key));
    CHECK_NULL_RETURN(data, nullptr);
    return MakeRefPtr<PixelMapImage>(data->GetPixmap());
}
} // namespace Keels::Ace::NG
