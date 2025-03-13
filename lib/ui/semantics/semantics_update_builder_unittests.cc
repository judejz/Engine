// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/semantics/semantics_update_builder.h"
#include "flutter/shell/common/shell_test.h"

#include "gtest/gtest.h"

namespace flutter {
namespace testing {

using SemanticsUpdateBuilderTest = ShellTest;

TEST_F(SemanticsUpdateBuilderTest, CanHandleAttributedStrings) {
  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;

  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();

  auto nativeSemanticsUpdate =
      [message_latch](fml::RefPtr<flutter::SemanticsUpdate> update) {
        SemanticsNodeUpdates nodes = update->takeNodes();
        ASSERT_EQ(nodes.size(), (size_t)1);
        auto node = nodes.find(0)->second;
        // Should match the updateNode in ui_test.dart.
        ASSERT_EQ(node.label, "label");
        ASSERT_EQ(node.labelAttributes.size(), (size_t)1);
        ASSERT_EQ(node.labelAttributes[0]->start, 1);
        ASSERT_EQ(node.labelAttributes[0]->end, 2);
        ASSERT_EQ(node.labelAttributes[0]->type,
                  StringAttributeType::kSpellOut);

        ASSERT_EQ(node.value, "value");
        ASSERT_EQ(node.valueAttributes.size(), (size_t)1);

        ASSERT_EQ(node.valueAttributes[0]->start, 2);
        ASSERT_EQ(node.valueAttributes[0]->end, 3);
        ASSERT_EQ(node.valueAttributes[0]->type,
                  StringAttributeType::kSpellOut);

        ASSERT_EQ(node.hint, "hint");
        ASSERT_EQ(node.hintAttributes.size(), (size_t)1);
        ASSERT_EQ(node.hintAttributes[0]->start, 0);
        ASSERT_EQ(node.hintAttributes[0]->end, 1);
        ASSERT_EQ(node.hintAttributes[0]->type, StringAttributeType::kLocale);
        auto local_attribute = std::static_pointer_cast<LocaleStringAttribute>(
            node.hintAttributes[0]);
        ASSERT_EQ(local_attribute->locale, "en-MX");

        ASSERT_EQ(node.increasedValue, "increasedValue");
        ASSERT_EQ(node.increasedValueAttributes.size(), (size_t)1);
        ASSERT_EQ(node.increasedValueAttributes[0]->start, 4);
        ASSERT_EQ(node.increasedValueAttributes[0]->end, 5);
        ASSERT_EQ(node.increasedValueAttributes[0]->type,
                  StringAttributeType::kSpellOut);

        ASSERT_EQ(node.decreasedValue, "decreasedValue");
        ASSERT_EQ(node.decreasedValueAttributes.size(), (size_t)1);
        ASSERT_EQ(node.decreasedValueAttributes[0]->start, 5);
        ASSERT_EQ(node.decreasedValueAttributes[0]->end, 6);
        ASSERT_EQ(node.decreasedValueAttributes[0]->type,
                  StringAttributeType::kSpellOut);
        message_latch->Signal();
      };

  auto sendSemanticsUpdate = [nativeSemanticsUpdate]() {
    auto builder = ::keels::SemanticsUpdateBuilder::Create();
    ASSERT_TRUE(builder.get() != nullptr);
    std::string identifier = "identifier";
    std::string label = "label";
    auto s1 = fml::MakeRefCounted<::keels::SpellOutStringAttribute>(
        ::keels::TextRange(1, 2));
    std::vector<::keels::StringAttribute*> labelAttributes = {s1.get()};

    std::string value = "value";
    auto s2 = fml::MakeRefCounted<::keels::SpellOutStringAttribute>(
        ::keels::TextRange(2, 3));
    std::vector<::keels::StringAttribute*> valueAttributes = {s2.get()};

    std::string increasedValue = "increasedValue";
    auto s3 = fml::MakeRefCounted<::keels::SpellOutStringAttribute>(
        ::keels::TextRange(4, 5));
    std::vector<::keels::StringAttribute*> increasedValueAttributes = {
        s3.get()};

    std::string decreasedValue = "decreasedValue";
    auto s4 = fml::MakeRefCounted<::keels::SpellOutStringAttribute>(
        ::keels::TextRange(5, 6));
    std::vector<::keels::StringAttribute*> decreasedValueAttributes = {
        s4.get()};

    std::string hint = "hint";
    auto s5 = fml::MakeRefCounted<::keels::LocaleStringAttribute>(
        ::keels::TextRange(0, 1), ::keels::Locale("en", "MX"));
    std::vector<::keels::StringAttribute*> hintAttributes = {s5.get()};

    std::string tooltip = "tooltip";
    std::vector<double> transform = {1, 0, 0, 0, 0, 1, 0, 0,
                                     0, 0, 1, 0, 0, 0, 0, 0};

    std::vector<int32_t> childrenInTraversalOrder;
    std::vector<int32_t> childrenInHitTestOrder;
    std::vector<int32_t> additionalActions;
    builder->updateNode(
        0, 0, 0, 0, 0, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, 10, 10, 0, 0,
        identifier, label, labelAttributes, value, valueAttributes,
        increasedValue, increasedValueAttributes, decreasedValue,
        decreasedValueAttributes, hint, hintAttributes, tooltip,
        static_cast<int>(::keels::TextDirection::LTR), transform,
        childrenInTraversalOrder, childrenInHitTestOrder, additionalActions);
    fml::RefPtr<flutter::SemanticsUpdate> semanticsUpdate = builder->build();
    nativeSemanticsUpdate(semanticsUpdate);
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
  configuration.SetCapsulePoint(sendSemanticsUpdate);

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
