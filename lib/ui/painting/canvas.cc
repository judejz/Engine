// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/canvas.h"

#include <cmath>

#include "flutter/display_list/dl_builder.h"
#include "flutter/lib/ui/floating_point.h"
#include "flutter/lib/ui/painting/image.h"
#include "flutter/lib/ui/painting/image_filter.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/text/paragraph.h"
#include "flutter/lib/ui/tools.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "flutter/lib/ui/window/platform_configuration.h"

#include "flutter/fml/logging.h"

using tonic::ToDart;

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, Canvas);

fml::RefPtr<Canvas> Canvas::Create(PictureRecorder* recorder,
                                   const ::keels::Rect rect) {
  if (!recorder) {
    return nullptr;
  }

  fml::RefPtr<Canvas> canvas =
      fml::MakeRefCounted<Canvas>(recorder->BeginRecording(
          SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                           SafeNarrow(rect.right), SafeNarrow(rect.bottom))));
  recorder->set_canvas(canvas);
  return canvas;
}

Canvas::Canvas(sk_sp<DisplayListBuilder> builder)
    : display_list_builder_(std::move(builder)) {}

Canvas::~Canvas() {}

void Canvas::save() {
  if (display_list_builder_) {
    builder()->Save();
  }
}

void Canvas::saveLayerWithoutBounds(const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    const DlPaint* save_paint =
        paint.paint(dl_paint, kSaveLayerWithPaintFlags);
    FML_DCHECK(save_paint);
    TRACE_EVENT0("flutter", "ui.Canvas::saveLayer (Recorded)");
    builder()->SaveLayer(nullptr, save_paint);
  }
}

void Canvas::saveLayer(const ::keels::Rect& rect,
                       const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  SkRect bounds =
      SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                       SafeNarrow(rect.right), SafeNarrow(rect.bottom));
  if (display_list_builder_) {
    DlPaint dl_paint;
    const DlPaint* save_paint =
        paint.paint(dl_paint, kSaveLayerWithPaintFlags);
    FML_DCHECK(save_paint);
    TRACE_EVENT0("flutter", "ui.Canvas::saveLayer (Recorded)");
    builder()->SaveLayer(&bounds, save_paint);
  }
}

void Canvas::restore() {
  if (display_list_builder_) {
    builder()->Restore();
  }
}

int Canvas::getSaveCount() {
  if (display_list_builder_) {
    return builder()->GetSaveCount();
  } else {
    return 0;
  }
}

void Canvas::restoreToCount(int count) {
  if (display_list_builder_ && count < getSaveCount()) {
    builder()->RestoreToCount(count);
  }
}

void Canvas::translate(double dx, double dy) {
  if (display_list_builder_) {
    builder()->Translate(SafeNarrow(dx), SafeNarrow(dy));
  }
}

void Canvas::scale(double sx, double sy) {
  if (display_list_builder_) {
    builder()->Scale(SafeNarrow(sx), SafeNarrow(sy));
  }
}

void Canvas::rotate(double radians) {
  if (display_list_builder_) {
    builder()->Rotate(SafeNarrow(radians) * 180.0f / static_cast<float>(M_PI));
  }
}

void Canvas::skew(double sx, double sy) {
  if (display_list_builder_) {
    builder()->Skew(SafeNarrow(sx), SafeNarrow(sy));
  }
}

void Canvas::transform(const std::vector<double>& matrix4) {
  if (display_list_builder_) {
    // clang-format off
    builder()->TransformFullPerspective(
        SafeNarrow(matrix4[ 0]), SafeNarrow(matrix4[ 4]), SafeNarrow(matrix4[ 8]), SafeNarrow(matrix4[12]),
        SafeNarrow(matrix4[ 1]), SafeNarrow(matrix4[ 5]), SafeNarrow(matrix4[ 9]), SafeNarrow(matrix4[13]),
        SafeNarrow(matrix4[ 2]), SafeNarrow(matrix4[ 6]), SafeNarrow(matrix4[10]), SafeNarrow(matrix4[14]),
        SafeNarrow(matrix4[ 3]), SafeNarrow(matrix4[ 7]), SafeNarrow(matrix4[11]), SafeNarrow(matrix4[15]));
    // clang-format on
  }
}

