// Copyright 2024 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gesture_detector.h"
#include "flutter/testing/testing.h"
#include "gtest/gtest.h"

namespace flutter {
namespace testing {

class GestureDetectorTest : public ::testing::Test {
 protected:
  void SetUp() override {
    detector_ = std::make_shared<GestureDetector>();
  }

  void TearDown() override {
    detector_.reset();
  }

  // 创建一个模拟的指针事件
  PointerData CreatePointerData(PointerData::Change change,
                              double x,
                              double y,
                              int32_t pointer_id = 1,
                              int64_t timestamp = 0,
                              double pressure = 1.0) {
    PointerData data;
    data.change = change;
    data.physical_x = x;
    data.physical_y = y;
    data.pointer_identifier = pointer_id;
    data.time_stamp = timestamp;
    data.pressure = pressure;
    data.buttons = 1;  // 默认为主按钮
    return data;
  }

  std::shared_ptr<GestureDetector> detector_;
};

// 测试单击手势
TEST_F(GestureDetectorTest, TapGesture) {
  bool tap_down_called = false;
  bool tap_up_called = false;
  bool tap_called = false;

  detector_->OnTapDown([&](const TapDownDetails& details) {
    tap_down_called = true;
    EXPECT_EQ(details.global_position_x, 100.0);
    EXPECT_EQ(details.global_position_y, 100.0);
  });

  detector_->OnTapUp([&](const TapUpDetails& details) {
    tap_up_called = true;
    EXPECT_EQ(details.global_position_x, 100.0);
    EXPECT_EQ(details.global_position_y, 100.0);
  });

  detector_->OnTap([&]() {
    tap_called = true;
  });

  // 模拟按下事件
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kDown, 100.0, 100.0));
  EXPECT_TRUE(tap_down_called);

  // 模拟抬起事件
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kUp, 100.0, 100.0));
  EXPECT_TRUE(tap_up_called);
  EXPECT_TRUE(tap_called);
}

// 测试拖动手势
TEST_F(GestureDetectorTest, DragGesture) {
  bool drag_start_called = false;
  bool drag_update_called = false;
  bool drag_end_called = false;

  detector_->OnHorizontalDragStart([&](const DragStartDetails& details) {
    std::cout << "OnHorizontalDragStart called" << std::endl;
    drag_start_called = true;
    EXPECT_EQ(details.global_position_x, 100.0);
  });

  detector_->OnHorizontalDragUpdate([&](const DragUpdateDetails& details) {
    std::cout << "OnHorizontalDragUpdate called" << std::endl;
    drag_update_called = true;
    EXPECT_GT(details.delta_x, 0.0);
  });

  detector_->OnHorizontalDragEnd([&](const DragEndDetails& details) {
    std::cout << "OnHorizontalDragEnd called" << std::endl;
    drag_end_called = true;
  });

  // 模拟按下
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kDown, 100.0, 100.0));

  // 模拟移动（超过拖动阈值）
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kMove, 150.0, 100.0));
  // 模拟继续移动 - 这次移动会触发 ProcessDragGesture
    detector_->HandlePointerEvent(
        CreatePointerData(PointerData::Change::kMove, 200.0, 100.0));
  EXPECT_TRUE(drag_start_called);
  EXPECT_TRUE(drag_update_called);

  // 模拟抬起
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kUp, 150.0, 100.0));
  EXPECT_TRUE(drag_end_called);
}

// // 测试长按手势
// TEST_F(GestureDetectorTest, LongPressGesture) {
//   bool long_press_called = false;
//   bool long_press_start_called = false;

//   detector_->OnLongPress([&]() {
//     long_press_called = true;
//   });

//   detector_->OnLongPressStart([&](const LongPressStartDetails& details) {
//     long_press_start_called = true;
//     EXPECT_EQ(details.global_position_x, 100.0);
//     EXPECT_EQ(details.global_position_y, 100.0);
//   });

//   // 模拟按下
//   detector_->HandlePointerEvent(
//       CreatePointerData(PointerData::Change::kDown, 100.0, 100.0, 1, 0));

//   // 等待长按超时（模拟时间流逝）
//   testing::AdvanceTime(fml::TimeDelta::FromMilliseconds(500));

//   EXPECT_TRUE(long_press_called);
//   EXPECT_TRUE(long_press_start_called);
// }

// 测试缩放手势
TEST_F(GestureDetectorTest, ScaleGesture) {
  bool scale_start_called = false;
  bool scale_update_called = false;
  bool scale_end_called = false;

  detector_->OnScaleStart([&](const ScaleStartDetails& details) {
    scale_start_called = true;
  });

  detector_->OnScaleUpdate([&](const ScaleUpdateDetails& details) {
    scale_update_called = true;
    EXPECT_GT(details.scale, 1.0);
  });

  detector_->OnScaleEnd([&](const ScaleEndDetails& details) {
    scale_end_called = true;
  });

  // 模拟两个触摸点按下
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kDown, 100.0, 100.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kDown, 200.0, 200.0, 2));

  // 模拟缩放移动
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kMove, 50.0, 50.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kMove, 250.0, 250.0, 2));

  EXPECT_TRUE(scale_start_called);
  EXPECT_TRUE(scale_update_called);

  // 模拟触摸点抬起
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kUp, 50.0, 50.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kUp, 250.0, 250.0, 2));

  EXPECT_TRUE(scale_end_called);
}

// // 测试压力感应
// TEST_F(GestureDetectorTest, ForcePress) {
//   bool force_press_start_called = false;
//   bool force_press_peak_called = false;

//   detector_->OnForcePressStart([&](const ForcePressDetails& details) {
//     force_press_start_called = true;
//     EXPECT_GE(details.pressure, 0.4);
//   });

//   detector_->OnForcePressPeak([&](const ForcePressDetails& details) {
//     force_press_peak_called = true;
//     EXPECT_GE(details.pressure, 0.85);
//   });

//   // 模拟压力逐渐增加
//   detector_->HandlePointerEvent(
//       CreatePointerData(PointerData::Change::kDown, 100.0, 100.0, 1, 0, 0.4));
//   EXPECT_TRUE(force_press_start_called);

//   detector_->HandlePointerEvent(
//       CreatePointerData(PointerData::Change::kMove, 100.0, 100.0, 1, 0, 0.85));
//   EXPECT_TRUE(force_press_peak_called);
// }

// 测试手势取消
TEST_F(GestureDetectorTest, GestureCancel) {
  bool tap_cancel_called = false;
  bool drag_cancel_called = false;

  detector_->OnTapCancel([&]() {
    tap_cancel_called = true;
  });

  detector_->OnHorizontalDragCancel([&]() {
    drag_cancel_called = true;
  });

  // 模拟按下然后取消
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kDown, 100.0, 100.0));
  detector_->HandlePointerEvent(
      CreatePointerData(PointerData::Change::kCancel, 100.0, 100.0));

  EXPECT_TRUE(tap_cancel_called);
  EXPECT_TRUE(drag_cancel_called);
}

}  // namespace testing
}  // namespace flutter
