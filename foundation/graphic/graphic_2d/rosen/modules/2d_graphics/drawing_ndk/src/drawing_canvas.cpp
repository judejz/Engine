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

#include "drawing_canvas.h"

#include "src/utils/SkUTF.h"

#include "drawing_canvas_utils.h"
#include "image_pixel_map_mdk.h"
#include "native_pixel_map.h"
#include "native_pixel_map_manager.h"
#include "pixelmap_native_impl.h"
#include "recording/recording_canvas.h"
#include "utils/log.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Canvas* CastToCanvas(CJMP_Drawing_Canvas* cCanvas)
{
    return reinterpret_cast<Canvas*>(cCanvas);
}

static const Path& CastToPath(const CJMP_Drawing_Path& cPath)
{
    return reinterpret_cast<const Path&>(cPath);
}

static const Brush& CastToBrush(const CJMP_Drawing_Brush& cBrush)
{
    return reinterpret_cast<const Brush&>(cBrush);
}

static const Pen& CastToPen(const CJMP_Drawing_Pen& cPen)
{
    return reinterpret_cast<const Pen&>(cPen);
}

static const OHOS::Rosen::Drawing::Region& CastToRegion(const CJMP_Drawing_Region& cRegion)
{
    return reinterpret_cast<const OHOS::Rosen::Drawing::Region&>(cRegion);
}

static const Bitmap& CastToBitmap(const CJMP_Drawing_Bitmap& cBitmap)
{
    return reinterpret_cast<const Bitmap&>(cBitmap);
}

static const Drawing::Rect& CastToRect(const CJMP_Drawing_Rect& cRect)
{
    return reinterpret_cast<const Drawing::Rect&>(cRect);
}

static const Point& CastToPoint(const CJMP_Drawing_Point& cPoint)
{
    return reinterpret_cast<const Point&>(cPoint);
}

static const Point& CastToPoint(const CJMP_Drawing_Point2D& cPoint)
{
    return reinterpret_cast<const Point&>(cPoint);
}

static const Point3& CastToPoint3(CJMP_Drawing_Point3D& cPoint3)
{
    return reinterpret_cast<const Point3&>(cPoint3);
}

static const RoundRect& CastToRoundRect(const CJMP_Drawing_RoundRect& cRoundRect)
{
    return reinterpret_cast<const RoundRect&>(cRoundRect);
}

static const TextBlob* CastToTextBlob(const CJMP_Drawing_TextBlob* cTextBlob)
{
    return reinterpret_cast<const TextBlob*>(cTextBlob);
}

static const Matrix& CastToMatrix(const CJMP_Drawing_Matrix& cMatrix)
{
    return reinterpret_cast<const Matrix&>(cMatrix);
}

static const Image& CastToImage(const CJMP_Drawing_Image& cImage)
{
    return reinterpret_cast<const Image&>(cImage);
}

static const SamplingOptions& CastToSamplingOptions(const CJMP_Drawing_SamplingOptions& cSamplingOptions)
{
    return reinterpret_cast<const SamplingOptions&>(cSamplingOptions);
}

static const Font& CastToFont(const CJMP_Drawing_Font& cFont)
{
    return reinterpret_cast<const Font&>(cFont);
}

CJMP_Drawing_Canvas* CJMP_Drawing_CanvasCreate()
{
    return (CJMP_Drawing_Canvas*)new Canvas;
}

void CJMP_Drawing_CanvasDestroy(CJMP_Drawing_Canvas* cCanvas)
{
    if (!cCanvas) {
        return;
    }
    delete CastToCanvas(cCanvas);
}