std::vector<double> Canvas::getTransform() {
  std::vector<double> matrix4(16);
  if (display_list_builder_) {
    SkM44 sk_m44 = builder()->GetTransformFullPerspective();
    SkScalar m44_values[16];
    // The Float array stored by Dart Matrix4 is in column-major order
    sk_m44.getColMajor(m44_values);
    for (int i = 0; i < 16; i++) {
      matrix4[i] = m44_values[i];
    }
  }
  return matrix4;
}

void Canvas::clipRect(const ::keels::Rect& rect, int clipOp, bool doAntiAlias) {
  if (display_list_builder_) {
    builder()->ClipRect(
        SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                         SafeNarrow(rect.right), SafeNarrow(rect.bottom)),
        static_cast<DlCanvas::ClipOp>(clipOp), doAntiAlias);
  }
}

void Canvas::clipRRect(const ::keels::RRect& rrect, bool doAntiAlias) {
  ::flutter::RRect flutterRRect = keels::convertToFlutterRRect(rrect);
  if (display_list_builder_) {
    builder()->ClipRRect(flutterRRect.sk_rrect, DlCanvas::ClipOp::kIntersect,
                         doAntiAlias);
  }
}

void Canvas::clipPath(const CanvasPath* path, bool doAntiAlias) {
  if (!path) {
    Dart_ThrowException(
        ToDart("Canvas.clipPath called with non-genuine Path."));
    return;
  }
  if (display_list_builder_) {
    builder()->ClipPath(path->path(), DlCanvas::ClipOp::kIntersect,
                        doAntiAlias);
  }
}

::keels::Rect Canvas::getDestinationClipBounds() {
  ::keels::Rect rect;
  if (display_list_builder_) {
    SkRect bounds = builder()->GetDestinationClipBounds();
    return ::keels::Rect::fromLTRB(bounds.fLeft, bounds.fTop, bounds.fRight,
                                   bounds.fBottom);
  }
  return ::keels::Rect();
}

::keels::Rect Canvas::getLocalClipBounds() {
  if (display_list_builder_) {
    SkRect bounds = builder()->GetLocalClipBounds();
    return ::keels::Rect::fromLTRB(bounds.fLeft, bounds.fTop, bounds.fRight,
                                   bounds.fBottom);
  }
  return ::keels::Rect();
}

void Canvas::drawColor(int color, int blend_mode) {
  if (display_list_builder_) {
    builder()->DrawColor(DlColor(color), static_cast<DlBlendMode>(blend_mode));
  }
}

void Canvas::drawLine(const ::keels::Offset& p1,
                      const ::keels::Offset& p2,
                      const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawLineFlags);
    builder()->DrawLine(SkPoint::Make(SafeNarrow(p1.dx()), SafeNarrow(p1.dy())),
                        SkPoint::Make(SafeNarrow(p2.dx()), SafeNarrow(p2.dy())),
                        dl_paint);
  }
}

void Canvas::drawPaint(const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DLOG(INFO) << "drawPaint:"
                 << static_cast<int64_t>(kpaint.getObjects().size());
  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawPaintFlags);
    std::shared_ptr<const DlImageFilter> filter = dl_paint.getImageFilter();
    if (filter && !filter->asColorFilter()) {
      // drawPaint does an implicit saveLayer if an SkImageFilter is
      // present that cannot be replaced by an SkColorFilter.
      TRACE_EVENT0("flutter", "ui.Canvas::saveLayer (Recorded)");
    }
    builder()->DrawPaint(dl_paint);
  }
}

void Canvas::drawRect(const ::keels::Rect& rect, const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), std::optional<std::vector<uint8_t>>(
                                       kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawRectFlags);
    builder()->DrawRect(
        SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                         SafeNarrow(rect.right), SafeNarrow(rect.bottom)),
        dl_paint);
  }
}

void Canvas::drawRRect(const ::keels::RRect& rrect,
                       const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), std::optional<std::vector<uint8_t>>(
                                       kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawRRectFlags);
    builder()->DrawRRect(::keels::convertToFlutterRRect(rrect).sk_rrect,
                         dl_paint);
  }
}

