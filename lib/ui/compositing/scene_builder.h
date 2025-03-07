// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef FLUTTER_LIB_UI_COMPOSITING_SCENE_BUILDER_H_
#define FLUTTER_LIB_UI_COMPOSITING_SCENE_BUILDER_H_

#include <cstdint>
#include <memory>
#include <vector>

#include "flutter/flow/layers/container_layer.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/compositing/scene.h"
#include "flutter/lib/ui/dart_wrapper.h"
#include "flutter/lib/ui/painting/color_filter.h"
#include "flutter/lib/ui/painting/engine_layer.h"
#include "flutter/lib/ui/painting/image_filter.h"
#include "flutter/lib/ui/painting/path.h"
#include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/painting/rrect.h"
#include "flutter/lib/ui/painting/shader.h"
#include "third_party/tonic/typed_data/typed_list.h"

namespace flutter {

class SceneBuilder : public RefCountedDartWrappable<SceneBuilder> {
  DEFINE_WRAPPERTYPEINFO();
  FML_FRIEND_MAKE_REF_COUNTED(SceneBuilder);

 public:
  static fml::RefPtr<SceneBuilder> Create() {
    return fml::MakeRefCounted<SceneBuilder>();
  }

  ~SceneBuilder() override;

  void pushTransformHandle(const std::vector<double>& matrix4,
                           const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushTransform(
      const std::vector<double>& matrix4,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushOffset(double dx,
                                      double dy,
                                      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushClipRect(
      double left,
      double right,
      double top,
      double bottom,
      int clipBehavior,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushClipRRect(
      const flutter::RRect& rrect,
      int clipBehavior,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushClipPath(
      const CanvasPath* path,
      int clipBehavior,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushOpacity(
      int alpha,
      double dx,
      double dy,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushColorFilter(
      const ColorFilter* color_filter,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushImageFilter(
      const ImageFilter* image_filter,
      double dx,
      double dy,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushBackdropFilter(
      ImageFilter* filter,
      int blendMode,
      const fml::RefPtr<EngineLayer>& oldLayer);

  fml::RefPtr<EngineLayer> pushShaderMask(
      Shader* shader,
      double maskRectLeft,
      double maskRectRight,
      double maskRectTop,
      double maskRectBottom,
      int blendMode,
      int filterQualityIndex,
      const fml::RefPtr<EngineLayer>& oldLayer);

  void addRetained(const fml::RefPtr<EngineLayer>& retainedLayer);

  void pop();

  void addPerformanceOverlay(uint64_t enabledOptions,
                             double left,
                             double right,
                             double top,
                             double bottom);

  void addPicture(const ::keels::Offset& offset,
                  Picture* picture,
                  bool isComplexHint = false,
                  bool willChangeHint = false);

  void addTexture(int64_t textureId,
                  const ::keels::Offset& offset = ::keels::Offset::zero,
                  double width = 0.0,
                  double height = 0.0,
                  bool freeze = false,
                  int filterQualityIndex = 1);

  void addPlatformView(int64_t viewId,
                       const ::keels::Offset& offset = ::keels::Offset::zero,
                       double width = 0.0,
                       double height = 0.0);

  void setRasterizerTracingThreshold(uint32_t frameInterval);
  void setCheckerboardRasterCacheImages(bool checkerboard);
  void setCheckerboardOffscreenLayers(bool checkerboard);

  fml::RefPtr<Scene> build();

  const std::vector<std::shared_ptr<ContainerLayer>>& layer_stack() {
    return layer_stack_;
  }

 private:
  SceneBuilder();

  void AddLayer(std::shared_ptr<Layer> layer);
  void PushLayer(std::shared_ptr<ContainerLayer> layer);
  void PopLayer();

  std::vector<std::shared_ptr<ContainerLayer>> layer_stack_;
  int rasterizer_tracing_threshold_ = 0;
  bool checkerboard_raster_cache_images_ = false;
  bool checkerboard_offscreen_layers_ = false;

  FML_DISALLOW_COPY_AND_ASSIGN(SceneBuilder);
};

}  // namespace flutter

#endif  // FLUTTER_LIB_UI_COMPOSITING_SCENE_BUILDER_H_
