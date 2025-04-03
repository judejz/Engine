// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/compositing/scene_builder.h"

#include <memory>
#include <iostream>

#include "flutter/common/task_runners.h"
#include "flutter/fml/synchronization/waitable_event.h"
#include "flutter/runtime/dart_vm.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"
#include "flutter/lib/ui/compositing.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/platform_dispatcher.h"

// CREATE_NATIVE_ENTRY is leaky by design
// NOLINTBEGIN(clang-analyzer-core.StackAddressEscape)

namespace flutter {
namespace testing {

TEST_F(ShellTest, SceneBuilderBuildAndSceneDisposeReleasesLayerStack) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  std::function<void()> validateSceneBuilderAndScene=[&message_latch](){
    auto builder = ::keels::SceneBuilder::Create();
    builder->pushOffset(10.0, 10.0, nullptr);
    ASSERT_EQ(builder->layer_stack().size(), 2ul);
  
    auto scene = builder->build();
    ASSERT_EQ(builder->layer_stack().size(), 0ul);
  
    auto retained_scene = scene;
    scene->dispose();
    FML_LOG(INFO) << "validate_scene_has_no_layers called!";
    FML_LOG(INFO) << "add new validate 222";
    EXPECT_FALSE(retained_scene->takeLayerTree(100, 100));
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
  configuration.SetCapsulePoint(validateSceneBuilderAndScene);

  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch->Wait();
  DestroyShell(std::move(shell), task_runners);
  ::keels::PlatformDispatcher::reset();
  ::keels::_impellerEnabled = bak;
}

TEST_F(ShellTest, EngineLayerDisposeReleasesReference) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  std::function<void()> validateEngineLayerDispose = [&message_latch](){
    auto builder = ::keels::SceneBuilder::Create();
    auto layer = builder->pushOffset(10.0, 10.0, nullptr);
    auto root_layer = builder->layer_stack()[0];
    ASSERT_TRUE(root_layer);

    auto scene = builder->build();
    scene->dispose();
    EXPECT_EQ(root_layer->layers().front().use_count(), 2);
    layer->dispose();
    EXPECT_EQ(root_layer->layers().front().use_count(), 1);
    root_layer.reset();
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
  configuration.SetCapsulePoint(validateEngineLayerDispose);

  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch->Wait();
  DestroyShell(std::move(shell), task_runners);
  ::keels::PlatformDispatcher::reset();
  ::keels::_impellerEnabled = bak;
}

}  // namespace testing
}  // namespace flutter

// NOLINTEND(clang-analyzer-core.StackAddressEscape)