void Canvas::drawDRRect(const ::keels::RRect& outer,
                        const ::keels::RRect& inner,
                        const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawDRRectFlags);
    builder()->DrawDRRect(::keels::convertToFlutterRRect(outer).sk_rrect,
                          ::keels::convertToFlutterRRect(inner).sk_rrect,
                          dl_paint);
  }
}

void Canvas::drawOval(const ::keels::Rect& rect, const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawOvalFlags);
    builder()->DrawOval(
        SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                         SafeNarrow(rect.right), SafeNarrow(rect.bottom)),
        dl_paint);
  }
}

void Canvas::drawCircle(const ::keels::Offset& c,
                        double radius,
                        const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), std::optional<std::vector<uint8_t>>(
                                       kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawCircleFlags);
    builder()->DrawCircle(SkPoint::Make(SafeNarrow(c.dx()), SafeNarrow(c.dy())),
                          SafeNarrow(radius), dl_paint);
  }
}

void Canvas::drawArc(const ::keels::Rect& rect,
                     double startAngle,
                     double sweepAngle,
                     bool useCenter,
                     const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint,
                 useCenter ? kDrawArcWithCenterFlags : kDrawArcNoCenterFlags);
    builder()->DrawArc(
        SkRect::MakeLTRB(SafeNarrow(rect.left), SafeNarrow(rect.top),
                         SafeNarrow(rect.right), SafeNarrow(rect.bottom)),
        SafeNarrow(startAngle) * 180.0f / static_cast<float>(M_PI),
        SafeNarrow(sweepAngle) * 180.0f / static_cast<float>(M_PI), useCenter,
        dl_paint);
  }
}

void Canvas::drawPath(const CanvasPath* path, const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  FML_DCHECK(paint.isNotNull());
  if (!path) {
    return;
  }
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawPathFlags);
    builder()->DrawPath(path->path(), dl_paint);
  }
}

std::string Canvas::drawImage(const CanvasImage* image,
                              ::keels::Offset offset,
                              const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  int filterQualityIndex = static_cast<int>(kpaint.getFilterQuality());

  FML_DCHECK(paint.isNotNull());
  if (!image) {
    return "Canvas.drawImage called with non-genuine Image.";
  }

  auto dl_image = image->image();
  if (!dl_image) {
    return "";
  }
  auto error = dl_image->get_error();
  if (error) {
    return error.value();
  }

  auto sampling = ImageFilter::SamplingFromIndex(filterQualityIndex);
  if (display_list_builder_) {
    DlPaint dl_paint;
    const DlPaint* opt_paint = paint.paint(dl_paint, kDrawImageWithPaintFlags);
    builder()->DrawImage(
        dl_image,
        SkPoint::Make(SafeNarrow(offset.dx()), SafeNarrow(offset.dy())),
        sampling, opt_paint);
  }
  return "";
}

std::string Canvas::drawImageRect(const CanvasImage* image,
                                  const ::keels::Rect& src_,
                                  const ::keels::Rect& dst_,
                                  const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  int filterQualityIndex = static_cast<int>(kpaint.getFilterQuality());

  FML_DCHECK(paint.isNotNull());
  if (!image) {
    return "Canvas.drawImageRect called with non-genuine Image.";
  }

  auto dl_image = image->image();
  if (!dl_image) {
    return "";
  }
  auto error = dl_image->get_error();
  if (error) {
    return error.value();
  }

  SkRect src =
      SkRect::MakeLTRB(SafeNarrow(src_.left), SafeNarrow(src_.top),
                       SafeNarrow(src_.right), SafeNarrow(src_.bottom));
  SkRect dst =
      SkRect::MakeLTRB(SafeNarrow(dst_.left), SafeNarrow(dst_.top),
                       SafeNarrow(dst_.right), SafeNarrow(dst_.bottom));
  auto sampling = ImageFilter::SamplingFromIndex(filterQualityIndex);
  if (display_list_builder_) {
    DlPaint dl_paint;
    const DlPaint* opt_paint =
        paint.paint(dl_paint, kDrawImageRectWithPaintFlags);
    builder()->DrawImageRect(dl_image, src, dst, sampling, opt_paint,
                             DlCanvas::SrcRectConstraint::kFast);
  }
  return "";
}

