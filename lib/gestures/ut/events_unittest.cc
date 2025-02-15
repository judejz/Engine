#include "flutter/testing/testing.h"
#include "gtest/gtest.h"
#include "events.h"

namespace keels {
namespace testing {
class EventsTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // TestWidgetsFlutterBinding::EnsureInitialized();
  }
};

TEST_F(EventsTest, NthMouseButtonControlTests) {
  EXPECT_EQ(nthMouseButton(2), kSecondaryMouseButton);
  EXPECT_EQ(nthStylusButton(2), kSecondaryStylusButton);
}

TEST_F(EventsTest, SmallestButtonTests) {
  EXPECT_EQ(smallestButton(0x0), 0x0);
  EXPECT_EQ(smallestButton(0x1), 0x1);
  EXPECT_EQ(smallestButton(0x200), 0x200);
  EXPECT_EQ(smallestButton(0x220), 0x20);
}

TEST_F(EventsTest, IsSingleButtonTests) {
  EXPECT_FALSE(isSingleButton(0x0));
  EXPECT_TRUE(isSingleButton(0x1));
  EXPECT_TRUE(isSingleButton(0x200));
  EXPECT_FALSE(isSingleButton(0x220));
}

TEST_F(EventsTest, ComputedHitSlopValuesAreBasedOnPointerDeviceKind) {
  std::optional<DeviceGestureSettings> settings = std::nullopt;
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Mouse, settings), kPrecisePointerHitSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Stylus, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::InvertedStylus, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Touch, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Unknown, settings), kTouchSlop);

  EXPECT_EQ(computePanSlop(PointerDeviceKind::Mouse, settings), kPrecisePointerPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Stylus, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::InvertedStylus, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Touch, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Unknown, settings), kPanSlop);

  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::Mouse), kPrecisePointerScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::Stylus), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::InvertedStylus), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::Touch), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::Unknown), kScaleSlop);
}

TEST_F(EventsTest, ComputedHitSlopValuesDeferToDeviceValueWhenPointerKindIsTouch) {
  std::optional<DeviceGestureSettings> settings = DeviceGestureSettings(1);

  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Mouse, settings), kPrecisePointerHitSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Stylus, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::InvertedStylus, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Touch, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::Unknown, settings), 1);

  EXPECT_EQ(computePanSlop(PointerDeviceKind::Mouse, settings), kPrecisePointerPanSlop);
  // Pan slop is 2x touch slop
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Stylus, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::InvertedStylus, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Touch, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::Unknown, settings), 2);
}

TEST_F(EventsTest, DefaultValuesOfPointerEvents_1) {
  PointerDownEvent event = PointerDownEvent();
  EXPECT_EQ(event.getButtons(), kPrimaryButton);
}

TEST_F(EventsTest, DefaultValuesOfPointerEvents_2) {
  PointerMoveEvent event = PointerMoveEvent();
  EXPECT_EQ(event.getButtons(), kPrimaryButton);
}

TEST_F(EventsTest, PaintTransformToPointerEventTransform) {
  Matrix4 original = Matrix4::identity();
  Matrix4 changed = PointerEvent::removePerspectiveTransform(&original);
  EXPECT_TRUE(changed == original);

  original.scale(3.0);
  changed = PointerEvent::removePerspectiveTransform(&original);
  EXPECT_FALSE(changed == original);
  std::array<double, 4> vec = {0, 0, 1, 0};
  original.setColumn(2, vec);
  original.setRow(2, vec);
  EXPECT_TRUE(changed == original);
}

TEST_F(EventsTest, TransformPosition) {
  const Offset position = {20, 30};
  EXPECT_EQ(PointerEvent::transformPosition(nullptr, position), position);
  Matrix4 original = Matrix4::identity();
  EXPECT_EQ(PointerEvent::transformPosition(&original, position), position);
  Matrix4 transform = Matrix4::translationValues(10, 20, 0);
  EXPECT_EQ(PointerEvent::transformPosition(&transform, position), Offset(20.0 + 10.0, 30.0 + 20.0));
}

