// gesture_test.cpp

// gesture_test.cpp

// gesture_test.cpp
#include <gtest/gtest.h>
#include "drag.h"
#include "scale.h"
#include "tap.h"
#include "long_press.h"

namespace flutter {
namespace testing {

class GestureTest : public ::testing::Test {
protected:
  void SetUp() override {
    arena_manager_ = std::make_unique<GestureArenaManager>();
  }
  
  std::unique_ptr<GestureArenaManager> arena_manager_;
};

TEST_F(GestureTest, DragGestureRecognizer) {
  DragGestureRecognizer recognizer(arena_manager_.get());
  
  bool drag_started = false;
  recognizer.onStart = [&](const DragStartDetails& details) {
    drag_started = true;
  };
  
  PointerData down_event;
  down_event.change = PointerChange::kDown;
  down_event.position = Offset(0, 0);
  
  PointerData move_event;
  move_event.change = PointerChange::kMove;
  move_event.position = Offset(50, 50); // 移动足够远触发拖动
  
  recognizer.handlePointerDown(down_event);
  recognizer.handlePointerMove(move_event);
  
  EXPECT_TRUE(drag_started);
}

TEST_F(GestureTest, TapGestureRecognizer) {
  TapGestureRecognizer recognizer(arena_manager_.get());
  
  bool tap_occurred = false;
  recognizer.onTap = [&]() {
    tap_occurred = true;
  };
  
  PointerData down_event;
  down_event.change = PointerChange::kDown;
  down_event.position = Offset(0, 0);
  down_event.timestamp = 0;
  
  PointerData up_event;
  up_event.change = PointerChange::kUp;
  up_event.position = Offset(0, 0);
  up_event.timestamp = 100000; // 100ms
  
  recognizer.handlePointerDown(down_event);
  recognizer.handlePointerUp(up_event);
  
  EXPECT_TRUE(tap_occurred);
}

TEST_F(GestureTest, DoubleTapGestureRecognizer) {
  DoubleTapGestureRecognizer recognizer(arena_manager_.get());
  
  bool double_tap_occurred = false;
  recognizer.onDoubleTap = [&]() {
    double_tap_occurred = true;
  };
  
  PointerData first_down;
  first_down.change = PointerChange::kDown;
  first_down.position = Offset(0, 0);
  first_down.timestamp = 0;
  
  PointerData first_up;
  first_up.change = PointerChange::kUp;
  first_up.position = Offset(0, 0);
  first_up.timestamp = 50000;
  
  PointerData second_down;
  second_down.change = PointerChange::kDown;
  second_down.position = Offset(0, 0);
  second_down.timestamp = 100000;
  
  recognizer.handlePointerDown(first_down);
  recognizer.handlePointerUp(first_up);
  recognizer.handlePointerDown(second_down);
  
  EXPECT_TRUE(double_tap_occurred);
}

TEST_F(GestureTest, VelocityTracker) {
  VelocityTracker tracker;
  
  // 模拟匀速运动
  for (int i = 0; i < 10; i++) {
    tracker.addPosition(
        i * 16667, // 60fps
        Offset(i * 10.0, i * 5.0) // 每帧移动(10, 5)
    );
  }
  
  Velocity velocity = tracker.getVelocity();
  
  // 速度应该接近(600, 300) pixels/second
  EXPECT_NEAR(velocity.dx(), 600.0, 50.0);
  EXPECT_NEAR(velocity.dy(), 300.0, 50.0);
}

TEST_F(GestureTest, GestureArenaManager) {
  auto manager = std::make_shared<GestureArenaManager>();
  
  MockGestureRecognizer recognizer1(manager.get());
  MockGestureRecognizer recognizer2(manager.get());
  
  manager->add(1, &recognizer1);
  manager->add(1, &recognizer2);
  
  manager->close(1);
  
  // 验证只有一个识别器会胜出
  EXPECT_TRUE(recognizer1.isResolved() != recognizer2.isResolved());
}
// gesture_test.cpp
TEST_F(GestureTest, ScaleGestureRecognizer) {
  ScaleGestureRecognizer recognizer(arena_manager_.get());
  
  double scale = 0.0;
  recognizer.onScaleUpdate = [&](const ScaleUpdateDetails& details) {
    scale = details.scale;
  };
  
  // 模拟两指缩放
  PointerData first_down;
  first_down.pointer = 1;
  first_down.change = PointerChange::kDown;
  first_down.position = Offset(0, 0);
  
  PointerData second_down;
  second_down.pointer = 2;
  second_down.change = PointerChange::kDown;
  second_down.position = Offset(100, 0);
  
  PointerData second_move;
  second_move.pointer = 2;
  second_move.change = PointerChange::kMove;
  second_move.position = Offset(200, 0);
  
  recognizer.handlePointerDown(first_down);
  recognizer.handlePointerDown(second_down);
  recognizer.handlePointerMove(second_move);
  
  EXPECT_NEAR(scale, 2.0, 0.1);
}

TEST_F(GestureTest, RotateGestureRecognizer) {
  RotateGestureRecognizer recognizer(arena_manager_.get());
  
  double rotation = 0.0;
  recognizer.onRotateUpdate = [&](const RotateUpdateDetails& details) {
    rotation = details.rotation;
  };
  
  // 模拟两指旋转90度
  PointerData first_down;
  first_down.pointer = 1;
  first_down.change = PointerChange::kDown;
  first_down.position = Offset(0, 0);
  
  PointerData second_down;
  second_down.pointer = 2;
  second_down.change = PointerChange::kDown;
  second_down.position = Offset(100, 0);
  
  PointerData second_move;
  second_move.pointer = 2;
  second_move.change = PointerChange::kMove;
  second_move.position = Offset(0, 100);
  
  recognizer.handlePointerDown(first_down);
  recognizer.handlePointerDown(second_down);
  recognizer.handlePointerMove(second_move);
  
  EXPECT_NEAR(rotation, M_PI / 2, 0.1);
}

TEST_F(GestureTest, SimultaneousGestureRecognizer) {
  auto simultaneous = std::make_shared<SimultaneousGestureRecognizer>(
      arena_manager_.get());
      
  auto scale = std::make_shared<ScaleGestureRecognizer>(
      arena_manager_.get());
  auto rotate = std::make_shared<RotateGestureRecognizer>(
      arena_manager_.get());
      
  simultaneous->addRecognizer(scale);
  simultaneous->addRecognizer(rotate);
  
  bool scale_occurred = false;
  bool rotate_occurred = false;
  
  scale->onScaleUpdate = [&](const ScaleUpdateDetails&) {
    scale_occurred = true;
  };
  
  rotate->onRotateUpdate = [&](const RotateUpdateDetails&) {
    rotate_occurred = true;
  };
  
  // 模拟缩放旋转组合手势
  PointerData first_down;
  first_down.pointer = 1;
  first_down.position = Offset(0, 0);
  
  PointerData second_down;
  second_down.pointer = 2;
  second_down.position = Offset(100, 0);
  
  PointerData second_move;
  second_move.pointer = 2;
  second_move.position = Offset(200, 200);
  
  simultaneous->handlePointerEvent(first_down);
  simultaneous->handlePointerEvent(second_down);
  simultaneous->handlePointerEvent(second_move);
  
  EXPECT_TRUE(scale_occurred);
  EXPECT_TRUE(rotate_occurred);
}

TEST_F(GestureTest, GestureArenaManager) {
  GestureArenaManager arena_manager;
  
  MockGestureRecognizer recognizer1;
  MockGestureRecognizer recognizer2;
  
  EXPECT_CALL(recognizer1, priority())
      .WillRepeatedly(Return(10));
  EXPECT_CALL(recognizer2, priority())
      .WillRepeatedly(Return(20));
      
  EXPECT_CALL(recognizer2, accept())
      .Times(1);
  EXPECT_CALL(recognizer1, reject())
      .Times(1);
      
  arena_manager.add(1, &recognizer1);
  arena_manager.add(1, &recognizer2);
  
  arena_manager.close(1);
  
  // 等待手势竞争完成
  testing::Mock::VerifyAndClearExpectations(&recognizer1);
  testing::Mock::VerifyAndClearExpectations(&recognizer2);
}

TEST_F(GestureTest, GestureTeam) {
  GestureArenaTeam team;
  
  MockGestureRecognizer recognizer1;
  MockGestureRecognizer recognizer2;
  
  team.add(&recognizer1);
  team.add(&recognizer2);
  
  EXPECT_CALL(recognizer1, accept())
      .Times(1);
  EXPECT_CALL(recognizer2, accept())
      .Times(1);
      
  team.resolve(GestureDisposition::kAccept);
  
  testing::Mock::VerifyAndClearExpectations(&recognizer1);
  testing::Mock::VerifyAndClearExpectations(&recognizer2);
}

TEST_F(GestureTest, TouchDispatcher) {
  TouchDispatcher dispatcher;
  
  MockGestureRecognizer recognizer1;
  MockGestureRecognizer recognizer2;
  
  dispatcher.addTarget(&recognizer1);
  dispatcher.addTarget(&recognizer2);
  
  PointerData event;
  event.pointer = 1;
  event.change = PointerChange::kDown;
  
  EXPECT_CALL(recognizer1, handlePointerEvent(event))
      .Times(1);
  EXPECT_CALL(recognizer2, handlePointerEvent(event))
      .Times(1);
      
  dispatcher.dispatchTouchEvent(event);
  
  testing::Mock::VerifyAndClearExpectations(&recognizer1);
  testing::Mock::VerifyAndClearExpectations(&recognizer2);
}
} // namespace testing
} // namespace flutter