std::string Canvas::drawImageNine(const CanvasImage* image,
                                  const ::keels::Rect& center_,
                                  const ::keels::Rect& dst_,
                                  const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));
  int bitmapSamplingIndex = static_cast<int>(kpaint.getFilterQuality());

  FML_DCHECK(paint.isNotNull());
  if (!image) {
    return "Canvas.drawImageNine called with non-genuine Image.";
  }
  auto dl_image = image->image();
  if (!dl_image) {
    return "";
  }
  auto error = dl_image->get_error();
  if (error) {
    return error.value();
  }

  SkRect center =
      SkRect::MakeLTRB(SafeNarrow(center_.left), SafeNarrow(center_.top),
                       SafeNarrow(center_.right), SafeNarrow(center_.bottom));
  SkIRect icenter;
  center.round(&icenter);
  SkRect dst =
      SkRect::MakeLTRB(SafeNarrow(dst_.left), SafeNarrow(dst_.top),
                       SafeNarrow(dst_.right), SafeNarrow(dst_.bottom));
  auto filter = ImageFilter::FilterModeFromIndex(bitmapSamplingIndex);
  if (display_list_builder_) {
    DlPaint dl_paint;
    const DlPaint* opt_paint =
        paint.paint(dl_paint, kDrawImageNineWithPaintFlags);
    builder()->DrawImageNine(dl_image, icenter, dst, filter, opt_paint);
  }
  return "";
}

void Canvas::drawPicture(Picture* picture) {
  if (!picture) {
    return;
  }
  if (picture->display_list()) {
    if (display_list_builder_) {
      builder()->DrawDisplayList(picture->display_list());
    }
  } else {
    FML_DCHECK(false);
  }
}

void Canvas::drawParagraph(Paragraph& paragraph, const keels::Offset& offset) {
  assert(!paragraph.debugDisposed);
  assert(_offsetIsValid(offset));
  // [TODO] assert(!paragraph._needsLayout);
  paragraph.paint(this, offset.dx(), offset.dy());
}

void Canvas::drawPoints(int point_mode,
                        const ::keels::Paint& kpaint,
                        const std::vector<::keels::Offset>& points_handle) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  static_assert(sizeof(SkPoint) == sizeof(float) * 2,
                "SkPoint doesn't use floats.");

  std::vector<float> points;
  for (auto& p : points_handle) {
    points.push_back(static_cast<float>(p.dx()));
    points.push_back(static_cast<float>(p.dy()));
  }

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    switch (static_cast<DlCanvas::PointMode>(point_mode)) {
      case DlCanvas::PointMode::kPoints:
        paint.paint(dl_paint, kDrawPointsAsPointsFlags);
        break;
      case DlCanvas::PointMode::kLines:
        paint.paint(dl_paint, kDrawPointsAsLinesFlags);
        break;
      case DlCanvas::PointMode::kPolygon:
        paint.paint(dl_paint, kDrawPointsAsPolygonFlags);
        break;
    }
    builder()->DrawPoints(static_cast<DlCanvas::PointMode>(point_mode),
                          points.size(),  // SkPoints have 2 floats
                          reinterpret_cast<const SkPoint*>(points.data()),
                          dl_paint);
  }
}

void Canvas::drawVertices(const Vertices* vertices,
                          int blend_mode,
                          const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  if (!vertices) {
    return;
  }
  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    DlPaint dl_paint;
    paint.paint(dl_paint, kDrawVerticesFlags);
    builder()->DrawVertices(vertices->vertices(),
                            static_cast<DlBlendMode>(blend_mode), dl_paint);
  }
}

