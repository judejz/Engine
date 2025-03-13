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

namespace flutter {
namespace testing {

TEST_F(ShellTest, SingleFrameCodecAccuratelyReportsSize) {
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto validate_codec = [](fml::RefPtr<::keels::Codec> codec) {};

  auto finish = [message_latch]() { message_latch->Signal(); };

  auto createSingleFrameCodec = [validate_codec, finish]() {
    std::vector<uint8_t> temp(4, 100);
    std::future<fml::RefPtr<::flutter::ImmutableBuffer>> buffer =
        ::keels::ImmutableBuffer::fromUint8List(temp);
    fml::RefPtr<::keels::ImageDescriptor> descriptor = ImageDescriptor::initRaw(
        buffer.get(), 1, 1, -1,
        static_cast<int>(::keels::PixelFormat::RGBA8888));
    fml::RefPtr<::keels::Codec> codec =
        descriptor->instantiateCodec(std::nullopt, std::nullopt);
    validate_codec(codec);
    ::keels::FrameInfo info = ::keels::getNextFrame(codec.get()).get();
    info.getImage()->dispose();
    validate_codec(codec);
    descriptor->dispose();
    buffer.get()->dispose();
    finish();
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
  DestroyShell(std::move(shell), task_runners);
}

}  // namespace testing
}  // namespace flutter
