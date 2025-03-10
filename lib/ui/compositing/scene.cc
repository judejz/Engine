// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/compositing/scene.h"

#include "flutter/fml/trace_event.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/display_list_deferred_image_gpu_skia.h"
#include "flutter/lib/ui/painting/image.h"
#include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "flutter/lib/ui/window/platform_configuration.h"

#if IMPELLER_SUPPORTS_RENDERING
#include "flutter/lib/ui/painting/display_list_deferred_image_gpu_impeller.h"
#endif  // IMPELLER_SUPPORTS_RENDERING
#include "third_party/skia/include/core/SkImageInfo.h"
#include "third_party/skia/include/core/SkSurface.h"
#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, Scene);

fml::RefPtr<Scene> Scene::create(std::shared_ptr<flutter::Layer> rootLayer,
                                 uint32_t rasterizerTracingThreshold,
                                 bool checkerboardRasterCacheImages,
                                 bool checkerboardOffscreenLayers) {
  auto scene = fml::MakeRefCounted<Scene>(
      std::move(rootLayer), rasterizerTracingThreshold,
      checkerboardRasterCacheImages, checkerboardOffscreenLayers);
  return scene;
}

Scene::Scene(std::shared_ptr<flutter::Layer> rootLayer,
             uint32_t rasterizerTracingThreshold,
             bool checkerboardRasterCacheImages,
             bool checkerboardOffscreenLayers) {
  layer_tree_config_.root_layer = std::move(rootLayer);
  layer_tree_config_.rasterizer_tracing_threshold = rasterizerTracingThreshold;
  layer_tree_config_.checkerboard_raster_cache_images =
      checkerboardRasterCacheImages;
  layer_tree_config_.checkerboard_offscreen_layers =
      checkerboardOffscreenLayers;
}

Scene::~Scene() {}

bool Scene::valid() {
  return layer_tree_config_.root_layer != nullptr;
}

void Scene::dispose() {
  layer_tree_config_.root_layer.reset();
}

fml::RefPtr<CanvasImage> Scene::toImageSync(uint32_t width, uint32_t height) {
  if (!valid()) {
    return nullptr;
  }
  return Scene::RasterizeToImage(width, height);
}

std::future<std::shared_ptr<::keels::Image>> Scene::toImage(uint32_t width,
                                                            uint32_t height) {
  TRACE_EVENT0("flutter", "Scene::toImage");
  std::promise<std::shared_ptr<::keels::Image>> promise;
  std::future<std::shared_ptr<::keels::Image>> future = promise.get_future();
  if (!valid()) {
    // TODO: Exception  "Scene has been disposed."
    return future;
  }

  auto context = ::keels::PlatformDispatcher::instance().context();
  auto unref_queue = context->unref_queue;
  auto ui_task_runner = context->task_runners.GetUITaskRunner();
  auto raster_task_runner = context->task_runners.GetRasterTaskRunner();
  auto snapshot_delegate = context->snapshot_delegate;

  std::function<void(std::shared_ptr<::keels::Image>)> raw_image_callback = [&promise](std::shared_ptr<::keels::Image> image) {
    promise.set_value(image);
  };
  Picture::RasterizeLayerTreeToImage(BuildLayerTree(width, height),
                                     raw_image_callback);
  return future;
}

static sk_sp<DlImage> CreateDeferredImage(
    bool impeller,
    std::unique_ptr<LayerTree> layer_tree,
    fml::TaskRunnerAffineWeakPtr<SnapshotDelegate> snapshot_delegate,
    fml::RefPtr<fml::TaskRunner> raster_task_runner,
    fml::RefPtr<SkiaUnrefQueue> unref_queue) {
#if IMPELLER_SUPPORTS_RENDERING
  if (impeller) {
    return DlDeferredImageGPUImpeller::Make(std::move(layer_tree),
                                            std::move(snapshot_delegate),
                                            std::move(raster_task_runner));
  }
#endif  // IMPELLER_SUPPORTS_RENDERING

  const auto& frame_size = layer_tree->frame_size();
  const SkImageInfo image_info =
      SkImageInfo::Make(frame_size.width(), frame_size.height(),
                        kRGBA_8888_SkColorType, kPremul_SkAlphaType);
  return DlDeferredImageGPUSkia::MakeFromLayerTree(
      image_info, std::move(layer_tree), std::move(snapshot_delegate),
      raster_task_runner, std::move(unref_queue));
}

fml::RefPtr<CanvasImage> Scene::RasterizeToImage(uint32_t width,
                                                 uint32_t height) {
  auto ctx = ::keels::PlatformDispatcher::instance().context();

  auto unref_queue = ctx->unref_queue;
  auto snapshot_delegate = ctx->snapshot_delegate;
  auto raster_task_runner = ctx->task_runners.GetRasterTaskRunner();

  auto image = CanvasImage::Create();
  auto dl_image = CreateDeferredImage(
      ::keels::_impellerEnabled, BuildLayerTree(width, height),
      std::move(snapshot_delegate), std::move(raster_task_runner),
      std::move(unref_queue));
  image->set_image(dl_image);
  return image;
}

std::unique_ptr<flutter::LayerTree> Scene::takeLayerTree(uint64_t width,
                                                         uint64_t height) {
  return BuildLayerTree(width, height);
}

std::unique_ptr<LayerTree> Scene::BuildLayerTree(uint32_t width,
                                                 uint32_t height) {
  if (!valid()) {
    return nullptr;
  }
  return std::make_unique<LayerTree>(layer_tree_config_,
                                     SkISize::Make(width, height));
}

}  // namespace flutter