std::string Canvas::drawAtlas(
    CanvasImage* atlas,
    const std::vector<::keels::RSTransform>& transforms_handle,
    const std::vector<::keels::Rect>& rects_handle,
    const std::vector<::keels::Color>& colors_handle,
    int blend_mode,
    const std::optional<::keels::Rect>& cull_rect_handle,
    const ::keels::Paint& kpaint) {
  Paint paint(kpaint.getObjects(), kpaint.getData().getBuffer().empty()
                                       ? std::nullopt
                                       : std::optional<std::vector<uint8_t>>(
                                             kpaint.getData().getBuffer()));

  int filterQualityIndex = static_cast<int>(kpaint.getFilterQuality());

  if (!atlas) {
    return "Canvas.drawAtlas or Canvas.drawRawAtlas called with "
           "non-genuine Image.";
  }

  auto dl_image = atlas->image();
  auto error = dl_image->get_error();
  if (error) {
    return error.value();
  }

  static_assert(sizeof(SkRSXform) == sizeof(float) * 4,
                "SkRSXform doesn't use floats.");
  static_assert(sizeof(SkRect) == sizeof(float) * 4,
                "SkRect doesn't use floats.");

  auto sampling = ImageFilter::SamplingFromIndex(filterQualityIndex);

  FML_DCHECK(paint.isNotNull());
  if (display_list_builder_) {
    std::vector<float> transforms;
    for (auto& t : transforms_handle) {
      transforms.push_back(static_cast<float>(t.scos()));
      transforms.push_back(static_cast<float>(t.ssin()));
      transforms.push_back(static_cast<float>(t.tx()));
      transforms.push_back(static_cast<float>(t.ty()));
    }
    std::vector<float> rects;
    for (auto& r : rects_handle) {
      rects.push_back(static_cast<float>(r.left));
      rects.push_back(static_cast<float>(r.top));
      rects.push_back(static_cast<float>(r.right));
      rects.push_back(static_cast<float>(r.bottom));
    }
    std::vector<int32_t> colors;
    for (auto& c : colors_handle) {
      colors.push_back(c.getValue());
    }
    std::vector<float> cull_rect;
    if (cull_rect_handle.has_value()) {
      cull_rect = std::vector<float>{
          static_cast<float>(cull_rect_handle.value().left),
          static_cast<float>(cull_rect_handle.value().top),
          static_cast<float>(cull_rect_handle.value().right),
          static_cast<float>(cull_rect_handle.value().bottom)};
    }

    DlPaint dl_paint;
    const DlPaint* opt_paint = paint.paint(dl_paint, kDrawAtlasWithPaintFlags);
    builder()->DrawAtlas(
        dl_image, reinterpret_cast<const SkRSXform*>(transforms.data()),
        reinterpret_cast<const SkRect*>(rects.data()),
        reinterpret_cast<const DlColor*>(colors.data()),
        rects.size() / 4,  // SkRect have four floats.
        static_cast<DlBlendMode>(blend_mode), sampling,
        reinterpret_cast<const SkRect*>(cull_rect.data()), opt_paint);
  }
  return "";
}

void Canvas::drawShadow(const CanvasPath* path,
                        int color,
                        double elevation,
                        bool transparentOccluder) {
  if (!path) {
    return;
  }

  // Not using SafeNarrow because DPR will always be a relatively small number.
  const ViewportMetrics* metrics = ::keels::PlatformDispatcher::instance()
                                       .platformConfiguration()
                                       ->GetMetrics(0);
  SkScalar dpr;
  // TODO(dkwingsmt): We should support rendering shadows on non-implicit views.
  // However, currently this method has no way to get the target view ID.
  if (metrics == nullptr) {
    dpr = 1.0f;
  } else {
    dpr = static_cast<float>(metrics->device_pixel_ratio);
  }
  if (display_list_builder_) {
    // The DrawShadow mechanism results in non-public operations to be
    // performed on the canvas involving an SkDrawShadowRec. Since we
    // cannot include the header that defines that structure, we cannot
    // record an operation that it injects into an SkCanvas. To prevent
    // that situation we bypass the canvas interface and inject the
    // shadow parameters directly into the underlying DisplayList.
    // See: https://bugs.chromium.org/p/skia/issues/detail?id=12125
    builder()->DrawShadow(path->path(), DlColor(color), SafeNarrow(elevation),
                          transparentOccluder, dpr);
  }
}

void Canvas::Invalidate() {
  display_list_builder_ = nullptr;
  if (dart_wrapper()) {
    ClearDartWrapper();
  }
}

}  // namespace flutter