TEST_F(EventsTest, TransformDeltaViaPositions) {
  Matrix4 original = Matrix4::identity();
  original.scale(2.0, 2.0, 1.0);
  Offset transformedDelta = PointerEvent::transformDeltaViaPositions(
      &original,
      Offset::zero,
      Offset(20, 30),
      Offset(5, 5)
  );
  EXPECT_EQ(transformedDelta, Offset(10.0, 10.0));

  transformedDelta = PointerEvent::transformDeltaViaPositions(
      &original,
      Offset(40, 60),
      Offset(20, 30),
      Offset(5, 5)
  );
  EXPECT_EQ(transformedDelta, Offset(10.0, 10.0));

  transformedDelta = PointerEvent::transformDeltaViaPositions(
      nullptr,
      Offset(40, 60),
      Offset(20, 30),
      Offset(5, 5)
  );
  EXPECT_EQ(transformedDelta, Offset(5, 5));
}

// FromMouseEvent cases
TEST_F(EventsTest, FromMouseEvent) {
  auto hours = std::chrono::hours(24);
  auto oneDay =
      std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
  PointerHoverEvent hover = PointerHoverEvent(
      0,                           // viewId
      0,                           // embedderId
      Duration(oneDay),            // timeStamp: Duration(days: 1)
      0,                           // pointer
      PointerDeviceKind::Unknown,  // kind: PointerDeviceKind.Unknown
      10,                          // device: 10
      Offset(101.0, 202.0),        // position: Offset(101.0, 202.0)
      Offset::zero,                // delta: 默认值
      7,                           // buttons: 7
      true,                        // obscured: true
      1.1,                         // pressureMin: 1.1
      2.1,                         // pressureMax: 2.1
      11,                          // distance: 11
      110,                         // distanceMax: 110
      11,                          // size: 11
      11,                          // radiusMajor: 11
      9,                           // radiusMinor: 9
      1.1,                         // radiusMin: 1.1
      22,                          // radiusMax: 22
      1.1,                         // orientation: 1.1
      1.1,                         // tilt: 1.1
      true                         // synthesized: true
  );

  PointerMoveEvent move = PointerMoveEvent(0,                 // viewId
                                           0,                 // embedderId
                                           Duration(oneDay),  // timeStamp
                                           0,                 // pointer
                                           PointerDeviceKind::Unknown,  // kind
                                           10,                    // device
                                           Offset(101.0, 202.0),  // position
                                           Offset::zero,          // delta
                                           7,                     // buttons
                                           true,                  // obscured
                                           1.0,                   // pressure
                                           1.1,                   // pressureMin
                                           2.1,                   // pressureMax
                                           110,                   // distanceMax
                                           11,                    // size
                                           11,                    // radiusMajor
                                           9,                     // radiusMinor
                                           1.1,                   // radiusMin
                                           22,                    // radiusMax
                                           1.1,                   // orientation
                                           1.1,                   // tilt
                                           0,    // platformData
                                           true  // synthesized
  );

  // PointerEnterEvent.fromMouseEvent(hover)
  std::shared_ptr<PointerEvent> event = PointerEnterEvent::fromMouseEvent(hover);
  PointerEnterEvent empty = PointerEnterEvent();
  EXPECT_EQ(event->getTimeStamp(), hover.getTimeStamp());
  EXPECT_EQ(event->getPointer(), empty.getPointer());
  EXPECT_EQ(event->getKind(), hover.getKind());
  EXPECT_EQ(event->getDevice(), hover.getDevice());
  EXPECT_EQ(event->getPosition(), hover.getPosition());
  EXPECT_EQ(event->getButtons(), hover.getButtons());
  EXPECT_EQ(event->isDown(), empty.isDown());
  EXPECT_EQ(event->isObscured(), hover.isObscured());
  EXPECT_EQ(event->getPressure(), empty.getPressure());
  EXPECT_EQ(event->getPressureMin(), hover.getPressureMin());
  EXPECT_EQ(event->getPressureMax(), hover.getPressureMax());
  EXPECT_EQ(event->getDistance(), hover.getDistance());
  EXPECT_EQ(event->getDistanceMax(), hover.getDistanceMax());
  EXPECT_EQ(event->getSize(), hover.getSize());
  EXPECT_EQ(event->getRadiusMajor(), hover.getRadiusMajor());
  EXPECT_EQ(event->getRadiusMinor(), hover.getRadiusMinor());
  EXPECT_EQ(event->getRadiusMin(), hover.getRadiusMin());
  EXPECT_EQ(event->getRadiusMax(), hover.getRadiusMax());
  EXPECT_EQ(event->getOrientation(), hover.getOrientation());
  EXPECT_EQ(event->getTilt(), hover.getTilt());
  EXPECT_EQ(event->isSynthesized(), hover.isSynthesized());
  
  // PointerExitEvent.fromMouseEvent(hover)
  std::shared_ptr<PointerEvent> event_1 = PointerExitEvent::fromMouseEvent(hover);
  PointerExitEvent empty_1 = PointerExitEvent();
  EXPECT_EQ(event_1->getTimeStamp(), hover.getTimeStamp());
  EXPECT_EQ(event_1->getPointer(), empty_1.getPointer());
  EXPECT_EQ(event_1->getKind(), hover.getKind());
  EXPECT_EQ(event_1->getDevice(), hover.getDevice());
  EXPECT_EQ(event_1->getPosition(), hover.getPosition());
  EXPECT_EQ(event_1->getButtons(), hover.getButtons());
  EXPECT_EQ(event_1->isDown(), empty_1.isDown());
  EXPECT_EQ(event_1->isObscured(), hover.isObscured());
  EXPECT_EQ(event_1->getPressure(), empty_1.getPressure());
  EXPECT_EQ(event_1->getPressureMin(), hover.getPressureMin());
  EXPECT_EQ(event_1->getPressureMax(), hover.getPressureMax());
  EXPECT_EQ(event_1->getDistance(), hover.getDistance());
  EXPECT_EQ(event_1->getDistanceMax(), hover.getDistanceMax());
  EXPECT_EQ(event_1->getSize(), hover.getSize());
  EXPECT_EQ(event_1->getRadiusMajor(), hover.getRadiusMajor());
  EXPECT_EQ(event_1->getRadiusMinor(), hover.getRadiusMinor());
  EXPECT_EQ(event_1->getRadiusMin(), hover.getRadiusMin());
  EXPECT_EQ(event_1->getRadiusMax(), hover.getRadiusMax());
  EXPECT_EQ(event_1->getOrientation(), hover.getOrientation());
  EXPECT_EQ(event_1->getTilt(), hover.getTilt());
  EXPECT_EQ(event_1->isSynthesized(), hover.isSynthesized());

  // PointerEnterEvent.fromMouseEvent(move)
  std::shared_ptr<PointerEvent> event_2 = PointerEnterEvent::fromMouseEvent(move);
  PointerEnterEvent empty_2 = PointerEnterEvent();
  EXPECT_EQ(event_2->getTimeStamp(), move.getTimeStamp());
  EXPECT_EQ(event_2->getPointer(), empty_2.getPointer());
  EXPECT_EQ(event_2->getKind(), move.getKind());
  EXPECT_EQ(event_2->getDevice(), move.getDevice());
  EXPECT_EQ(event_2->getPosition(), move.getPosition());
  EXPECT_EQ(event_2->getButtons(), move.getButtons());
  EXPECT_EQ(event_2->isDown(), move.isDown());
  EXPECT_EQ(event_2->isObscured(), move.isObscured());
  EXPECT_EQ(event_2->getPressure(), empty_2.getPressure());
  EXPECT_EQ(event_2->getPressureMin(), move.getPressureMin());
  EXPECT_EQ(event_2->getPressureMax(), move.getPressureMax());
  EXPECT_EQ(event_2->getDistance(), move.getDistance());
  EXPECT_EQ(event_2->getDistanceMax(), move.getDistanceMax());
  EXPECT_EQ(event_2->getSize(), move.getSize());
  EXPECT_EQ(event_2->getRadiusMajor(), move.getRadiusMajor());
  EXPECT_EQ(event_2->getRadiusMinor(), move.getRadiusMinor());
  EXPECT_EQ(event_2->getRadiusMin(), move.getRadiusMin());
  EXPECT_EQ(event_2->getRadiusMax(), move.getRadiusMax());
  EXPECT_EQ(event_2->getOrientation(), move.getOrientation());
  EXPECT_EQ(event_2->getTilt(), move.getTilt());
  EXPECT_EQ(event_2->isSynthesized(), move.isSynthesized());

  // PointerExitEvent.fromMouseEvent(move)
  std::shared_ptr<PointerEvent> event_3 = PointerExitEvent::fromMouseEvent(move);
  PointerExitEvent empty_3 = PointerExitEvent();
  EXPECT_EQ(event_3->getTimeStamp(), move.getTimeStamp());
  EXPECT_EQ(event_3->getPointer(), empty_3.getPointer());
  EXPECT_EQ(event_3->getKind(), move.getKind());
  EXPECT_EQ(event_3->getDevice(), move.getDevice());
  EXPECT_EQ(event_3->getPosition(), move.getPosition());
  EXPECT_EQ(event_3->getButtons(), move.getButtons());
  EXPECT_EQ(event_3->isDown(), move.isDown());
  EXPECT_EQ(event_3->isObscured(), move.isObscured());
  EXPECT_EQ(event_3->getPressure(), empty_3.getPressure());
  EXPECT_EQ(event_3->getPressureMin(), move.getPressureMin());
  EXPECT_EQ(event_3->getPressureMax(), move.getPressureMax());
  EXPECT_EQ(event_3->getDistance(), move.getDistance());
  EXPECT_EQ(event_3->getDistanceMax(), move.getDistanceMax());
  EXPECT_EQ(event_3->getSize(), move.getSize());
  EXPECT_EQ(event_3->getRadiusMajor(), move.getRadiusMajor());
  EXPECT_EQ(event_3->getRadiusMinor(), move.getRadiusMinor());
  EXPECT_EQ(event_3->getRadiusMin(), move.getRadiusMin());
  EXPECT_EQ(event_3->getRadiusMax(), move.getRadiusMax());
  EXPECT_EQ(event_3->getOrientation(), move.getOrientation());
  EXPECT_EQ(event_3->getTilt(), move.getTilt());
  EXPECT_EQ(event_3->isSynthesized(), move.isSynthesized());
}