void CJMP_Drawing_CanvasBind(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Bitmap* cBitmap)
{
    if (cBitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Bind(CastToBitmap(*cBitmap));
}

void CJMP_Drawing_CanvasAttachPen(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Pen* cPen)
{
    if (cPen == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->AttachPen(CastToPen(*cPen));
}

void CJMP_Drawing_CanvasDetachPen(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DetachPen();
}

void CJMP_Drawing_CanvasAttachBrush(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Brush* cBrush)
{
    if (cBrush == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->AttachBrush(CastToBrush(*cBrush));
}

void CJMP_Drawing_CanvasDetachBrush(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DetachBrush();
}

void CJMP_Drawing_CanvasSave(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Save();
}

void CJMP_Drawing_CanvasSaveLayer(
    CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Rect* cRect, const CJMP_Drawing_Brush* cBrush)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    SaveLayerOps slr =
        SaveLayerOps(reinterpret_cast<const Drawing::Rect*>(cRect), reinterpret_cast<const Drawing::Brush*>(cBrush));
    canvas->SaveLayer(slr);
}

void CJMP_Drawing_CanvasRestore(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Restore();
}

uint32_t CJMP_Drawing_CanvasGetSaveCount(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return canvas->GetSaveCount();
}

void CJMP_Drawing_CanvasRestoreToCount(CJMP_Drawing_Canvas* cCanvas, uint32_t saveCount)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->RestoreToCount(saveCount);
}

void CJMP_Drawing_CanvasDrawLine(CJMP_Drawing_Canvas* cCanvas, float x1, float y1, float x2, float y2)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Point startPt(x1, y1);
    Point endPt(x2, y2);
    canvas->DrawLine(startPt, endPt);
}

void CJMP_Drawing_CanvasDrawPath(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Path* cPath)
{
    if (cPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawPath(CastToPath(*cPath));
}

void CJMP_Drawing_CanvasDrawPoints(
    CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_PointMode mode, uint32_t count, const CJMP_Drawing_Point2D* pts)
{
    if (pts == nullptr || count == 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    if (mode < CJMP_POINT_MODE_POINTS || mode > CJMP_POINT_MODE_POLYGON) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    const Point* points = reinterpret_cast<const Point*>(pts);
    canvas->DrawPoints(static_cast<PointMode>(mode), count, points);
}

void CJMP_Drawing_CanvasDrawVertices(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_VertexMode vertexMode, int32_t vertexCount,
    const CJMP_Drawing_Point2D* positions, const CJMP_Drawing_Point2D* texs, const uint32_t* colors, int32_t indexCount,
    const uint16_t* indices, CJMP_Drawing_BlendMode mode)
{
    // 3 means the minimum number of vertices required for a triangle
    if (positions == nullptr || vertexCount < 3 || (indexCount < 3 && indexCount != 0)) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    if (vertexMode < CJMP_VERTEX_MODE_TRIANGLES || vertexMode > CJMP_VERTEX_MODE_TRIANGLE_FAN) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }

    if (mode < CJMP_BLEND_MODE_CLEAR || mode > CJMP_BLEND_MODE_LUMINOSITY) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }

    Point* positionsPoint = new (std::nothrow) Point[vertexCount];
    if (positionsPoint == nullptr) {
        LOGE("CJMP_Drawing_CanvasDrawVertices: new position point failed.");
        return;
    }
    for (int32_t i = 0; i < vertexCount; ++i) {
        positionsPoint[i] = CastToPoint(positions[i]);
    }

    Point* texsPoint = nullptr;
    if (texs != nullptr) {
        texsPoint = new (std::nothrow) Point[vertexCount];
        if (texsPoint == nullptr) {
            delete[] positionsPoint;
            LOGE("CJMP_Drawing_CanvasDrawVertices: new texs point failed.");
            return;
        }
        for (int32_t i = 0; i < vertexCount; i++) {
            texsPoint[i] = CastToPoint(texs[i]);
        }
    }

    Vertices* vertices = new Vertices();
    bool result = vertices->MakeCopy(static_cast<VertexMode>(vertexMode), vertexCount, positionsPoint, texsPoint,
        colors, indices ? indexCount : 0, indices);
    if (result) {
        canvas->DrawVertices(*vertices, static_cast<BlendMode>(mode));
    }
    delete vertices;
    delete[] positionsPoint;
    delete[] texsPoint;
}

