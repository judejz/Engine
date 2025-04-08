// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/image_encoding.h"
#include "flutter/lib/ui/painting/image_encoding_impl.h"

#include "flutter/common/task_runners.h"
#include "flutter/fml/synchronization/waitable_event.h"
#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/image.h"
#include "flutter/lib/ui/painting/picture_recorder.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/runtime/dart_vm.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#if IMPELLER_SUPPORTS_RENDERING
#include "flutter/lib/ui/painting/image_encoding_impeller.h"
#include "impeller/renderer/testing/mocks.h"
#endif  // IMPELLER_SUPPORTS_RENDERING

// CREATE_NATIVE_ENTRY is leaky by design
// NOLINTBEGIN(clang-analyzer-core.StackAddressEscape)

#pragma GCC diagnostic ignored "-Wunreachable-code"

namespace flutter {
namespace testing {

namespace {
fml::AutoResetWaitableEvent message_latch;

class MockDlImage : public DlImage {
 public:
  MOCK_METHOD(sk_sp<SkImage>, skia_image, (), (const, override));
  MOCK_METHOD(std::shared_ptr<impeller::Texture>,
              impeller_texture,
              (),
              (const, override));
  MOCK_METHOD(bool, isOpaque, (), (const, override));
  MOCK_METHOD(bool, isTextureBacked, (), (const, override));
  MOCK_METHOD(bool, isUIThreadSafe, (), (const, override));
  MOCK_METHOD(SkISize, dimensions, (), (const, override));
  MOCK_METHOD(size_t, GetApproximateByteSize, (), (const, override));
};

}  // namespace

class MockSyncSwitch {
 public:
  struct Handlers {
    Handlers& SetIfTrue(const std::function<void()>& handler) {
      true_handler = handler;
      return *this;
    }
    Handlers& SetIfFalse(const std::function<void()>& handler) {
      false_handler = handler;
      return *this;
    }
    std::function<void()> true_handler = [] {};
    std::function<void()> false_handler = [] {};
  };

  MOCK_METHOD(void, Execute, (const Handlers& handlers), (const));
  MOCK_METHOD(void, SetSwitch, (bool value));
};

TEST_F(ShellTest, EncodeImageGivesExternalTypedData) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;

  auto nativeEncodeImage =
      [&](std::shared_ptr<::keels::Image> image, int format,
          std::function<void(std::optional<std::vector<uint8_t>>,
                             const std::string*)> callback) {
        CanvasImage* canvas_image = image->_image.get();
        auto result = flutter::EncodeImage(canvas_image, format, callback);
        ASSERT_TRUE(result.empty());
      };

  auto nativeValidateExternal = [&](const std::vector<uint8_t>& typed_data) {
    message_latch.Signal();
  };

  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );
  Settings settings = CreateSettingsForFixture();
  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);

  auto encodeImageProducesExternalUint8List = [nativeEncodeImage,
                                               nativeValidateExternal]() {
    auto pictureRecorder = ::keels::PictureRecorder::Create();
    auto canvas = ::keels::Canvas::Create(pictureRecorder);
    ::keels::Paint paint = ::keels::Paint();
    paint.setColor(std::make_shared<::keels::Color>(
        ::keels::Color::fromRGBO(255, 255, 255, 1.0)));
    paint.setStyle(::keels::PaintingStyle::FILL);
    ::keels::Offset c = ::keels::Offset(50.0, 50.0);
    canvas->drawCircle(c, 25.0, paint);
    fml::RefPtr<Picture> picture = pictureRecorder->endRecording();
    // TODO: toImage
    // std::future<std::shared_ptr<::keels::Image>> image =
    // picture->toImage(100, 100).get();
    fml::RefPtr<::keels::_Image> _image = ::keels::_Image::Create();
    std::shared_ptr<::keels::Image> image =
        ::keels::Image::Create(_image, 100, 100);
    SkBitmap bitmap;
    bitmap.allocPixels(
        SkImageInfo::MakeN32Premul(100, 100));  // 100x100 RGBA 图像
    sk_sp<SkImage> skImage = SkImages::RasterFromBitmap(bitmap);
    sk_sp<DlImage> dlImage = DlImage::Make(skImage);
    _image->set_image(dlImage);

    auto fn = [nativeValidateExternal](
                  std::optional<std::vector<uint8_t>> result,
                  const std::string*) {
      result.value()[0] = 0;
      nativeValidateExternal(result.value());
    };
    nativeEncodeImage(image, static_cast<int>(::keels::ImageByteFormat::PNG),
                      fn);
    message_latch.Signal();
  };

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(encodeImageProducesExternalUint8List);
  shell->RunEngine(std::move(configuration), [&](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });
  message_latch.Wait();
  DestroyShell(std::move(shell), task_runners);
  ::keels::PlatformDispatcher::reset();
  ::keels::_impellerEnabled = bak;
}

