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

namespace flutter {
namespace testing {

class ImageDisposeTest : public ShellTest {
 public:
  template <class T>
  T* GetNativePeer(Dart_Handle handle) {
    intptr_t peer = 0;
    auto native_handle = Dart_GetNativeInstanceField(
        handle, tonic::DartWrappable::kPeerIndex, &peer);
    EXPECT_FALSE(Dart_IsError(native_handle)) << Dart_GetError(native_handle);
    return reinterpret_cast<T*>(peer);
  }

  // Used to wait on Dart callbacks or Shell task runner flushing
  fml::AutoResetWaitableEvent message_latch_;

  sk_sp<DisplayList> current_display_list_;
  sk_sp<DlImage> current_image_;
};

TEST_F(ImageDisposeTest, ImageReleasedAfterFrameAndDisposePictureAndLayer) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;

  std::function<void(::keels::Image*, ::keels::Picture*)>
      nativeCaptureImageAndPicture =
          [&](::keels::Image* image, ::keels::Picture* picture) -> void {
    // auto image_handle = Dart_GetNativeArgument(args, 0);
    // auto native_image_handle =
    //     Dart_GetField(image_handle,
    //     Dart_NewStringFromCString("_image"));
    // ASSERT_FALSE(Dart_IsError(native_image_handle))
    //     << Dart_GetError(native_image_handle);
    // ASSERT_FALSE(Dart_IsNull(native_image_handle));
    // CanvasImage* image =
    // GetNativePeer<CanvasImage>(native_image_handle); Picture* picture
    // = GetNativePeer<Picture>(Dart_GetNativeArgument(args, 1));
    ASSERT_FALSE(image->_image->image()->unique());
    ASSERT_FALSE(picture->display_list()->unique());
    current_display_list_ = picture->display_list();
    current_image_ = image->_image->image();
  };

  std::function<void()> pumpImage = [nativeCaptureImageAndPicture,
                                     this]() -> void {
    int64_t width = 60;
    int64_t height = 60;
    std::vector<uint8_t> pixels(width * height * 4, 0xFF);
    std::promise<std::shared_ptr<::keels::Image>> promise;

    auto imageDecoderCallback =
        [&promise](std::shared_ptr<::keels::Image> img) {
          promise.set_value(img);
        };
    decodeImageFromPixels(pixels, width, height, ::keels::PixelFormat::RGBA8888,
                          imageDecoderCallback);
    std::shared_ptr<::keels::Image> image = promise.get_future().get();
    fml::RefPtr<Picture> picture;
    fml::RefPtr<EngineLayer> layer = ::keels::EngineLayer::MakeRetained(
        std::make_shared<flutter::ContainerLayer>());

    auto nativeFinish = [&]() { message_latch_.Signal(); };

    auto RenderBlank = [&image, &picture, &layer,
                        nativeFinish](::keels::Duration duration) {
      image->dispose();
      picture->dispose();
      layer->dispose();
      auto recorder = ::keels::PictureRecorder::Create();
      auto canvas = keels::Canvas::Create(recorder.get());

      ::keels::Paint paint;
      canvas->drawPaint(paint);
      picture = recorder->endRecording();

      auto builder = keels::SceneBuilder::Create();
      layer = builder->pushOffset(0.0, 0.0, nullptr);
      builder->addPicture(::keels::Offset::zero, picture.get());

      auto scene = builder->build();
      ::keels::window->render(scene.get());
      scene->dispose();

      nativeFinish();
    };

    auto RenderImage = [&image, &picture, &layer, nativeCaptureImageAndPicture,
                        RenderBlank](::keels::Duration duration) {
      auto recorder = flutter::PictureRecorder::Create();
      auto canvas = flutter::Canvas::Create(recorder.get());

      ::keels::Paint paint;
      canvas->drawImage(image->_image.get(), ::keels::Offset::zero, paint);
      picture = recorder->endRecording();

      auto builder = flutter::SceneBuilder::Create();
      layer = builder->pushOffset(0.0, 0.0, nullptr);
      builder->addPicture(::keels::Offset::zero, picture.get());

      nativeCaptureImageAndPicture(image.get(), picture.get());

      auto scene = builder->build();
      keels::window->render(scene.get());
      scene->dispose();

      ::keels::window->setOnBeginFrame(RenderBlank);
      ::keels::window->scheduleFrame();
    };

    ::keels::window->setOnBeginFrame(RenderImage);
    ::keels::window->scheduleFrame();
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

  // AddNativeCallback("CaptureImageAndPicture",
  //                   CREATE_NATIVE_ENTRY(native_capture_image_and_picture));
  // AddNativeCallback("Finish", CREATE_NATIVE_ENTRY(native_finish));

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

  // ASSERT_TRUE(current_display_list_);
  // ASSERT_TRUE(current_image_);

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
  ::keels::_impellerEnabled = bak;
}

}  // namespace testing
}  // namespace flutter