void CJMP_Drawing_CanvasDrawBackground(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Brush* cBrush)
{
    if (cBrush == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawBackground(CastToBrush(*cBrush));
}

void CJMP_Drawing_CanvasDrawRegion(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Region* cRegion)
{
    if (cRegion == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawRegion(CastToRegion(*cRegion));
}

void CJMP_Drawing_CanvasDrawBitmap(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Bitmap* cBitmap, float left, float top)
{
    if (cBitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawBitmap(CastToBitmap(*cBitmap), left, top);
}

void CJMP_Drawing_CanvasDrawPixelMapRect(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_PixelMap* pixelMap,
    const CJMP_Drawing_Rect* src, const CJMP_Drawing_Rect* dst, const CJMP_Drawing_SamplingOptions* cSampingOptions)
{
#ifdef OHOS_PLATFORM
    std::shared_ptr<Media::PixelMap> p = nullptr;
    switch (NativePixelMapManager::GetInstance().GetNativePixelMapType(pixelMap)) {
        case NativePixelMapType::OBJECT_FROM_C:
            if (pixelMap) {
                p = reinterpret_cast<CJMP_PixelmapNative*>(pixelMap)->GetInnerPixelmap();
            }
            break;
        case NativePixelMapType::OBJECT_FROM_JS:
            p = Media::PixelMapNative_GetPixelMap(reinterpret_cast<NativePixelMap_*>(pixelMap));
            break;
        default:
            break;
    }
    DrawingCanvasUtils::DrawPixelMapRect(CastToCanvas(cCanvas), p, reinterpret_cast<const Drawing::Rect*>(src),
        reinterpret_cast<const Drawing::Rect*>(dst),
        reinterpret_cast<const Drawing::SamplingOptions*>(cSampingOptions));
#endif
}

void CJMP_Drawing_CanvasDrawBitmapRect(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Bitmap* cBitmap,
    const CJMP_Drawing_Rect* src, const CJMP_Drawing_Rect* dst, const CJMP_Drawing_SamplingOptions* cSampling)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cBitmap == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    const Bitmap& bitmap = CastToBitmap(*cBitmap);
    auto image = bitmap.MakeImage();
    if (image == nullptr) {
        return;
    }
    if (src == nullptr) {
        canvas->DrawImageRect(
            *image, CastToRect(*dst), cSampling ? CastToSamplingOptions(*cSampling) : Drawing::SamplingOptions());
    } else {
        canvas->DrawImageRect(*image, CastToRect(*src), CastToRect(*dst),
            cSampling ? CastToSamplingOptions(*cSampling) : Drawing::SamplingOptions());
    }
}

void CJMP_Drawing_CanvasDrawRect(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Rect* cRect)
{
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawRect(CastToRect(*cRect));
}

void CJMP_Drawing_CanvasDrawCircle(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Point* cPoint, float radius)
{
    if (cPoint == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (radius <= 0) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawCircle(CastToPoint(*cPoint), radius);
}

void CJMP_Drawing_CanvasDrawOval(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Rect* cRect)
{
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawOval(CastToRect(*cRect));
}

void CJMP_Drawing_CanvasDrawArc(
    CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Rect* cRect, float startAngle, float sweepAngle)
{
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawArc(CastToRect(*cRect), startAngle, sweepAngle);
}

void CJMP_Drawing_CanvasDrawRoundRect(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_RoundRect* cRoundRect)
{
    if (cRoundRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawRoundRect(CastToRoundRect(*cRoundRect));
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasDrawSingleCharacter(
    CJMP_Drawing_Canvas* cCanvas, const char* str, const CJMP_Drawing_Font* cFont, float x, float y)
{
    if (str == nullptr || cFont == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    size_t len = strlen(str);
    if (len == 0) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    const char* currentStr = str;
    int32_t unicode = SkUTF::NextUTF8(&currentStr, currentStr + len);
    canvas->DrawSingleCharacter(unicode, CastToFont(*cFont), x, y);
    return CJMP_DRAWING_SUCCESS;
}

void CJMP_Drawing_CanvasDrawTextBlob(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_TextBlob* cTextBlob, float x, float y)
{
    if (cTextBlob == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawTextBlob(CastToTextBlob(cTextBlob), x, y);
}

void CJMP_Drawing_CanvasClipRect(
    CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Rect* cRect, CJMP_Drawing_CanvasClipOp cClipOp, bool doAntiAlias)
{
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    if (cClipOp < CJMP_DIFFERENCE || cClipOp > CJMP_INTERSECT) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    canvas->ClipRect(CastToRect(*cRect), static_cast<ClipOp>(cClipOp), doAntiAlias);
}

void CJMP_Drawing_CanvasClipRoundRect(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_RoundRect* cRoundRect,
    CJMP_Drawing_CanvasClipOp cClipOp, bool doAntiAlias)
{
    if (cRoundRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    if (cClipOp < CJMP_DIFFERENCE || cClipOp > CJMP_INTERSECT) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    canvas->ClipRoundRect(CastToRoundRect(*cRoundRect), static_cast<ClipOp>(cClipOp), doAntiAlias);
}

void CJMP_Drawing_CanvasClipPath(
    CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Path* cPath, CJMP_Drawing_CanvasClipOp cClipOp, bool doAntiAlias)
{
    if (cPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }

    if (cClipOp < CJMP_DIFFERENCE || cClipOp > CJMP_INTERSECT) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    canvas->ClipPath(CastToPath(*cPath), static_cast<ClipOp>(cClipOp), doAntiAlias);
}

void CJMP_Drawing_CanvasRotate(CJMP_Drawing_Canvas* cCanvas, float degrees, float px, float py)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Rotate(degrees, px, py);
}

void CJMP_Drawing_CanvasTranslate(CJMP_Drawing_Canvas* cCanvas, float dx, float dy)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Translate(dx, dy);
}

void CJMP_Drawing_CanvasScale(CJMP_Drawing_Canvas* cCanvas, float sx, float sy)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Scale(sx, sy);
}

void CJMP_Drawing_CanvasSkew(CJMP_Drawing_Canvas* cCanvas, float sx, float sy)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Shear(sx, sy);
}

void CJMP_Drawing_CanvasClear(CJMP_Drawing_Canvas* cCanvas, uint32_t color)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->Clear(color);
}

int32_t CJMP_Drawing_CanvasGetWidth(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return canvas->GetWidth();
}

int32_t CJMP_Drawing_CanvasGetHeight(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    return canvas->GetHeight();
}

void CJMP_Drawing_CanvasGetLocalClipBounds(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Rect* cRect)
{
    if (cRect == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Drawing::Rect rect = canvas->GetLocalClipBounds();
    Drawing::Rect* outRect = reinterpret_cast<Drawing::Rect*>(cRect);
    *outRect = rect;
}

void CJMP_Drawing_CanvasGetTotalMatrix(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Matrix* cMatrix)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cMatrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    Matrix matrix = canvas->GetTotalMatrix();
    Matrix* outMatrix = reinterpret_cast<Matrix*>(cMatrix);
    *outMatrix = matrix;
}

void CJMP_Drawing_CanvasConcatMatrix(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Matrix* cMatrix)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cMatrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->ConcatMatrix(*reinterpret_cast<Matrix*>(cMatrix));
}

void CJMP_Drawing_CanvasDrawShadow(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Path* cPath, CJMP_Drawing_Point3D cPlaneParams,
    CJMP_Drawing_Point3D cDevLightPos, float lightRadius, uint32_t ambientColor, uint32_t spotColor,
    CJMP_Drawing_CanvasShadowFlags flag)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cPath == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (flag < CJMP_SHADOW_FLAGS_NONE || flag > CJMP_SHADOW_FLAGS_ALL) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return;
    }
    canvas->DrawShadow(*reinterpret_cast<Path*>(cPath), CastToPoint3(cPlaneParams), CastToPoint3(cDevLightPos),
        lightRadius, Color(ambientColor), Color(spotColor), static_cast<ShadowFlags>(flag));
}