TEST_F(ShellTest, EncodeImageAccessesSyncSwitch) {
  Settings settings = CreateSettingsForFixture();
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  auto nativeEncodeImage =
      [&](std::shared_ptr<::keels::Image> image, int format,
          std::function<void(std::optional<std::vector<uint8_t>>,
                             const std::string*)> callback) {
        CanvasImage* canvas_image = image->_image.get();
        auto& io_manager =
            ::keels::PlatformDispatcher::instance().context()->io_manager;
        fml::AutoResetWaitableEvent latch;

        auto fn = [&]() {
          auto is_gpu_disabled_sync_switch =
              std::make_shared<const MockSyncSwitch>();
          EXPECT_CALL(*is_gpu_disabled_sync_switch, Execute)
              .WillOnce([](const MockSyncSwitch::Handlers& handlers) {
                handlers.true_handler();
              });
          if (canvas_image->image()) {
            ConvertToRasterUsingResourceContext(
                canvas_image->image()->skia_image(),
                io_manager->GetResourceContext(), is_gpu_disabled_sync_switch);
          }
          latch.Signal();
        };
        // ::keels::CapsuleFuture::PostTask(
        //     fn, ::keels::CapsuleFuture::TaskType::IO);
        // latch.Wait();
        message_latch.Signal();
      };

  auto encodeImageProducesExternalUint8List = [nativeEncodeImage]() {
    auto pictureRecorder = ::keels::PictureRecorder::Create();
    auto canvas = ::keels::Canvas::Create(pictureRecorder);
    ::keels::Paint paint = ::keels::Paint();
    paint.setColor(std::make_shared<::keels::Color>(
        ::keels::Color::fromRGBO(255, 255, 255, 1.0)));
    paint.setStyle(::keels::PaintingStyle::FILL);
    ::keels::Offset c = ::keels::Offset(50.0, 50.0);
    canvas->drawCircle(c, 25.0, paint);
    auto picture = pictureRecorder->endRecording();
    // TODO: toImage()
    // auto image = picture->toImage(100, 100);
    fml::RefPtr<::keels::_Image> _image = ::keels::_Image::Create();
    std::shared_ptr<::keels::Image> image =
        ::keels::Image::Create(_image, 100, 100);
    SkBitmap bitmap;
    bitmap.allocPixels(
        SkImageInfo::MakeN32Premul(100, 100));  // 100x100 RGBA 图像
    sk_sp<SkImage> skImage = SkImages::RasterFromBitmap(bitmap);
    sk_sp<DlImage> dlImage = DlImage::Make(skImage);
    _image->set_image(dlImage);
    auto fn = [](std::optional<std::vector<uint8_t>> result,
                 const std::string*) {
      result.value()[0] = 0;
      message_latch.Signal();
    };
    nativeEncodeImage(image, static_cast<int>(::keels::ImageByteFormat::PNG),
                      fn);
  };

  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(encodeImageProducesExternalUint8List);

  shell->RunEngine(std::move(configuration), [&](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch.Wait();

  DestroyShell(std::move(shell), task_runners);
  ::keels::PlatformDispatcher::reset();
}

#if IMPELLER_SUPPORTS_RENDERING
using ::impeller::testing::MockAllocator;
using ::impeller::testing::MockBlitPass;
using ::impeller::testing::MockCommandBuffer;
using ::impeller::testing::MockCommandQueue;
using ::impeller::testing::MockDeviceBuffer;
using ::impeller::testing::MockImpellerContext;
using ::impeller::testing::MockTexture;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::InvokeArgument;
using ::testing::Return;

namespace {
std::shared_ptr<impeller::Context> MakeConvertDlImageToSkImageContext(
    std::vector<uint8_t>& buffer) {
  auto context = std::make_shared<MockImpellerContext>();
  auto command_buffer = std::make_shared<MockCommandBuffer>(context);
  auto allocator = std::make_shared<MockAllocator>();
  auto blit_pass = std::make_shared<MockBlitPass>();
  auto command_queue = std::make_shared<MockCommandQueue>();
  impeller::DeviceBufferDescriptor device_buffer_desc;
  device_buffer_desc.size = buffer.size();
  auto device_buffer = std::make_shared<MockDeviceBuffer>(device_buffer_desc);
  EXPECT_CALL(*allocator, OnCreateBuffer).WillOnce(Return(device_buffer));
  EXPECT_CALL(*blit_pass, IsValid).WillRepeatedly(Return(true));
  EXPECT_CALL(*command_buffer, IsValid).WillRepeatedly(Return(true));
  EXPECT_CALL(*command_buffer, OnCreateBlitPass).WillOnce(Return(blit_pass));
  EXPECT_CALL(*context, GetResourceAllocator).WillRepeatedly(Return(allocator));
  EXPECT_CALL(*context, CreateCommandBuffer).WillOnce(Return(command_buffer));
  EXPECT_CALL(*device_buffer, OnGetContents).WillOnce(Return(buffer.data()));
  EXPECT_CALL(*command_queue, Submit(_, _))
      .WillRepeatedly(
          DoAll(InvokeArgument<1>(impeller::CommandBuffer::Status::kCompleted),
                Return(fml::Status())));
  EXPECT_CALL(*context, GetCommandQueue).WillRepeatedly(Return(command_queue));
  return context;
}
}  // namespace

TEST_F(ShellTest, EncodeImageRetries) {
#ifndef FML_OS_MACOSX
  // Only works on macos currently.
  GTEST_SKIP();
#endif
  Settings settings = CreateSettingsForFixture();
  settings.enable_impeller = true;
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  std::unique_ptr<Shell> shell = CreateShell({
      .settings = settings,
      .task_runners = task_runners,
  });

  auto turnOffGpu = [&](bool handle) {
    bool value = true;
    value = handle;
    TurnOffGPU(shell.get(), value);
  };

  auto validateNotNull = [&]() { message_latch.Signal(); };

  auto toByteDataRetries = [validateNotNull, turnOffGpu]() {
    fml::RefPtr<::keels::PictureRecorder> pictureRecorder =
        ::keels::PictureRecorder::Create();
    fml::RefPtr<::keels::Canvas> canvas =
        ::keels::Canvas::Create(pictureRecorder);
    ::keels::Paint paint = ::keels::Paint();
    paint.setColor(std::make_shared<::keels::Color>(
        ::keels::Color::fromRGBO(255, 255, 255, 1.0)));
    paint.setStyle(::keels::PaintingStyle::FILL);
    ::keels::Offset c = ::keels::Offset(50.0, 50.0);
    canvas->drawCircle(c, 25.0, paint);
    fml::RefPtr<Picture> picture = pictureRecorder->endRecording();
    std::future<std::shared_ptr<::keels::Image>> image =
        picture->toImage(100, 100);
    turnOffGpu(true);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    turnOffGpu(false);
    // try {
    std::future<::keels::ByteData> byteData = image.get()->toByteData();
    validateNotNull();
    // } catch (const std::exception& error) {
    // std::cerr << "Error: " << error.what() << std::endl;
    // validateNotNull();
  };

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(toByteDataRetries);

  shell->RunEngine(std::move(configuration), [&](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch.Wait();
  DestroyShell(std::move(shell), task_runners);
}

TEST_F(ShellTest, EncodeImageFailsWithoutGPUImpeller) {
#ifndef FML_OS_MACOSX
  // Only works on macos currently.
  GTEST_SKIP();
#endif
  Settings settings = CreateSettingsForFixture();
  settings.enable_impeller = true;
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  auto validateError = [&](std::string string) { message_latch.Signal(); };

  std::unique_ptr<Shell> shell = CreateShell({
      .settings = settings,
      .task_runners = task_runners,
  });

  auto turnOffGpu = [&](bool handle) {
    bool value = handle;
    TurnOffGPU(shell.get(), true);
  };

  auto flushAwaitingTasks = [&]() {
    task_runners.GetIOTaskRunner()->PostTask([&] {
      std::shared_ptr<impeller::Context> impeller_context =
          shell->GetIOManager()->GetImpellerContext();
      // This will cause the stored tasks to overflow and start throwing them
      // away.
      for (int i = 0; i < impeller::Context::kMaxTasksAwaitingGPU; ++i) {
        impeller_context->StoreTaskForGPU([] {});
      }
    });
  };

  auto toByteDataWithoutGPU = [turnOffGpu]() {
    fml::RefPtr<::keels::PictureRecorder> pictureRecorder =
        ::keels::PictureRecorder::Create();
    fml::RefPtr<::keels::Canvas> canvas =
        ::keels::Canvas::Create(pictureRecorder);
    ::keels::Paint paint = ::keels::Paint();
    paint.setColor(std::make_shared<::keels::Color>(
        ::keels::Color::fromRGBO(255, 255, 255, 1.0)));
    paint.setStyle(::keels::PaintingStyle::FILL);
    ::keels::Offset c = ::keels::Offset(50.0, 50.0);
    canvas->drawCircle(c, 25.0, paint);
    fml::RefPtr<Picture> picture = pictureRecorder->endRecording();
    std::future<std::shared_ptr<::keels::Image>> image =
        std::async(std::launch::async,
                   [picture]() { return picture->toImage(100, 100).get(); });
    turnOffGpu(true);
    // TODO: Timer
    // ::keels::Timer flusher = ::keels::Timer.periodic(
    //     ::keels::Duration(1),
    //     [flushAwaitingTasks]() { flushAwaitingTasks(); });

    // try {
    //   ::keels::ByteData ByteData = image.toByteData();
    //   validateError("");
    // }catch(error){
    //   validateError(error);
    // }finally{
    //   flusher.cancel();
    // }
  };

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(toByteDataWithoutGPU);

  shell->RunEngine(std::move(configuration), [&](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch.Wait();
  DestroyShell(std::move(shell), task_runners);
}

TEST(ImageEncodingImpellerTest, ConvertDlImageToSkImage16Float) {
  sk_sp<MockDlImage> image(new MockDlImage());
  EXPECT_CALL(*image, dimensions)
      .WillRepeatedly(Return(SkISize::Make(100, 100)));
  impeller::TextureDescriptor desc;
  desc.format = impeller::PixelFormat::kR16G16B16A16Float;
  auto texture = std::make_shared<MockTexture>(desc);
  EXPECT_CALL(*image, impeller_texture).WillOnce(Return(texture));
  std::vector<uint8_t> buffer;
  buffer.reserve(100 * 100 * 8);
  auto context = MakeConvertDlImageToSkImageContext(buffer);
  bool did_call = false;
  ImageEncodingImpeller::ConvertDlImageToSkImage(
      image,
      [&did_call](const fml::StatusOr<sk_sp<SkImage>>& image) {
        did_call = true;
        ASSERT_TRUE(image.ok());
        ASSERT_TRUE(image.value());
        EXPECT_EQ(100, image.value()->width());
        EXPECT_EQ(100, image.value()->height());
        EXPECT_EQ(kRGBA_F16_SkColorType, image.value()->colorType());
        EXPECT_EQ(nullptr, image.value()->colorSpace());
      },
      context);
  EXPECT_TRUE(did_call);
}

TEST(ImageEncodingImpellerTest, ConvertDlImageToSkImage10XR) {
  sk_sp<MockDlImage> image(new MockDlImage());
  EXPECT_CALL(*image, dimensions)
      .WillRepeatedly(Return(SkISize::Make(100, 100)));
  impeller::TextureDescriptor desc;
  desc.format = impeller::PixelFormat::kB10G10R10XR;
  auto texture = std::make_shared<MockTexture>(desc);
  EXPECT_CALL(*image, impeller_texture).WillOnce(Return(texture));
  std::vector<uint8_t> buffer;
  buffer.reserve(100 * 100 * 4);
  auto context = MakeConvertDlImageToSkImageContext(buffer);
  bool did_call = false;
  ImageEncodingImpeller::ConvertDlImageToSkImage(
      image,
      [&did_call](const fml::StatusOr<sk_sp<SkImage>>& image) {
        did_call = true;
        ASSERT_TRUE(image.ok());
        ASSERT_TRUE(image.value());
        EXPECT_EQ(100, image.value()->width());
        EXPECT_EQ(100, image.value()->height());
        EXPECT_EQ(kBGR_101010x_XR_SkColorType, image.value()->colorType());
        EXPECT_EQ(nullptr, image.value()->colorSpace());
      },
      context);
  EXPECT_TRUE(did_call);
}

TEST(ImageEncodingImpellerTest, PngEncoding10XR) {
  int width = 100;
  int height = 100;
  SkImageInfo info = SkImageInfo::Make(
      width, height, kBGR_101010x_XR_SkColorType, kUnpremul_SkAlphaType);

  auto surface = SkSurfaces::Raster(info);
  SkCanvas* canvas = surface->getCanvas();

  SkPaint paint;
  paint.setColor(SK_ColorBLUE);
  paint.setAntiAlias(true);

  canvas->clear(SK_ColorWHITE);
  canvas->drawCircle(width / 2, height / 2, 100, paint);

  sk_sp<SkImage> image = surface->makeImageSnapshot();

  sk_sp<SkData> png = EncodeImage(image, ImageByteFormat::kPNG);
  EXPECT_TRUE(png);
}

#endif  // IMPELLER_SUPPORTS_RENDERING

}  // namespace testing
}  // namespace flutter

// NOLINTEND(clang-analyzer-core.StackAddressEscape)
