#include "gesture_detector.h"
#include "flutter/testing/testing.h"
#include "gtest/gtest.h"

namespace keels {
namespace testing {

class GestureDetectorTest : public ::testing::Test {
 protected:
  void SetUp() override {
    detector_ = std::make_shared<GestureDetector>();
  }

  void TearDown() override {
    detector_.reset();
  }

  // Create a simulated pointer event
  flutter::PointerData CreatePointerData(flutter::PointerData::Change change,
                              double x,
                              double y,
                              int32_t pointer_id = 1,
                              int64_t timestamp = 0,
                              double pressure = 1.0) {
    flutter::PointerData data;
    data.change = change;
    data.physical_x = x;
    data.physical_y = y;
    data.pointer_identifier = pointer_id;
    data.time_stamp = timestamp;
    data.pressure = pressure;
    data.buttons = 1;  // Default to primary button
    return data;
  }

  std::shared_ptr<GestureDetector> detector_;
};

// Test tap gesture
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

  // Simulate down event
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0));
  EXPECT_TRUE(tap_down_called);

  // Simulate up event
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kUp, 100.0, 100.0));
  EXPECT_TRUE(tap_up_called);
  EXPECT_TRUE(tap_called);
}

// Test drag gesture
TEST_F(GestureDetectorTest, DragGesture) {
  bool drag_start_called = false;
  bool drag_update_called = false;
  bool drag_end_called = false;

  detector_->OnHorizontalDragStart([&](const DragStartDetails& details) {
    drag_start_called = true;
    EXPECT_EQ(details.global_position_x, 100.0);
  });

  detector_->OnHorizontalDragUpdate([&](const DragUpdateDetails& details) {
    drag_update_called = true;
    EXPECT_GT(details.delta_x, 0.0);
  });

  detector_->OnHorizontalDragEnd([&](const DragEndDetails& details) {
    drag_end_called = true;
  });

  // Simulate down
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0));

  // Simulate move (exceeds drag threshold)
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kMove, 150.0, 100.0));
  // Simulate further move - this move will trigger ProcessDragGesture
    detector_->HandlePointerEvent(
        CreatePointerData(flutter::PointerData::Change::kMove, 200.0, 100.0));
  EXPECT_TRUE(drag_start_called);
  EXPECT_TRUE(drag_update_called);

  // Simulate up
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kUp, 150.0, 100.0));
  EXPECT_TRUE(drag_end_called);
}

// // Test long press gesture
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

//   // Simulate down
//   detector_->HandlePointerEvent(
//       CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0, 1, 0));

//   // Wait for long press timeout (simulate time passing)
//   testing::AdvanceTime(fml::TimeDelta::FromMilliseconds(500));

//   EXPECT_TRUE(long_press_called);
//   EXPECT_TRUE(long_press_start_called);
// }

// Test scale gesture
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

  // Simulate two touch points down
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kDown, 200.0, 200.0, 2));

  // Simulate scale move
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kMove, 50.0, 50.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kMove, 250.0, 250.0, 2));

  EXPECT_TRUE(scale_start_called);
  EXPECT_TRUE(scale_update_called);

  // Simulate touch points up
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kUp, 50.0, 50.0, 1));
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kUp, 250.0, 250.0, 2));

  EXPECT_TRUE(scale_end_called);
}

// // Test force press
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

//   // Simulate pressure gradually increasing
//   detector_->HandlePointerEvent(
//       CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0, 1, 0, 0.4));
//   EXPECT_TRUE(force_press_start_called);

//   detector_->HandlePointerEvent(
//       CreatePointerData(flutter::PointerData::Change::kMove, 100.0, 100.0, 1, 0, 0.85));
//   EXPECT_TRUE(force_press_peak_called);
// }

// Test gesture cancel
TEST_F(GestureDetectorTest, GestureCancel) {
  bool tap_cancel_called = false;
  bool drag_cancel_called = false;

  detector_->OnTapCancel([&]() {
    tap_cancel_called = true;
  });

  detector_->OnHorizontalDragCancel([&]() {
    drag_cancel_called = true;
  });

  // Simulate down then cancel
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kDown, 100.0, 100.0));
  detector_->HandlePointerEvent(
      CreatePointerData(flutter::PointerData::Change::kCancel, 100.0, 100.0));

  EXPECT_TRUE(tap_cancel_called);
  EXPECT_TRUE(drag_cancel_called);
}

}  // namespace testing
}  // namespace keels