void CJMP_Drawing_CanvasSetMatrix(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Matrix* matrix)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || matrix == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->SetMatrix(CastToMatrix(*matrix));
}

void CJMP_Drawing_CanvasResetMatrix(CJMP_Drawing_Canvas* cCanvas)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->ResetMatrix();
}

void CJMP_Drawing_CanvasDrawImageRectWithSrc(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Image* cImage,
    const CJMP_Drawing_Rect* src, const CJMP_Drawing_Rect* dst, const CJMP_Drawing_SamplingOptions* cSampling,
    CJMP_Drawing_SrcRectConstraint constraint)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cImage == nullptr || src == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawImageRect(CastToImage(*cImage), CastToRect(*src), CastToRect(*dst),
        cSampling ? CastToSamplingOptions(*cSampling) : Drawing::SamplingOptions(),
        static_cast<SrcRectConstraint>(constraint));
}

void CJMP_Drawing_CanvasDrawImageRect(
    CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Image* cImage, CJMP_Drawing_Rect* dst, CJMP_Drawing_SamplingOptions* cSampling)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cImage == nullptr || dst == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    canvas->DrawImageRect(CastToImage(*cImage), CastToRect(*dst),
        cSampling ? CastToSamplingOptions(*cSampling) : Drawing::SamplingOptions());
}

