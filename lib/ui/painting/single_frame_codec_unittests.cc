// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/single_frame_codec.h"

#include <memory>

#include "flutter/common/task_runners.h"
#include "flutter/fml/synchronization/waitable_event.h"
#include "flutter/runtime/dart_vm.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"
#include "fml/make_copyable.h"

namespace flutter {
namespace testing {

TEST_F(ShellTest, SingleFrameCodecAccuratelyReportsSize) {
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();
  auto validateCodec = [](fml::RefPtr<::keels::Codec> codec) {
    ASSERT_TRUE(codec);
  };
  auto createSingleFrameCodec = [&message_latch, validateCodec]() {
    std::vector<uint8_t> temp(4, 100);
    fml::RefPtr<::flutter::ImmutableBuffer> buffer =
        ::keels::ImmutableBuffer::Create(temp.size());
    fml::RefPtr<::keels::ImageDescriptor> descriptor =
        ::keels::ImageDescriptor::initRaw(
            buffer, 1, 1, -1, static_cast<int>(::keels::PixelFormat::RGBA8888));
    fml::RefPtr<::keels::Codec> codec =
        descriptor->instantiateCodec(std::nullopt, std::nullopt);
    validateCodec(codec);
    // std::future<::keels::FrameInfo> infoFuture =
    //     std::async(std::launch::async,
    //                [codec]() { return ::keels::getNextFrame(codec).get(); });
    std::cout << "SingleFrameCodecAccuratelyReportsSize" << std::endl;
    std::future<::keels::FrameInfo> infoFuture = ::keels::getNextFrame(codec);
    std::cout << "SingleFrameCodecAccuratelyReportsSize" << std::endl;
    ::keels::FrameInfo info = infoFuture.get();
    info.getImage()->dispose();
    validateCodec(codec);
    codec->dispose();
    descriptor->dispose();
    buffer->dispose();
    std::cout << "SingleFrameCodecAccuratelyReportsSize:end" << std::endl;
    message_latch->Signal();
  };

  Settings settings = CreateSettingsForFixture();
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(createSingleFrameCodec);
  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch->Wait();
  std::cout << "finish" << std::endl;
  DestroyShell(std::move(shell), task_runners);
  std::cout << "finish" << std::endl;
  ::keels::PlatformDispatcher::reset();
}

}  // namespace testing
}  // namespace flutter
