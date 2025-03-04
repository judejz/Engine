// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef FLUTTER_LIB_UI_PAINTING_CANVAS_H_
#define FLUTTER_LIB_UI_PAINTING_CANVAS_H_

#include <any>
#include "flutter/display_list/dl_blend_mode.h"
#include "flutter/display_list/dl_op_flags.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/dart_wrapper.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/path.h"
#include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/painting/picture_recorder.h"
#include "flutter/lib/ui/painting/rrect.h"
#include "flutter/lib/ui/painting/vertices.h"
#include "third_party/tonic/typed_data/typed_list.h"

namespace keels {
class Paint;
class Color;
};  // namespace keels
namespace flutter {
class CanvasImage;
class Paint;
class Paragraph;

using ListObjects = std::vector<std::shared_ptr<std::any>>;
using OptionalByteData = std::optional<std::vector<uint8_t>>;
class Canvas : public RefCountedDartWrappable<Canvas>, DisplayListOpFlags {
  DEFINE_WRAPPERTYPEINFO();
  FML_FRIEND_MAKE_REF_COUNTED(Canvas);

 public:
  static fml::RefPtr<Canvas> Create(
      PictureRecorder* recorder,
      const ::keels::Rect rect = ::keels::Rect::largest);

  ~Canvas() override;

  void save();

  void saveLayerWithoutBounds(const ::keels::Paint& kpaint);

  void saveLayer(const ::keels::Rect& rect, const ::keels::Paint& paint);

  void restore();
  int getSaveCount();
  void restoreToCount(int count);

  void translate(double dx, double dy);
  void scale(double sx, double sy);
  void rotate(double radians);
  void skew(double sx, double sy);
  void transform(const std::vector<double>& matrix4);
  std::vector<double> getTransform();

  void clipRect(const ::keels::Rect& rect, int clipOp, bool doAntiAlias = true);

  void clipRRect(const ::keels::RRect& rrect, bool doAntiAlias = true);

  void clipPath(const CanvasPath* path, bool doAntiAlias = true);

  ::keels::Rect getDestinationClipBounds();

  ::keels::Rect getLocalClipBounds();

  void drawColor(int color, int blend_mode);

  void drawLine(const ::keels::Offset& p1,
                const ::keels::Offset& p2,
                const ::keels::Paint& kpaint);

  void drawPaint(const ::keels::Paint& kpaint);

  void drawRect(const ::keels::Rect& rect, const ::keels::Paint& kpaint);

  void drawRRect(const ::keels::RRect& rrect, const ::keels::Paint& kpaint);

  void drawDRRect(const ::keels::RRect& outer,
                  const ::keels::RRect& inner,
                  const ::keels::Paint& kpaint);

  void drawOval(const ::keels::Rect& rect, const ::keels::Paint& kpaint);

  void drawCircle(const ::keels::Offset& c,
                  double radius,
                  const ::keels::Paint& kpaint);

  void drawArc(const ::keels::Rect& rect,
               double startAngle,
               double sweepAngle,
               bool useCenter,
               const ::keels::Paint& kpaint);

  void drawPath(const CanvasPath* path, const ::keels::Paint& kpaint);

  std::string drawImage(const CanvasImage* image,
                        ::keels::Offset offset,
                        const ::keels::Paint& kpaint);

  std::string drawImageRect(const CanvasImage* image,
                            const ::keels::Rect& src,
                            const ::keels::Rect& dst,
                            const ::keels::Paint& kapint);

  std::string drawImageNine(const CanvasImage* image,
                            const ::keels::Rect& center,
                            const ::keels::Rect& dst,
                            const ::keels::Paint& kapint);

  void drawPicture(Picture* picture);

  void drawParagraph(Paragraph& paragraph, const keels::Offset& offset);

  // The paint argument is first for the following functions because Paint
  // unwraps a number of C++ objects. Once we create a view unto a
  // Float32List, we cannot re-enter the VM to unwrap objects. That means we
  // either need to process the paint argument first.

  void drawPoints(int point_mode,
                  const ::keels::Paint& kapint,
                  const std::vector<::keels::Offset>& points);

  void drawVertices(const Vertices* vertices,
                    int blend_mode,
                    const ::keels::Paint& kapint);

  std::string drawAtlas(
      CanvasImage* atlas,
      const std::vector<::keels::RSTransform>& transforms_handle,
      const std::vector<::keels::Rect>& rects_handle,
      const std::vector<::keels::Color>& colors_handle,
      int blend_mode,
      const std::optional<::keels::Rect>& cull_rect_handle,
      const ::keels::Paint& kapint);

  void drawShadow(const CanvasPath* path,
                  int color,
                  double elevation,
                  bool transparentOccluder);

  void Invalidate();

  DisplayListBuilder* builder() { return display_list_builder_.get(); }

 private:
  explicit Canvas(sk_sp<DisplayListBuilder> builder);

  sk_sp<DisplayListBuilder> display_list_builder_;
};

}  // namespace flutter

#endif  // FLUTTER_LIB_UI_PAINTING_CANVAS_H_
