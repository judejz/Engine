// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/path.h"

#include <memory>

#include "flutter/common/task_runners.h"
#include "flutter/fml/synchronization/waitable_event.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/runtime/dart_vm.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"

namespace flutter {
namespace testing {

TEST_F(ShellTest, PathVolatilityOldPathsBecomeNonVolatile) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto native_validate_path = [message_latch](fml::RefPtr<::keels::Path> path) {
    EXPECT_TRUE(path);
    EXPECT_TRUE(path->path().isVolatile());
    FML_DLOG(WARNING) << "3333";
    std::shared_ptr<VolatilePathTracker> tracker =
        ::keels::PlatformDispatcher::instance()
            .context()
            ->volatile_path_tracker;
    FML_DLOG(WARNING) << "3333";
    EXPECT_TRUE(tracker);
    FML_DLOG(WARNING) << "3333";
    for (int i = 0; i < VolatilePathTracker::kFramesOfVolatility; i++) {
      EXPECT_TRUE(path->path().isVolatile());
      tracker->OnFrame();
    }
    FML_DLOG(WARNING) << "3333";
    EXPECT_FALSE(path->path().isVolatile());
    FML_DLOG(WARNING) << "3333";
    message_latch->Signal();
  };

  auto createPath = [native_validate_path]() {
    FML_DLOG(WARNING) << "3333";
    fml::RefPtr<::keels::Path> path = ::keels::Path::Create();
    FML_DLOG(WARNING) << "3333";
    path->lineTo(10, 10);
    FML_DLOG(WARNING) << "3333";
    native_validate_path(path);
    FML_DLOG(WARNING) << "3333";
    auto task = [&path](const ::keels::Duration& duration =
                            ::keels::Duration(100)) { path->lineTo(100, 100); };
    FML_DLOG(WARNING) << "3333";
    ::keels::CapsuleFuture::PostTask(
        task, ::keels::CapsuleFuture::TaskType::PLATFORM);
    FML_DLOG(WARNING) << "3333";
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
  configuration.SetCapsulePoint(createPath);
  FML_DLOG(WARNING) << "3333";
  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });
  FML_DLOG(WARNING) << "3333";
  message_latch->Wait();
  FML_DLOG(WARNING) << "3333";
  DestroyShell(std::move(shell), task_runners);
  FML_DLOG(WARNING) << "3333";
  ::keels::PlatformDispatcher::reset();
  ::keels::_impellerEnabled = bak;
}

TEST_F(ShellTest, PathVolatilityGCRemovesPathFromTracker) {
  static_assert(VolatilePathTracker::kFramesOfVolatility > 1);
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto native_validate_path =
      [message_latch](fml::RefPtr<::keels::Path> origin) {
        flutter::CanvasPath* path = origin.get();
        EXPECT_TRUE(path);
        EXPECT_TRUE(path->path().isVolatile());
        std::shared_ptr<VolatilePathTracker> tracker =
            ::keels::PlatformDispatcher::instance()
                .context()
                ->volatile_path_tracker;
        EXPECT_TRUE(tracker);
        EXPECT_EQ(GetLiveTrackedPathCount(tracker), 1ul);
        EXPECT_TRUE(path->path().isVolatile());

        tracker->OnFrame();
        EXPECT_EQ(GetLiveTrackedPathCount(tracker), 1ul);
        EXPECT_TRUE(path->path().isVolatile());

        message_latch->Signal();
      };

  auto createPath = [native_validate_path, message_latch]() {
    fml::RefPtr<::keels::Path> path = ::keels::Path::Create();
    path->lineTo(10, 10);
    native_validate_path(path);
    FML_DLOG(WARNING) << "3333";
    // message_latch->Wait();
    FML_DLOG(WARNING) << "3333";
    ::keels::CapsuleFuture::PostTask(
        [&path, message_latch](const ::keels::Duration& duration =
                                   ::keels::Duration(100)) {
          path->lineTo(100, 100);
        },
        ::keels::CapsuleFuture::TaskType::PLATFORM);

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
  configuration.SetCapsulePoint(createPath);

  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
    std::shared_ptr<VolatilePathTracker> tracker =
        ::keels::PlatformDispatcher::instance()
            .context()
            ->volatile_path_tracker;
    EXPECT_EQ(GetLiveTrackedPathCount(tracker), 0ul);
  });

  message_latch->Wait();

  DestroyShell(std::move(shell), task_runners);
}

// Screen diffing tests use deterministic rendering. Allowing a path to be
// volatile or not for an individual frame can result in minor pixel differences
// that cause the test to fail.
// If deterministic rendering is enabled, the tracker should be disabled and
// paths should always be non-volatile.
TEST_F(ShellTest, DeterministicRenderingDisablesPathVolatility) {
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto native_validate_path = [message_latch](fml::RefPtr<::keels::Path> path) {
    EXPECT_TRUE(path);
    EXPECT_FALSE(path->path().isVolatile());
    std::shared_ptr<VolatilePathTracker> tracker =
        ::keels::PlatformDispatcher::instance()
            .context()
            ->volatile_path_tracker;
    EXPECT_TRUE(tracker);
    EXPECT_FALSE(tracker->enabled());

    for (int i = 0; i < VolatilePathTracker::kFramesOfVolatility; i++) {
      tracker->OnFrame();
      EXPECT_FALSE(path->path().isVolatile());
    }
    EXPECT_FALSE(path->path().isVolatile());
    message_latch->Signal();
  };

  auto createPath = [native_validate_path]() {
    fml::RefPtr<::keels::Path> path = ::keels::Path::Create();
    path->lineTo(10, 10);
    native_validate_path(path);
    ::keels::CapsuleFuture::PostTask(
        [&path](const ::keels::Duration& duration = ::keels::Duration(100)) {
          path->lineTo(100, 100);
        },
        ::keels::CapsuleFuture::TaskType::PLATFORM);
  };

  Settings settings = CreateSettingsForFixture();
  settings.skia_deterministic_rendering_on_cpu = true;
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(createPath);

  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch->Wait();

  DestroyShell(std::move(shell), task_runners);
}

}  // namespace testing
}  // namespace flutter
