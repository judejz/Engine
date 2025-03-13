// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/paint.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"

#include "flutter/testing/testing.h"

namespace flutter {
namespace testing {

TEST_F(ShellTest, ConvertPaintToDlPaint) {
  auto message_latch = std::make_shared<fml::AutoResetWaitableEvent>();
  DlPaint dl_paint;

  auto bak = ::keels::_impellerEnabled;
  ::keels::_impellerEnabled = false;

  auto nativeToDlPaint = [message_latch,
                          &dl_paint](const ::keels::Paint& paint) {
    // auto nativeToDlPaint = [message_latch](Dart_NativeArguments args) {
    // auto  dart_paint = Dart_GetNativeArgument(args, 0);
    auto& paint_objects = paint.getObjects();
    // Dart_Handle paint_objects =
    // Dart_GetField(dart_paint, tonic::ToDart("_objects"));
    auto& paint_data = paint.getData();
    // std::cout<< static_cast<int>(paint.getBlendMode())<<std::endl;
    // Dart_Handle paint_data = Dart_GetField(dart_paint,
    // tonic::ToDart("_data"));
    ::flutter::Paint ui_paint(paint_objects, paint_data.getBuffer());
    ui_paint.toDlPaint(dl_paint);
    message_latch->Signal();
  };

  auto convertPaintToDlPaint = [nativeToDlPaint]() {
    ::keels::Paint paint = ::keels::Paint();
    paint.setBlendMode(::keels::BlendMode::MODULATE);
    ::keels::Color color1 = ::keels::Color::fromARGB(0x11, 0x22, 0x33, 0x44);
    ::keels::Color color2 = ::keels::Color::fromARGB(0x55, 0x66, 0x77, 0x88);
    paint.setColor(std::make_shared<::keels::Color>(color1));
    FML_DLOG(INFO) << "finish";
    fml::RefPtr<::keels::_ColorFilter> colorFilter =
        ::keels::ColorFilter::mode(color2, ::keels::BlendMode::XOR_)
            ._toNativeColorFilter();
    // fml::RefPtr<::keels::_ColorFilter> colorFilter =
    //     ::flutter::ColorFilter::Create();
    // colorFilter->initMode(color2.getValue(),
    //                       static_cast<int>(::keels::BlendMode::XOR_));
    FML_DLOG(INFO) << "finish";
    paint.setColorFilter(colorFilter);
    FML_DLOG(INFO) << "finish";
    ::keels::MaskFilter maksFilter =
        ::keels::MaskFilter::blur(::keels::BlurStyle::INNER, 0.75);
    FML_DLOG(INFO) << "finish";
    paint.setMaskFilter(maksFilter);
    FML_DLOG(INFO) << "finish";
    paint.setStyle(::keels::PaintingStyle::STROKE);
    FML_DLOG(WARNING) << "finish";
    nativeToDlPaint(paint);
  };

  Settings settings = CreateSettingsForFixture();
  TaskRunners task_runners("test",                  // label
                           GetCurrentTaskRunner(),  // platform
                           CreateNewThread(),       // raster
                           CreateNewThread(),       // ui
                           CreateNewThread()        // io
  );

  // AddNativeCallback("ConvertPaintToDlPaint",
  //                   CREATE_NATIVE_ENTRY(nativeToDlPaint));

  std::unique_ptr<Shell> shell = CreateShell(settings, task_runners);

  ASSERT_TRUE(shell->IsSetup());
  auto configuration = RunConfiguration::InferFromSettings(settings);
  configuration.SetCapsulePoint(convertPaintToDlPaint);

  shell->RunEngine(std::move(configuration), [](auto result) {
    ASSERT_EQ(result, Engine::RunStatus::Success);
  });

  message_latch->Wait();
  DestroyShell(std::move(shell), task_runners);

  // std::cout<< static_cast<int>(dl_paint.getBlendMode())<<std::endl;
  ASSERT_EQ(dl_paint.getBlendMode(), DlBlendMode::kModulate);
  std::cout << "finish" << std::endl;
  ASSERT_EQ(static_cast<uint32_t>(dl_paint.getColor().argb()), 0x11223344u);
  std::cout << "finish" << std::endl;
  ASSERT_EQ(*dl_paint.getColorFilter(),
            DlBlendColorFilter(DlColor(0x55667788), DlBlendMode::kXor));
  std::cout << "finish" << std::endl;
  ASSERT_EQ(*dl_paint.getMaskFilter(),
            DlBlurMaskFilter(DlBlurStyle::kInner, 0.75));
  std::cout << "finish" << std::endl;
  ASSERT_EQ(dl_paint.getDrawStyle(), DlDrawStyle::kStroke);
  std::cout << "finish" << std::endl;
  ::keels::PlatformDispatcher::reset();
  ::keels::_impellerEnabled = bak;
}

}  // namespace testing
}  // namespace flutter
