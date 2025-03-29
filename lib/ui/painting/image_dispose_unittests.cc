// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#define FML_USED_ON_EMBEDDER

#include "flutter/common/task_runners.h"
#include "flutter/fml/synchronization/count_down_latch.h"
#include "flutter/fml/synchronization/waitable_event.h"
// #include "flutter/lib/rendering/layer.h"
#include "flutter/lib/ui/compositing.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/canvas.h"
#include "flutter/lib/ui/painting/image.h"
// #include "flutter/lib/ui/painting/picture.h"
#include "flutter/lib/ui/painting/picture_recorder.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/singleton_flutter_window.h"
#include "flutter/runtime/dart_vm.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"
#include "impeller/display_list/dl_image_impeller.h"

namespace flutter {
namespace testing {

class ImageDisposeTest : public ShellTest {
 public:
  // Used to wait on Dart callbacks or Shell task runner flushing
  fml::AutoResetWaitableEvent message_latch_;

  sk_sp<DisplayList> current_display_list_;
  sk_sp<DlImage> current_image_;
};

TEST_F(ImageDisposeTest, ImageReleasedAfterFrameAndDisposePictureAndLayer) {
  #ifndef KEELS_REALIZED
    GTEST_SKIP();  // TODO:
  #else
  ::keels::PlatformDispatcher::reset();
  std::function<void(::keels::Image*, ::keels::Picture*)>
      nativeCaptureImageAndPicture =
          [&](::keels::Image* image, ::keels::Picture* picture) -> void {
    ::keels::_Image* _image = image->_image.get();
    ASSERT_FALSE(_image->image()->unique());
    ASSERT_FALSE(picture->display_list()->unique());
    current_display_list_ = picture->display_list();
    current_image_ = _image->image();
  };

  Settings settings = CreateSettingsForFixture();
  fml::CountDownLatch frame_latch{2};
  settings.frame_rasterized_callback = [&frame_latch](const FrameTiming& t) {
    frame_latch.CountDown();
  };
  auto task_runner = CreateNewThread();
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           task_runner,             // raster
                           task_runner,             // ui
                           task_runner              // io
  );

  auto pumpImage = [nativeCaptureImageAndPicture, settings, task_runners,
                    this]() {
    int64_t width = 60;
    int64_t height = 60;
    std::vector<uint8_t> pixels(width * height * 4, 0xFF);
    std::promise<std::shared_ptr<::keels::Image>> promise;

    auto imageDecoderCallback =
        [&promise](std::shared_ptr<::keels::Image> img) {
          promise.set_value(img);
        };
    // decodeImageFromPixels(pixels, width, height,
    // ::keels::PixelFormat::RGBA8888,
    //                       imageDecoderCallback);
    // std::shared_ptr<::keels::Image> image = promise.get_future().get();
    fml::RefPtr<::keels::_Image> _image = ::keels::_Image::Create();
    std::shared_ptr<::keels::Image> image =
        ::keels::Image::Create(_image, width, height);
    SkBitmap bitmap;
    bitmap.allocPixels(SkImageInfo::MakeN32Premul(100, 100));
    sk_sp<SkImage> skImage = SkImages::RasterFromBitmap(bitmap);
    sk_sp<DlImage> dlImage = DlImage::Make(skImage);
    _image->set_image(dlImage);

    auto nativeFinish = [&]() { message_latch_.Signal(); };

    ::keels::FrameCallback renderBlank =
        [&image, nativeFinish](const ::keels::Duration& duration) -> void {
      image->dispose();
      auto recorder = ::keels::PictureRecorder::Create();
      auto canvas = keels::Canvas::Create(recorder);

      std::shared_ptr<::keels::Paint> paint =
          std::make_shared<::keels::Paint>();
      canvas->drawPaint(*paint);
      auto picture = recorder->endRecording();

      auto builder = keels::SceneBuilder::Create();
      auto layer = builder->pushOffset(0.0, 0.0, nullptr);
      builder->addPicture(::keels::Offset::zero, picture.get());

      auto scene = builder->build();
      ::keels::window->render(scene.get());
      scene->dispose();

      nativeFinish();
    };

    ::keels::FrameCallback renderImage =
        [&image, &nativeCaptureImageAndPicture,
         &renderBlank](const ::keels::Duration& duration) -> void {
      fml::RefPtr<::keels::PictureRecorder> recorder =
          ::keels::PictureRecorder::Create();
      fml::RefPtr<::keels::Canvas> canvas = ::keels::Canvas::Create(recorder);
      std::shared_ptr<::keels::Paint> paint =
          std::make_shared<::keels::Paint>();
      canvas->drawImage(nullptr, ::keels::Offset::zero, *paint);
      fml::RefPtr<::keels::Picture> picture = recorder->endRecording();

      fml::RefPtr<SceneBuilder> builder = flutter::SceneBuilder::Create();
      fml::RefPtr<EngineLayer> layer = builder->pushOffset(0.0, 0.0, nullptr);
      builder->addPicture(::keels::Offset::zero, picture.get());

      nativeCaptureImageAndPicture(image.get(), picture.get());

      auto scene = builder->build();
      keels::window->render(scene.get());
      scene->dispose();
      picture = nullptr;
      layer = nullptr;

      ::keels::window->setOnBeginFrame(renderBlank);
      ::keels::window->scheduleFrame();
    };

    ::keels::window->setOnBeginFrame(renderImage);
    ::keels::window->scheduleFrame();
  };

  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);
  ASSERT_TRUE(shell->IsSetup());

  SetViewportMetrics(shell.get(), 800, 600);

  shell->GetPlatformView()->NotifyCreated();

  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(pumpImage);

  shell->RunEngine(std::move(configuration), [&](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });
  message_latch_.Wait();

  ASSERT_TRUE(current_display_list_);
  ASSERT_TRUE(current_image_);

  // Wait for 2 frames to be rasterized. The 2nd frame releases resources of the
  // 1st frame.
  frame_latch.Wait();

  // Force a drain the SkiaUnrefQueue. The engine does this normally as frames
  // pump, but we force it here to make the test more deterministic.
  message_latch_.Reset();

  task_runner->PostTask([&, io_manager = shell->GetIOManager()]() {
    io_manager->GetSkiaUnrefQueue()->Drain();
    message_latch_.Signal();
  });
  message_latch_.Wait();

  if (current_display_list_) {
    EXPECT_TRUE(current_display_list_->unique());
    current_display_list_.reset();
  }

  EXPECT_TRUE(current_image_->unique());
  current_image_.reset();

  shell->GetPlatformView()->NotifyDestroyed();
  DestroyShell(std::move(shell), task_runners);

  ::keels::PlatformDispatcher::reset();
  #endif
}

}  // namespace testing
}  // namespace flutter