// TEST_F(EventsTest, CopyWith) {
//   const Offset position = Offset::zero;
//   auto hours = std::chrono::hours(24); // 1 day
//   auto oneDay =
//       std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
//   auto twoHour = std::chrono::hours(24 * 2); // 2 days
//   auto twoDay_count =
//       std::chrono::duration_cast<std::chrono::milliseconds>(twoHour).count();
//   auto twoDay = Duration(twoDay_count);
//   PointerAddedEvent added =
//       PointerAddedEvent(0,                           // viewId
//                         Duration(oneDay),            // timeStamp
//                         0,                           // pointer
//                         PointerDeviceKind::Unknown,  // kind
//                         10,                          // device
//                         Offset(101.0, 202.0),        // position
//                         true,                        // obscured
//                         1.1,                         // pressureMin
//                         2.1,                         // pressureMax
//                         11,                          // distance
//                         110,                         // distanceMax
//                         1.1,                         // radiusMin
//                         22,                          // radiusMax
//                         1.1,                         // orientation
//                         1.1,                         // tilt
//                         0                            // embedderId
//       );

//   PointerHoverEvent hover =
//       PointerHoverEvent(0,                           // viewId
//                         0,                           // embedderId
//                         Duration(oneDay),            // timeStamp
//                         0,                           // pointer
//                         PointerDeviceKind::Unknown,  // kind
//                         10,                          // device
//                         Offset(101.0, 202.0),        // position
//                         Offset::zero,              // delta
//                         7,                           // buttons
//                         true,                        // obscured
//                         1.1,                         // pressureMin
//                         2.1,                         // pressureMax
//                         11,                          // distance
//                         110,                         // distanceMax
//                         11,                          // size
//                         11,                          // radiusMajor
//                         9,                           // radiusMinor
//                         1.1,                         // radiusMin
//                         22,                          // radiusMax
//                         1.1,                         // orientation
//                         1.1,                         // tilt
//                         true                         // synthesized
//       );