bool CJMP_Drawing_CanvasReadPixels(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Image_Info* cImageInfo, void* dstPixels,
    uint32_t dstRowBytes, int32_t srcX, int32_t srcY)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cImageInfo == nullptr || dstPixels == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    ImageInfo imageInfo(cImageInfo->width, cImageInfo->height, static_cast<ColorType>(cImageInfo->colorType),
        static_cast<AlphaType>(cImageInfo->alphaType));
    return canvas->ReadPixels(imageInfo, dstPixels, dstRowBytes, srcX, srcY);
}

bool CJMP_Drawing_CanvasReadPixelsToBitmap(
    CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Bitmap* cBitmap, int32_t srcX, int32_t srcY)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr || cBitmap == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return false;
    }
    return canvas->ReadPixels(CastToBitmap(*cBitmap), srcX, srcY);
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasIsClipEmpty(CJMP_Drawing_Canvas* cCanvas, bool* isClipEmpty)
{
    if (isClipEmpty == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    *isClipEmpty = canvas->IsClipEmpty();
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasGetImageInfo(CJMP_Drawing_Canvas* cCanvas, CJMP_Drawing_Image_Info* cImageInfo)
{
    if (cCanvas == nullptr || cImageInfo == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    ImageInfo imageInfo = CastToCanvas(cCanvas)->GetImageInfo();

    cImageInfo->width = imageInfo.GetWidth();
    cImageInfo->height = imageInfo.GetHeight();
    cImageInfo->colorType = static_cast<CJMP_Drawing_ColorFormat>(imageInfo.GetColorType());
    cImageInfo->alphaType = static_cast<CJMP_Drawing_AlphaFormat>(imageInfo.GetAlphaType());
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasClipRegion(
    CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Region* cRegion, CJMP_Drawing_CanvasClipOp op)
{
    if (cRegion == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }

    if (op < CJMP_DIFFERENCE || op > CJMP_INTERSECT) {
        return CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
    }
    canvas->ClipRegion(CastToRegion(*cRegion), static_cast<ClipOp>(op));
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasDrawPoint(CJMP_Drawing_Canvas* cCanvas, const CJMP_Drawing_Point2D* cPoint)
{
    if (cPoint == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }
    canvas->DrawPoint(CastToPoint(*cPoint));
    return CJMP_DRAWING_SUCCESS;
}

CJMP_Drawing_ErrorCode CJMP_Drawing_CanvasDrawColor(
    CJMP_Drawing_Canvas* cCanvas, uint32_t color, CJMP_Drawing_BlendMode cBlendMode)
{
    Canvas* canvas = CastToCanvas(cCanvas);
    if (canvas == nullptr) {
        return CJMP_DRAWING_ERROR_INVALID_PARAMETER;
    }

    if (cBlendMode < CJMP_BLEND_MODE_CLEAR || cBlendMode > CJMP_BLEND_MODE_LUMINOSITY) {
        return CJMP_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
    }

    canvas->DrawColor(color, static_cast<BlendMode>(cBlendMode));
    return CJMP_DRAWING_SUCCESS;
}