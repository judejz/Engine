// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/picture.h"

#include <functional>
#include <memory>
#include <utility>

#include "flutter/fml/make_copyable.h"
#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/display_list_deferred_image_gpu_skia.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/ui_dart_state.h"

#if IMPELLER_SUPPORTS_RENDERING
#include "flutter/lib/ui/painting/display_list_deferred_image_gpu_impeller.h"
#endif  // IMPELLER_SUPPORTS_RENDERING
#include "flutter/lib/ui/painting/display_list_image_gpu.h"
#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"
#include "third_party/tonic/dart_persistent_value.h"
#include "third_party/tonic/logging/dart_invoke.h"

namespace flutter {

std::function<void(const Picture&)> Picture::onCreate = nullptr;
std::function<void(const Picture&)> Picture::onDispose = nullptr;

fml::RefPtr<Picture> Picture::Create(sk_sp<DisplayList>&& display_list) {
  return fml::MakeRefCounted<Picture>(std::move(display_list));
}

Picture::Picture(sk_sp<DisplayList> display_list)
    : display_list_(std::move(display_list)) {}

Picture::~Picture() = default;

static sk_sp<DlImage> CreateDeferredImage(
    bool impeller,
    sk_sp<DisplayList> display_list,
    uint32_t width,
    uint32_t height,
    fml::TaskRunnerAffineWeakPtr<SnapshotDelegate> snapshot_delegate,
    fml::RefPtr<fml::TaskRunner> raster_task_runner,
    fml::RefPtr<SkiaUnrefQueue> unref_queue) {
#if IMPELLER_SUPPORTS_RENDERING
  if (impeller) {
    return DlDeferredImageGPUImpeller::Make(
        std::move(display_list), SkISize::Make(width, height),
        std::move(snapshot_delegate), std::move(raster_task_runner));
  }
#endif  // IMPELLER_SUPPORTS_RENDERING

  const SkImageInfo image_info = SkImageInfo::Make(
      width, height, kRGBA_8888_SkColorType, kPremul_SkAlphaType);
  return DlDeferredImageGPUSkia::Make(
      image_info, std::move(display_list), std::move(snapshot_delegate),
      raster_task_runner, std::move(unref_queue));
}

// static
void Picture::RasterizeToImageSync(
    sk_sp<DisplayList> display_list,
    uint32_t width,
    uint32_t height,
    std::function<void(std::shared_ptr<::keels::Image>)> raw_image_callback) {
  auto context = ::keels::PlatformDispatcher::instance().context();
  auto unref_queue = context->unref_queue;
  auto ui_task_runner = context->task_runners.GetUITaskRunner();
  auto raster_task_runner = context->task_runners.GetRasterTaskRunner();
  auto snapshot_delegate = context->snapshot_delegate;

  auto image = CanvasImage::Create();
  auto dl_image = CreateDeferredImage(
      ::keels::_impellerEnabled, std::move(display_list), width, height,
      std::move(snapshot_delegate), std::move(raster_task_runner),
      std::move(unref_queue));
  image->set_image(dl_image);
}

void Picture::dispose() {
  display_list_.reset();
}

size_t Picture::GetAllocationSize() const {
  if (display_list_) {
    return display_list_->bytes() + sizeof(Picture);
  } else {
    return sizeof(Picture);
  }
}

std::string Picture::RasterizeToImage(
    const sk_sp<DisplayList>& display_list,
    uint32_t width,
    uint32_t height,
    std::function<void(std::shared_ptr<::keels::Image>)> raw_image_callback) {
  return DoRasterizeToImage(display_list, nullptr, width, height,
                            raw_image_callback);
}

std::string Picture::RasterizeLayerTreeToImage(
    std::unique_ptr<LayerTree> layer_tree,
    std::function<void(std::shared_ptr<::keels::Image>)> raw_image_callback) {
  FML_DCHECK(layer_tree != nullptr);
  auto frame_size = layer_tree->frame_size();
  return DoRasterizeToImage(nullptr, std::move(layer_tree), frame_size.width(),
                            frame_size.height(), raw_image_callback);
}

std::string Picture::DoRasterizeToImage(
    const sk_sp<DisplayList>& display_list,
    std::unique_ptr<LayerTree> layer_tree,
    uint32_t width,
    uint32_t height,
    std::function<void(std::shared_ptr<::keels::Image>)> raw_image_callback) {
  FML_DCHECK((display_list == nullptr) != (layer_tree == nullptr));

  if (width == 0 || height == 0) {
    // TODO: Exception throw "Image dimensions are invalid.";
    return "Image dimensions are invalid.";
  }

  auto context = ::keels::PlatformDispatcher::instance().context();
  auto unref_queue = context->unref_queue;
  auto ui_task_runner = context->task_runners.GetUITaskRunner();
  auto raster_task_runner = context->task_runners.GetRasterTaskRunner();
  auto snapshot_delegate = context->snapshot_delegate;

  auto ui_task =
      // The static leak checker gets confused by the use of fml::MakeCopyable.
      // NOLINTNEXTLINE(clang-analyzer-cplusplus.NewDeleteLeaks)
      fml::MakeCopyable([raw_image_callback,
                         unref_queue](sk_sp<DlImage> image) mutable {
        if (!image) {
          raw_image_callback(nullptr);
          return;
        }

        if (!image->isUIThreadSafe()) {
          // All images with impeller textures should already be safe.
          FML_DCHECK(image->impeller_texture() == nullptr);
          image =
              DlImageGPU::Make({image->skia_image(), std::move(unref_queue)});
        }

        auto flutter_image = CanvasImage::Create();
        flutter_image->set_image(image);
        auto img = ::keels::Image::Create(flutter_image, flutter_image->width(),
                                          flutter_image->height());
        raw_image_callback(img);
      });

  fml::TaskRunner::RunNowOrPostTask(
      raster_task_runner,
      fml::MakeCopyable([ui_task_runner, snapshot_delegate, display_list, width,
                         height, ui_task,
                         layer_tree = std::move(layer_tree)]() mutable {
        auto picture_bounds = SkISize::Make(width, height);
        sk_sp<DlImage> image;
        if (layer_tree) {
          FML_DCHECK(picture_bounds == layer_tree->frame_size());
          auto display_list =
              layer_tree->Flatten(SkRect::MakeWH(width, height),
                                  snapshot_delegate->GetTextureRegistry(),
                                  snapshot_delegate->GetGrContext());

          image = snapshot_delegate->MakeRasterSnapshot(display_list,
                                                        picture_bounds);
        } else {
          image = snapshot_delegate->MakeRasterSnapshot(display_list,
                                                        picture_bounds);
        }

        fml::TaskRunner::RunNowOrPostTask(
            ui_task_runner, [ui_task, image]() { ui_task(image); });
      }));
  return "";
}

std::future<std::shared_ptr<::keels::Image>> Picture::toImage(int64_t width,
                                                              int64_t height) {
  FML_DLOG(WARNING) << "1111";
  auto promise = std::promise<std::shared_ptr<::keels::Image>>();
  auto future = promise.get_future();
  if (width <= 0 || height <= 0) {
    // TODO: throw Exception('Invalid image dimensions.');
    FML_LOG(WARNING) << "Image dimensions for scene were invalid.";
    promise.set_value(nullptr);
    return future;
  }

  if (!display_list_) {
    promise.set_value(nullptr);
    return future;
  }
  FML_DLOG(WARNING) << "1111";
  const sk_sp<DisplayList>& display_list = display_list_;
  std::unique_ptr<LayerTree> layer_tree = nullptr;
  FML_DCHECK((display_list == nullptr) != (layer_tree == nullptr));
  if (width == 0 || height == 0) {
    FML_LOG(WARNING) << "Image dimensions for scene were invalid.";
    promise.set_value(nullptr);
    return future;
  }
  FML_DLOG(WARNING) << "1111";
  auto context = ::keels::PlatformDispatcher::instance().context();
  auto unref_queue = context->unref_queue;
  // auto ui_task_runner = context->task_runners.GetUITaskRunner();
  // auto raster_task_runner = context->task_runners.GetRasterTaskRunner();
  auto& snapshot_delegate = context->snapshot_delegate;

  auto ui_task =
      fml::MakeCopyable([&promise, &unref_queue](sk_sp<DlImage> image) mutable {
        std::cout << "ui_task: " << std::this_thread::get_id() << std::endl;
        if (!image) {
          promise.set_value(nullptr);
          return;
        }
        if (!image->isUIThreadSafe()) {
          // All images with impeller textures should already be safe.
          FML_DCHECK(image->impeller_texture() == nullptr);
          image =
              DlImageGPU::Make({image->skia_image(), std::move(unref_queue)});
        }

        auto dart_image = CanvasImage::Create();
        dart_image->set_image(image);
        auto img = ::keels::Image::Create(dart_image, dart_image->width(),
                                          dart_image->height());
        promise.set_value(img);
        FML_DLOG(WARNING) << "1111";
      });
  FML_DLOG(WARNING) << "1111";
  auto rasterTask = fml::MakeCopyable([&snapshot_delegate, display_list, width,
                                       height, ui_task,
                                       layer_tree =
                                           std::move(layer_tree)]() mutable {
    FML_DLOG(WARNING) << "1111";
    SkISize picture_bounds = SkISize::Make(width, height);
    sk_sp<DlImage> image;
    FML_DLOG(WARNING) << "1111";
    if (layer_tree) {
      FML_DLOG(WARNING) << "1111";
      FML_DCHECK(picture_bounds == layer_tree->frame_size());
      FML_DLOG(WARNING) << "1111";
      sk_sp<DisplayList> display_list =
          layer_tree->Flatten(SkRect::MakeWH(width, height),
                              snapshot_delegate->GetTextureRegistry(),
                              snapshot_delegate->GetGrContext());
      FML_DLOG(WARNING) << "1111";
      image =
          snapshot_delegate->MakeRasterSnapshot(display_list, picture_bounds);
      FML_DLOG(WARNING) << "1111";
    } else {
      FML_DLOG(WARNING) << "1111";
      if (snapshot_delegate) {
        std::cout << "rasterTask: 2222" << std::endl;
      }
      image =
          snapshot_delegate->MakeRasterSnapshot(display_list, picture_bounds);
      std::cout << "rasterTask: 1111" << std::endl;
      FML_DLOG(WARNING) << "1111";
    }
    FML_DLOG(WARNING) << "1111";
    ::keels::CapsuleFuture::RunTask([ui_task, image]() { ui_task(image); },
                                    ::keels::CapsuleFuture::TaskType::UI);

    // fml::TaskRunner::RunNowOrPostTask(
    //     ui_task_runner, [ui_task, image]() { ui_task(image); });
    FML_DLOG(WARNING) << "1111";
  });
  FML_DLOG(WARNING) << "1111";
  ::keels::CapsuleFuture::RunTask(rasterTask,
                                  ::keels::CapsuleFuture::TaskType::RASTER);
  // fml::TaskRunner::RunNowOrPostTask(raster_task_runner, );
  FML_DLOG(WARNING) << "1111";
  return future;
}

std::shared_ptr<::keels::Image> Picture::toImageSync(int64_t width,
                                                     int64_t height) {
  FML_DCHECK(display_list_);
  auto context = ::keels::PlatformDispatcher::instance().context();
  auto unref_queue = context->unref_queue;
  auto raster_task_runner = context->task_runners.GetRasterTaskRunner();
  auto snapshot_delegate = context->snapshot_delegate;

  auto image = CanvasImage::Create();
  auto dl_image = CreateDeferredImage(
      ::keels::_impellerEnabled, display_list_, width, height,
      std::move(snapshot_delegate), std::move(raster_task_runner),
      std::move(unref_queue));
  image->set_image(dl_image);
  return ::keels::Image::Create(image, image->width(), image->height());
}

}  // namespace flutter