//   PointerDownEvent down = PointerDownEvent(0,                 // viewId
//                                            0,                 // embedderId
//                                            Duration(oneDay),  // timeStamp
//                                            1,                 // pointer
//                                            PointerDeviceKind::Unknown,  // kind
//                                            10,                    // device
//                                            Offset(101.0, 202.0),  // position
//                                            7,                     // buttons
//                                            true,                  // obscured
//                                            1.0,                   // pressure
//                                            1.1,                   // pressureMin
//                                            2.1,                   // pressureMax
//                                            110,                   // distanceMax
//                                            11,                    // size
//                                            11,                    // radiusMajor
//                                            9,                     // radiusMinor
//                                            1.1,                   // radiusMin
//                                            22,                    // radiusMax
//                                            1.1,                   // orientation
//                                            1.1                    // tilt
//   );

//   PointerMoveEvent move = PointerMoveEvent(0,                 // viewId
//                                            0,                 // embedderId
//                                            Duration(oneDay),  // timeStamp
//                                            1,                 // pointer
//                                            PointerDeviceKind::Unknown,  // kind
//                                            10,                    // device
//                                            Offset(101.0, 202.0),  // position
//                                            Offset(1.0, 2.0),      // delta
//                                            7,                     // buttons
//                                            true,                  // obscured
//                                            1.0,                   // pressure
//                                            1.1,                   // pressureMin
//                                            2.1,                   // pressureMax
//                                            110,                   // distanceMax
//                                            11,                    // size
//                                            11,                    // radiusMajor
//                                            9,                     // radiusMinor
//                                            1.1,                   // radiusMin
//                                            22,                    // radiusMax
//                                            1.1,                   // orientation
//                                            1.1,                   // tilt
//                                            0,    // platformData
//                                            true  // synthesized
//   );

//   PointerUpEvent up = PointerUpEvent(0,                           // viewId
//                                      0,                           // embedderId
//                                      Duration(oneDay),            // timeStamp
//                                      1,                           // pointer
//                                      PointerDeviceKind::Unknown,  // kind
//                                      10,                          // device
//                                      Offset(101.0, 202.0),        // position
//                                      7,                           // buttons
//                                      true,                        // obscured
//                                      0.0,                         // pressure
//                                      1.1,                         // pressureMin
//                                      2.1,                         // pressureMax
//                                      0.0,                         // distance
//                                      110,                         // distanceMax
//                                      11,                          // size
//                                      11,                          // radiusMajor
//                                      9,                           // radiusMinor
//                                      1.1,                         // radiusMin
//                                      22,                          // radiusMax
//                                      1.1,                         // orientation
//                                      1.1                          // tilt
//   );

//   PointerRemovedEvent removed =
//       PointerRemovedEvent(0,                           // viewId
//                           Duration(oneDay),            // timeStamp
//                           0,                           // pointer
//                           PointerDeviceKind::Unknown,  // kind
//                           10,                          // device
//                           Offset(101.0, 202.0),        // position
//                           true,                        // obscured
//                           1.1,                         // pressureMin
//                           2.1,                         // pressureMax
//                           110,                         // distanceMax
//                           1.1,                         // radiusMin
//                           22,                          // radiusMax
//                           0,                           // embedderId
//                           nullptr                      // original
//       );
  
//   // PointerAddedEvent.copyWith()
//   std::shared_ptr<PointerEvent> add_event = added.copyWith(
//       std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
//       std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
//       std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
//       std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
//       std::nullopt, std::nullopt);
//   PointerAddedEvent empty_add = PointerAddedEvent();
//   EXPECT_EQ(add_event->getTimeStamp(), twoDay);
//   EXPECT_EQ(add_event->getPointer(), empty_add.getPointer());
//   EXPECT_EQ(add_event->getKind(), added.getKind());
//   EXPECT_EQ(add_event->getDevice(), added.getDevice());
//   EXPECT_EQ(add_event->getPosition(), position);
//   EXPECT_EQ(add_event->getDelta(), empty_add.getDelta());
//   EXPECT_EQ(add_event->getButtons(), added.getButtons());
//   EXPECT_EQ(add_event->isDown(), empty_add.isDown());
//   EXPECT_EQ(add_event->isObscured(), added.isObscured());
//   EXPECT_EQ(add_event->getPressure(), empty_add.getPressure());
//   EXPECT_EQ(add_event->getPressureMin(), added.getPressureMin());
//   EXPECT_EQ(add_event->getPressureMax(), added.getPressureMax());
//   EXPECT_EQ(add_event->getDistance(), added.getDistance());
//   EXPECT_EQ(add_event->getDistanceMax(), added.getDistanceMax());
//   EXPECT_EQ(add_event->getSize(), empty_add.getSize());
//   EXPECT_EQ(add_event->getRadiusMajor(), empty_add.getRadiusMajor());
//   EXPECT_EQ(add_event->getRadiusMinor(), empty_add.getRadiusMinor());
//   EXPECT_EQ(add_event->getRadiusMin(), added.getRadiusMin());
//   EXPECT_EQ(add_event->getRadiusMax(), added.getRadiusMax());
//   EXPECT_EQ(add_event->getOrientation(), added.getOrientation());
//   EXPECT_EQ(add_event->getTilt(), added.getTilt());
//   EXPECT_EQ(add_event->isSynthesized(), empty_add.isSynthesized());
//   // PointerHoverEvent.Copywith()

//   // PointerDownEvent.copyWith()
  
//   // PointerMoveEvent.copyWith()
  
//   // PointerUpEvent.copyWith()
  
//   // PointerRemovedEvent.copyWith()
// }


}  // namespace testing
}  // namespace keels