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

  void expectTransformedEvent(
    std::shared_ptr<PointerEvent> original,
    const Matrix4& transform,
    const Offset* localDelta,
    const Offset* localPosition) {
  EXPECT_EQ(original->getPosition(), original->getLocalPosition());
  EXPECT_EQ(original->getDelta(), original->getLocalDelta());
  EXPECT_EQ(original->getOriginal().get(), nullptr);
  EXPECT_EQ(original->getTransform(), nullptr);

  std::shared_ptr<keels::Matrix4> m4 = std::make_shared<Matrix4>(transform);
  // std::shared_ptr<PointerEvent> p = std::make_shared<PointerEvent>(original);
  std::shared_ptr<PointerEvent> transformed = original->transformed(m4);
  EXPECT_TRUE(transformed->getTransform() == m4);
  EXPECT_EQ(transformed->getLocalDelta(), localDelta ? *localDelta : original->getLocalDelta());
  EXPECT_EQ(transformed->getLocalPosition(), localPosition ? *localPosition : original->getLocalPosition());

  EXPECT_EQ(transformed->getButtons(), original->getButtons());
  EXPECT_EQ(transformed->getDelta(), original->getDelta());
  EXPECT_EQ(transformed->getDevice(), original->getDevice());
  EXPECT_EQ(transformed->getDistance(), original->getDistance());
  EXPECT_EQ(transformed->getDistanceMax(), original->getDistanceMax());
  EXPECT_EQ(transformed->getDistanceMin(), original->getDistanceMin());
  EXPECT_EQ(transformed->isDown(), original->isDown());
  EXPECT_EQ(transformed->getKind(), original->getKind());
  EXPECT_EQ(transformed->isObscured(), original->isObscured());
  EXPECT_EQ(transformed->getOrientation(), original->getOrientation());
  EXPECT_EQ(transformed->getPlatformData(), original->getPlatformData());
  EXPECT_EQ(transformed->getPointer(), original->getPointer());
  EXPECT_EQ(transformed->getPosition(), original->getPosition());
  EXPECT_EQ(transformed->getPressure(), original->getPressure());
  EXPECT_EQ(transformed->getPressureMax(), original->getPressureMax());
  EXPECT_EQ(transformed->getPressureMin(), original->getPressureMin());
  EXPECT_EQ(transformed->getRadiusMajor(), original->getRadiusMajor());
  EXPECT_EQ(transformed->getRadiusMax(), original->getRadiusMax());
  EXPECT_EQ(transformed->getRadiusMin(), original->getRadiusMin());
  EXPECT_EQ(transformed->getRadiusMinor(), original->getRadiusMinor());
  EXPECT_EQ(transformed->getSize(), original->getSize());
  EXPECT_EQ(transformed->isSynthesized(), original->isSynthesized());
  EXPECT_EQ(transformed->getTilt(), original->getTilt());
  EXPECT_EQ(transformed->getTimeStamp(), original->getTimeStamp());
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
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::MOUSE, settings), kPrecisePointerHitSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::STYLUS, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::INVERTEDSTYLUS, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::TOUCH, settings), kTouchSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::UNKNOWN, settings), kTouchSlop);

  EXPECT_EQ(computePanSlop(PointerDeviceKind::MOUSE, settings), kPrecisePointerPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::STYLUS, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::INVERTEDSTYLUS, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::TOUCH, settings), kPanSlop);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::UNKNOWN, settings), kPanSlop);

  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::MOUSE), kPrecisePointerScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::STYLUS), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::INVERTEDSTYLUS), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::TOUCH), kScaleSlop);
  EXPECT_EQ(computeScaleSlop(PointerDeviceKind::UNKNOWN), kScaleSlop);
}

TEST_F(EventsTest, ComputedHitSlopValuesDeferToDeviceValueWhenPointerKindIsTouch) {
  std::optional<DeviceGestureSettings> settings = DeviceGestureSettings(1);

  EXPECT_EQ(computeHitSlop(PointerDeviceKind::MOUSE, settings), kPrecisePointerHitSlop);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::STYLUS, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::INVERTEDSTYLUS, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::TOUCH, settings), 1);
  EXPECT_EQ(computeHitSlop(PointerDeviceKind::UNKNOWN, settings), 1);

  EXPECT_EQ(computePanSlop(PointerDeviceKind::MOUSE, settings), kPrecisePointerPanSlop);
  // Pan slop is 2x touch slop
  EXPECT_EQ(computePanSlop(PointerDeviceKind::STYLUS, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::INVERTEDSTYLUS, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::TOUCH, settings), 2);
  EXPECT_EQ(computePanSlop(PointerDeviceKind::UNKNOWN, settings), 2);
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
  std::shared_ptr<PointerHoverEvent> hover =
      std::make_shared<PointerHoverEvent>(
          0,                          // viewId
          0,                          // embedderId
          Duration(oneDay),           // timeStamp: Duration(days: 1)
          0,                          // pointer
          PointerDeviceKind::UNKNOWN, // kind: PointerDeviceKind.Unknown
          10,                         // device: 10
          Offset(101.0, 202.0),       // position: Offset(101.0, 202.0)
          Offset::zero,               // delta: 默认值
          7,                          // buttons: 7
          true,                       // obscured: true
          1.1,                        // pressureMin: 1.1
          2.1,                        // pressureMax: 2.1
          11,                         // distance: 11
          110,                        // distanceMax: 110
          11,                         // size: 11
          11,                         // radiusMajor: 11
          9,                          // radiusMinor: 9
          1.1,                        // radiusMin: 1.1
          22,                         // radiusMax: 22
          1.1,                        // orientation: 1.1
          1.1,                        // tilt: 1.1
          true                        // synthesized: true
      );

  std::shared_ptr<PointerMoveEvent> move =
      std::make_shared<PointerMoveEvent>(0,                // viewId
                                         0,                // embedderId
                                         Duration(oneDay), // timeStamp
                                         0,                // pointer
                                         PointerDeviceKind::UNKNOWN, // kind
                                         10,                         // device
                                         Offset(101.0, 202.0),       // position
                                         Offset::zero,               // delta
                                         7,                          // buttons
                                         true,                       // obscured
                                         1.0,                        // pressure
                                         1.1, // pressureMin
                                         2.1, // pressureMax
                                         110, // distanceMax
                                         11,  // size
                                         11,  // radiusMajor
                                         9,   // radiusMinor
                                         1.1, // radiusMin
                                         22,  // radiusMax
                                         1.1, // orientation
                                         1.1, // tilt
                                         0,   // platformData
                                         true // synthesized
      );

  // PointerEnterEvent.fromMouseEvent(hover)
  std::shared_ptr<PointerEvent> event = PointerEnterEvent::fromMouseEvent(hover);
  PointerEnterEvent empty = PointerEnterEvent();
  EXPECT_EQ(event->getTimeStamp(), hover->getTimeStamp());
  EXPECT_EQ(event->getPointer(), empty.getPointer());
  EXPECT_EQ(event->getKind(), hover->getKind());
  EXPECT_EQ(event->getDevice(), hover->getDevice());
  EXPECT_EQ(event->getPosition(), hover->getPosition());
  EXPECT_EQ(event->getButtons(), hover->getButtons());
  EXPECT_EQ(event->isDown(), empty.isDown());
  EXPECT_EQ(event->isObscured(), hover->isObscured());
  EXPECT_EQ(event->getPressure(), empty.getPressure());
  EXPECT_EQ(event->getPressureMin(), hover->getPressureMin());
  EXPECT_EQ(event->getPressureMax(), hover->getPressureMax());
  EXPECT_EQ(event->getDistance(), hover->getDistance());
  EXPECT_EQ(event->getDistanceMax(), hover->getDistanceMax());
  EXPECT_EQ(event->getSize(), hover->getSize());
  EXPECT_EQ(event->getRadiusMajor(), hover->getRadiusMajor());
  EXPECT_EQ(event->getRadiusMinor(), hover->getRadiusMinor());
  EXPECT_EQ(event->getRadiusMin(), hover->getRadiusMin());
  EXPECT_EQ(event->getRadiusMax(), hover->getRadiusMax());
  EXPECT_EQ(event->getOrientation(), hover->getOrientation());
  EXPECT_EQ(event->getTilt(), hover->getTilt());
  EXPECT_EQ(event->isSynthesized(), hover->isSynthesized());

  // PointerExitEvent.fromMouseEvent(hover)
  std::shared_ptr<PointerEvent> event_1 = PointerExitEvent::fromMouseEvent(hover);
  PointerExitEvent empty_1 = PointerExitEvent();
  EXPECT_EQ(event_1->getTimeStamp(), hover->getTimeStamp());
  EXPECT_EQ(event_1->getPointer(), empty_1.getPointer());
  EXPECT_EQ(event_1->getKind(), hover->getKind());
  EXPECT_EQ(event_1->getDevice(), hover->getDevice());
  EXPECT_EQ(event_1->getPosition(), hover->getPosition());
  EXPECT_EQ(event_1->getButtons(), hover->getButtons());
  EXPECT_EQ(event_1->isDown(), empty_1.isDown());
  EXPECT_EQ(event_1->isObscured(), hover->isObscured());
  EXPECT_EQ(event_1->getPressure(), empty_1.getPressure());
  EXPECT_EQ(event_1->getPressureMin(), hover->getPressureMin());
  EXPECT_EQ(event_1->getPressureMax(), hover->getPressureMax());
  EXPECT_EQ(event_1->getDistance(), hover->getDistance());
  EXPECT_EQ(event_1->getDistanceMax(), hover->getDistanceMax());
  EXPECT_EQ(event_1->getSize(), hover->getSize());
  EXPECT_EQ(event_1->getRadiusMajor(), hover->getRadiusMajor());
  EXPECT_EQ(event_1->getRadiusMinor(), hover->getRadiusMinor());
  EXPECT_EQ(event_1->getRadiusMin(), hover->getRadiusMin());
  EXPECT_EQ(event_1->getRadiusMax(), hover->getRadiusMax());
  EXPECT_EQ(event_1->getOrientation(), hover->getOrientation());
  EXPECT_EQ(event_1->getTilt(), hover->getTilt());
  EXPECT_EQ(event_1->isSynthesized(), hover->isSynthesized());

  // PointerEnterEvent.fromMouseEvent(move)
  std::shared_ptr<PointerEvent> event_2 = PointerEnterEvent::fromMouseEvent(move);
  PointerEnterEvent empty_2 = PointerEnterEvent();
  EXPECT_EQ(event_2->getTimeStamp(), move->getTimeStamp());
  EXPECT_EQ(event_2->getPointer(), empty_2.getPointer());
  EXPECT_EQ(event_2->getKind(), move->getKind());
  EXPECT_EQ(event_2->getDevice(), move->getDevice());
  EXPECT_EQ(event_2->getPosition(), move->getPosition());
  EXPECT_EQ(event_2->getButtons(), move->getButtons());
  EXPECT_EQ(event_2->isDown(), move->isDown());
  EXPECT_EQ(event_2->isObscured(), move->isObscured());
  EXPECT_EQ(event_2->getPressure(), empty_2.getPressure());
  EXPECT_EQ(event_2->getPressureMin(), move->getPressureMin());
  EXPECT_EQ(event_2->getPressureMax(), move->getPressureMax());
  EXPECT_EQ(event_2->getDistance(), move->getDistance());
  EXPECT_EQ(event_2->getDistanceMax(), move->getDistanceMax());
  EXPECT_EQ(event_2->getSize(), move->getSize());
  EXPECT_EQ(event_2->getRadiusMajor(), move->getRadiusMajor());
  EXPECT_EQ(event_2->getRadiusMinor(), move->getRadiusMinor());
  EXPECT_EQ(event_2->getRadiusMin(), move->getRadiusMin());
  EXPECT_EQ(event_2->getRadiusMax(), move->getRadiusMax());
  EXPECT_EQ(event_2->getOrientation(), move->getOrientation());
  EXPECT_EQ(event_2->getTilt(), move->getTilt());
  EXPECT_EQ(event_2->isSynthesized(), move->isSynthesized());

  // PointerExitEvent.fromMouseEvent(move)
  std::shared_ptr<PointerEvent> event_3 = PointerExitEvent::fromMouseEvent(move);
  PointerExitEvent empty_3 = PointerExitEvent();
  EXPECT_EQ(event_3->getTimeStamp(), move->getTimeStamp());
  EXPECT_EQ(event_3->getPointer(), empty_3.getPointer());
  EXPECT_EQ(event_3->getKind(), move->getKind());
  EXPECT_EQ(event_3->getDevice(), move->getDevice());
  EXPECT_EQ(event_3->getPosition(), move->getPosition());
  EXPECT_EQ(event_3->getButtons(), move->getButtons());
  EXPECT_EQ(event_3->isDown(), move->isDown());
  EXPECT_EQ(event_3->isObscured(), move->isObscured());
  EXPECT_EQ(event_3->getPressure(), empty_3.getPressure());
  EXPECT_EQ(event_3->getPressureMin(), move->getPressureMin());
  EXPECT_EQ(event_3->getPressureMax(), move->getPressureMax());
  EXPECT_EQ(event_3->getDistance(), move->getDistance());
  EXPECT_EQ(event_3->getDistanceMax(), move->getDistanceMax());
  EXPECT_EQ(event_3->getSize(), move->getSize());
  EXPECT_EQ(event_3->getRadiusMajor(), move->getRadiusMajor());
  EXPECT_EQ(event_3->getRadiusMinor(), move->getRadiusMinor());
  EXPECT_EQ(event_3->getRadiusMin(), move->getRadiusMin());
  EXPECT_EQ(event_3->getRadiusMax(), move->getRadiusMax());
  EXPECT_EQ(event_3->getOrientation(), move->getOrientation());
  EXPECT_EQ(event_3->getTilt(), move->getTilt());
  EXPECT_EQ(event_3->isSynthesized(), move->isSynthesized());
}

TEST_F(EventsTest, CopyWith) {
  const Offset position = Offset::zero;
  auto hours = std::chrono::hours(24); // 1 day
  auto oneDay =
      std::chrono::duration_cast<std::chrono::milliseconds>(hours).count();
  auto twoHour = std::chrono::hours(24 * 2); // 2 days
  auto twoDay_count =
      std::chrono::duration_cast<std::chrono::milliseconds>(twoHour).count();
  auto twoDay = Duration(twoDay_count);
  PointerAddedEvent added =
      PointerAddedEvent(0,                           // viewId
                        Duration(oneDay),            // timeStamp
                        0,                           // pointer
                        PointerDeviceKind::UNKNOWN,  // kind
                        10,                          // device
                        Offset(101.0, 202.0),        // position
                        true,                        // obscured
                        1.1,                         // pressureMin
                        2.1,                         // pressureMax
                        11,                          // distance
                        110,                         // distanceMax
                        1.1,                         // radiusMin
                        22,                          // radiusMax
                        1.1,                         // orientation
                        1.1,                         // tilt
                        0                            // embedderId
      );

  PointerHoverEvent hover =
      PointerHoverEvent(0,                           // viewId
                        0,                           // embedderId
                        Duration(oneDay),            // timeStamp
                        0,                           // pointer
                        PointerDeviceKind::UNKNOWN,  // kind
                        10,                          // device
                        Offset(101.0, 202.0),        // position
                        Offset::zero,              // delta
                        7,                           // buttons
                        true,                        // obscured
                        1.1,                         // pressureMin
                        2.1,                         // pressureMax
                        11,                          // distance
                        110,                         // distanceMax
                        11,                          // size
                        11,                          // radiusMajor
                        9,                           // radiusMinor
                        1.1,                         // radiusMin
                        22,                          // radiusMax
                        1.1,                         // orientation
                        1.1,                         // tilt
                        true                         // synthesized
      );

  PointerDownEvent down = PointerDownEvent(0,                 // viewId
                                           0,                 // embedderId
                                           Duration(oneDay),  // timeStamp
                                           1,                 // pointer
                                           PointerDeviceKind::UNKNOWN,  // kind
                                           10,                    // device
                                           Offset(101.0, 202.0),  // position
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
                                           1.1                    // tilt
  );

  PointerMoveEvent move = PointerMoveEvent(0,                 // viewId
                                           0,                 // embedderId
                                           Duration(oneDay),  // timeStamp
                                           1,                 // pointer
                                           PointerDeviceKind::UNKNOWN,  // kind
                                           10,                    // device
                                           Offset(101.0, 202.0),  // position
                                           Offset(1.0, 2.0),      // delta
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

  PointerUpEvent up = PointerUpEvent(0,                           // viewId
                                     0,                           // embedderId
                                     Duration(oneDay),            // timeStamp
                                     1,                           // pointer
                                     PointerDeviceKind::UNKNOWN,  // kind
                                     10,                          // device
                                     Offset(101.0, 202.0),        // position
                                     7,                           // buttons
                                     true,                        // obscured
                                     0.0,                         // pressure
                                     1.1,                         // pressureMin
                                     2.1,                         // pressureMax
                                     0.0,                         // distance
                                     110,                         // distanceMax
                                     11,                          // size
                                     11,                          // radiusMajor
                                     9,                           // radiusMinor
                                     1.1,                         // radiusMin
                                     22,                          // radiusMax
                                     1.1,                         // orientation
                                     1.1                          // tilt
  );

  PointerRemovedEvent removed =
      PointerRemovedEvent(0,                           // viewId
                          Duration(oneDay),            // timeStamp
                          0,                           // pointer
                          PointerDeviceKind::UNKNOWN,  // kind
                          10,                          // device
                          Offset(101.0, 202.0),        // position
                          true,                        // obscured
                          1.1,                         // pressureMin
                          2.1,                         // pressureMax
                          110,                         // distanceMax
                          1.1,                         // radiusMin
                          22,                          // radiusMax
                          0,                           // embedderId
                          nullptr                      // original
      );
  
  // PointerAddedEvent.copyWith()
  std::shared_ptr<PointerEvent> add_event = added.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerAddedEvent empty_add = PointerAddedEvent();
  EXPECT_EQ(add_event->getTimeStamp(), twoDay);
  EXPECT_EQ(add_event->getPointer(), empty_add.getPointer());
  EXPECT_EQ(add_event->getKind(), added.getKind());
  EXPECT_EQ(add_event->getDevice(), added.getDevice());
  EXPECT_EQ(add_event->getPosition(), position);
  EXPECT_EQ(add_event->getDelta(), empty_add.getDelta());
  EXPECT_EQ(add_event->getButtons(), added.getButtons());
  EXPECT_EQ(add_event->isDown(), empty_add.isDown());
  EXPECT_EQ(add_event->isObscured(), added.isObscured());
  EXPECT_EQ(add_event->getPressure(), empty_add.getPressure());
  EXPECT_EQ(add_event->getPressureMin(), added.getPressureMin());
  EXPECT_EQ(add_event->getPressureMax(), added.getPressureMax());
  EXPECT_EQ(add_event->getDistance(), added.getDistance());
  EXPECT_EQ(add_event->getDistanceMax(), added.getDistanceMax());
  EXPECT_EQ(add_event->getSize(), empty_add.getSize());
  EXPECT_EQ(add_event->getRadiusMajor(), empty_add.getRadiusMajor());
  EXPECT_EQ(add_event->getRadiusMinor(), empty_add.getRadiusMinor());
  EXPECT_EQ(add_event->getRadiusMin(), added.getRadiusMin());
  EXPECT_EQ(add_event->getRadiusMax(), added.getRadiusMax());
  EXPECT_EQ(add_event->getOrientation(), added.getOrientation());
  EXPECT_EQ(add_event->getTilt(), added.getTilt());
  EXPECT_EQ(add_event->isSynthesized(), empty_add.isSynthesized());
  // PointerHoverEvent.Copywith()
  std::shared_ptr<PointerEvent> hover_event = hover.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerHoverEvent empty_hover = PointerHoverEvent();
  EXPECT_EQ(hover_event->getTimeStamp(), twoDay);
  EXPECT_EQ(hover_event->getPointer(), empty_hover.getPointer());
  EXPECT_EQ(hover_event->getKind(), hover.getKind());
  EXPECT_EQ(hover_event->getDevice(), hover.getDevice());
  EXPECT_EQ(hover_event->getPosition(), position);
  EXPECT_EQ(hover_event->getDelta(), empty_hover.getDelta());
  EXPECT_EQ(hover_event->getButtons(), hover.getButtons());
  EXPECT_EQ(hover_event->isDown(), empty_hover.isDown());
  EXPECT_EQ(hover_event->isObscured(), hover.isObscured());
  EXPECT_EQ(hover_event->getPressure(), empty_hover.getPressure());
  EXPECT_EQ(hover_event->getPressureMin(), hover.getPressureMin());
  EXPECT_EQ(hover_event->getPressureMax(), hover.getPressureMax());
  EXPECT_EQ(hover_event->getDistance(), hover.getDistance());
  EXPECT_EQ(hover_event->getDistanceMax(), hover.getDistanceMax());
  EXPECT_EQ(hover_event->getSize(), hover.getSize());
  EXPECT_EQ(hover_event->getRadiusMajor(), hover.getRadiusMajor());
  EXPECT_EQ(hover_event->getRadiusMinor(), hover.getRadiusMinor());
  EXPECT_EQ(hover_event->getRadiusMin(), hover.getRadiusMin());
  EXPECT_EQ(hover_event->getRadiusMax(), hover.getRadiusMax());
  EXPECT_EQ(hover_event->getOrientation(), hover.getOrientation());
  EXPECT_EQ(hover_event->getTilt(), hover.getTilt());
  EXPECT_EQ(hover_event->isSynthesized(), hover.isSynthesized());
  // PointerDownEvent.copyWith()
    std::shared_ptr<PointerEvent> down_event = down.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerDownEvent empty_down = PointerDownEvent();
  EXPECT_EQ(down_event->getTimeStamp(), twoDay);
  EXPECT_EQ(down_event->getPointer(), down.getPointer());
  EXPECT_EQ(down_event->getKind(), down.getKind());
  EXPECT_EQ(down_event->getDevice(), down.getDevice());
  EXPECT_EQ(down_event->getPosition(), position);
  EXPECT_EQ(down_event->getDelta(), empty_down.getDelta());
  EXPECT_EQ(down_event->getButtons(), down.getButtons());
  EXPECT_EQ(down_event->isDown(), empty_down.isDown());
  EXPECT_EQ(down_event->isObscured(), down.isObscured());
  EXPECT_EQ(down_event->getPressure(), empty_down.getPressure());
  EXPECT_EQ(down_event->getPressureMin(), down.getPressureMin());
  EXPECT_EQ(down_event->getPressureMax(), down.getPressureMax());
  EXPECT_EQ(down_event->getDistance(), down.getDistance());
  EXPECT_EQ(down_event->getDistanceMax(), down.getDistanceMax());
  EXPECT_EQ(down_event->getSize(), down.getSize());
  EXPECT_EQ(down_event->getRadiusMajor(), down.getRadiusMajor());
  EXPECT_EQ(down_event->getRadiusMinor(), down.getRadiusMinor());
  EXPECT_EQ(down_event->getRadiusMin(), down.getRadiusMin());
  EXPECT_EQ(down_event->getRadiusMax(), down.getRadiusMax());
  EXPECT_EQ(down_event->getOrientation(), down.getOrientation());
  EXPECT_EQ(down_event->getTilt(), down.getTilt());
  EXPECT_EQ(down_event->isSynthesized(), empty_down.isSynthesized());
  // PointerMoveEvent.copyWith()
    std::shared_ptr<PointerEvent> move_event = move.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerMoveEvent empty_move = PointerMoveEvent();
  EXPECT_EQ(move_event->getTimeStamp(), twoDay);
  EXPECT_EQ(move_event->getPointer(), move.getPointer());
  EXPECT_EQ(move_event->getKind(), move.getKind());
  EXPECT_EQ(move_event->getDevice(), move.getDevice());
  EXPECT_EQ(move_event->getPosition(), position);
  EXPECT_EQ(move_event->getDelta(), move.getDelta());
  EXPECT_EQ(move_event->getButtons(), move.getButtons());
  EXPECT_EQ(move_event->isDown(), move.isDown());
  EXPECT_EQ(move_event->isObscured(), move.isObscured());
  EXPECT_EQ(move_event->getPressure(), empty_move.getPressure());
  EXPECT_EQ(move_event->getPressureMin(), move.getPressureMin());
  EXPECT_EQ(move_event->getPressureMax(), move.getPressureMax());
  EXPECT_EQ(move_event->getDistance(), move.getDistance());
  EXPECT_EQ(move_event->getDistanceMax(), move.getDistanceMax());
  EXPECT_EQ(move_event->getSize(), move.getSize());
  EXPECT_EQ(move_event->getRadiusMajor(), move.getRadiusMajor());
  EXPECT_EQ(move_event->getRadiusMinor(), move.getRadiusMinor());
  EXPECT_EQ(move_event->getRadiusMin(), move.getRadiusMin());
  EXPECT_EQ(move_event->getRadiusMax(), move.getRadiusMax());
  EXPECT_EQ(move_event->getOrientation(), move.getOrientation());
  EXPECT_EQ(move_event->getTilt(), move.getTilt());
  EXPECT_EQ(move_event->isSynthesized(), move.isSynthesized());
  // PointerUpEvent.copyWith()
    std::shared_ptr<PointerEvent> up_event = up.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerUpEvent empty_up = PointerUpEvent();
  EXPECT_EQ(up_event->getTimeStamp(), twoDay);
  EXPECT_EQ(up_event->getPointer(), up.getPointer());
  EXPECT_EQ(up_event->getKind(), up.getKind());
  EXPECT_EQ(up_event->getDevice(), up.getDevice());
  EXPECT_EQ(up_event->getPosition(), position);
  EXPECT_EQ(up_event->getDelta(), up.getDelta());
  EXPECT_EQ(up_event->getButtons(), up.getButtons());
  EXPECT_EQ(up_event->isDown(), empty_up.isDown());
  EXPECT_EQ(up_event->isObscured(), up.isObscured());
  EXPECT_EQ(up_event->getPressure(), empty_up.getPressure());
  EXPECT_EQ(up_event->getPressureMin(), up.getPressureMin());
  EXPECT_EQ(up_event->getPressureMax(), up.getPressureMax());
  EXPECT_EQ(up_event->getDistance(), up.getDistance());
  EXPECT_EQ(up_event->getDistanceMax(), up.getDistanceMax());
  EXPECT_EQ(up_event->getSize(), up.getSize());
  EXPECT_EQ(up_event->getRadiusMajor(), up.getRadiusMajor());
  EXPECT_EQ(up_event->getRadiusMinor(), up.getRadiusMinor());
  EXPECT_EQ(up_event->getRadiusMin(), up.getRadiusMin());
  EXPECT_EQ(up_event->getRadiusMax(), up.getRadiusMax());
  EXPECT_EQ(up_event->getOrientation(), up.getOrientation());
  EXPECT_EQ(up_event->getTilt(), up.getTilt());
  EXPECT_EQ(up_event->isSynthesized(), empty_up.isSynthesized());
  // PointerRemovedEvent.copyWith()
    std::shared_ptr<PointerEvent> removed_event = removed.copyWith(
      std::nullopt, std::nullopt, twoDay, std::nullopt, std::nullopt,
      std::nullopt, position, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt,
      std::nullopt, std::nullopt);
  PointerRemovedEvent empty_removed = PointerRemovedEvent();
  EXPECT_EQ(removed_event->getTimeStamp(), twoDay);
  EXPECT_EQ(removed_event->getPointer(), empty_removed.getPointer());
  EXPECT_EQ(removed_event->getKind(), removed.getKind());
  EXPECT_EQ(removed_event->getDevice(), removed.getDevice());
  EXPECT_EQ(removed_event->getPosition(), position);
  EXPECT_EQ(removed_event->getDelta(), empty_removed.getDelta());
  EXPECT_EQ(removed_event->getButtons(), removed.getButtons());
  EXPECT_EQ(removed_event->isDown(), empty_removed.isDown());
  EXPECT_EQ(removed_event->isObscured(), removed.isObscured());
  EXPECT_EQ(removed_event->getPressure(), empty_removed.getPressure());
  EXPECT_EQ(removed_event->getPressureMin(), removed.getPressureMin());
  EXPECT_EQ(removed_event->getPressureMax(), removed.getPressureMax());
  EXPECT_EQ(removed_event->getDistance(), empty_removed.getDistance());
  EXPECT_EQ(removed_event->getDistanceMax(), removed.getDistanceMax());
  EXPECT_EQ(removed_event->getSize(), empty_removed.getSize());
  EXPECT_EQ(removed_event->getRadiusMajor(), empty_removed.getRadiusMajor());
  EXPECT_EQ(removed_event->getRadiusMinor(), empty_removed.getRadiusMinor());
  EXPECT_EQ(removed_event->getRadiusMin(), removed.getRadiusMin());
  EXPECT_EQ(removed_event->getRadiusMax(), removed.getRadiusMax());
  EXPECT_EQ(removed_event->getOrientation(), empty_removed.getOrientation());
  EXPECT_EQ(removed_event->getTilt(), empty_removed.getTilt());
  EXPECT_EQ(removed_event->isSynthesized(), empty_removed.isSynthesized());
}

TEST_F(EventsTest, TransformingEvents) {
  Matrix4 origin = Matrix4::identity();
  origin.scale(2.0, 2.0, 1.0);
  Matrix4 transform =
      origin.multiply(Matrix4::translationValues(10.0, 20.0, 0.0));
  Offset localPosition = {60, 100};
  Offset localDelta = {10, 10};

  std::shared_ptr<PointerEvent> added =
      std::make_shared<PointerAddedEvent>(1,               // viewId
                                          Duration(2000),  // timeStamp
                                          1,               // pointer
                                          PointerDeviceKind::MOUSE,  // kind
                                          1,                         // device
                                          Offset(20, 30),            // position
                                          true,                      // obscured
                                          10,  // pressureMin
                                          60,  // pressureMax
                                          12,  // distance
                                          24,  // distanceMax
                                          10,  // radiusMin
                                          22,  // radiusMax
                                          2,   // orientation
                                          4,   // tilt
                                          0    // embedderId
      );
  expectTransformedEvent(added, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> cancel =
      std::make_shared<PointerCancelEvent>(0,               // viewId
                                           0,               // embedderId
                                           Duration(2000),  // timeStamp
                                           45,              // pointer
                                           PointerDeviceKind::MOUSE,  // kind
                                           1,                         // device
                                           Offset(20, 30),  // position
                                           4,               // buttons
                                           true,            // obscured
                                           10,              // pressureMin
                                           60,              // pressureMax
                                           12,              // distance
                                           24,              // distanceMax
                                           10,              // size
                                           33,              // radiusMajor
                                           44,              // radiusMinor
                                           10,              // radiusMin
                                           50,              // radiusMax
                                           2,               // orientation
                                           4                // tilt
      );
  expectTransformedEvent(cancel, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> down =
      std::make_shared<PointerDownEvent>(0,               // viewId
                                         0,               // embedderId
                                         Duration(2000),  // timeStamp
                                         45,              // pointer
                                         PointerDeviceKind::MOUSE,  // kind
                                         1,                         // device
                                         Offset(20, 30),            // position
                                         4,                         // buttons
                                         true,                      // obscured
                                         34,                        // pressure
                                         10,  // pressureMin
                                         60,  // pressureMax
                                         24,  // distanceMax
                                         10,  // size
                                         33,  // radiusMajor
                                         44,  // radiusMinor
                                         10,  // radiusMin
                                         50,  // radiusMax
                                         2,   // orientation
                                         4    // tilt
      );
  expectTransformedEvent(down, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> enter =
      std::make_shared<PointerEnterEvent>(0,               // viewId
                                          0,               // embedderId
                                          Duration(2000),  // timeStamp
                                          0,               // pointer
                                          PointerDeviceKind::MOUSE,  // kind
                                          1,                         // device
                                          Offset(20, 30),            // position
                                          Offset(5, 5),              // delta
                                          4,                         // buttons
                                          false,                     // down
                                          true,                      // obscured
                                          10,   // pressureMin
                                          60,   // pressureMax
                                          12,   // distance
                                          24,   // distanceMax
                                          10,   // size
                                          33,   // radiusMajor
                                          44,   // radiusMinor
                                          10,   // radiusMin
                                          50,   // radiusMax
                                          2,    // orientation
                                          4,    // tilt
                                          true  // synthesized
      );
  expectTransformedEvent(enter, transform, &localDelta, &localPosition);

  std::shared_ptr<PointerEvent> exit =
      std::make_shared<PointerExitEvent>(0,               // viewId
                                         0,               // embedderId
                                         Duration(2000),  // timeStamp
                                         0,               // pointer
                                         PointerDeviceKind::MOUSE,  // kind
                                         1,                         // device
                                         Offset(20, 30),            // position
                                         Offset(5, 5),              // delta
                                         4,                         // buttons
                                         false,                     // down
                                         true,                      // obscured
                                         10,   // pressureMin
                                         60,   // pressureMax
                                         12,   // distance
                                         24,   // distanceMax
                                         10,   // size
                                         33,   // radiusMajor
                                         44,   // radiusMinor
                                         10,   // radiusMin
                                         50,   // radiusMax
                                         2,    // orientation
                                         4,    // tilt
                                         true  // synthesized
      );
  expectTransformedEvent(exit, transform, &localDelta, &localPosition);

  std::shared_ptr<PointerEvent> hover =
      std::make_shared<PointerHoverEvent>(0,               // viewId
                                          0,               // embedderId
                                          Duration(2000),  // timeStamp
                                          0,               // pointer
                                          PointerDeviceKind::MOUSE,  // kind
                                          1,                         // device
                                          Offset(20, 30),            // position
                                          Offset(5, 5),              // delta
                                          4,                         // buttons
                                          true,                      // obscured
                                          10,   // pressureMin
                                          60,   // pressureMax
                                          12,   // distance
                                          24,   // distanceMax
                                          10,   // size
                                          33,   // radiusMajor
                                          44,   // radiusMinor
                                          10,   // radiusMin
                                          50,   // radiusMax
                                          2,    // orientation
                                          4,    // tilt
                                          true  // synthesized
      );
  expectTransformedEvent(hover, transform, &localDelta, &localPosition);

  std::shared_ptr<PointerEvent> move =
      std::make_shared<PointerMoveEvent>(0,               // viewId
                                         0,               // embedderId
                                         Duration(2000),  // timeStamp
                                         45,              // pointer
                                         PointerDeviceKind::MOUSE,  // kind
                                         1,                         // device
                                         Offset(20, 30),            // position
                                         Offset(5, 5),              // delta
                                         4,                         // buttons
                                         true,                      // obscured
                                         34,                        // pressure
                                         10,   // pressureMin
                                         60,   // pressureMax
                                         24,   // distanceMax
                                         10,   // size
                                         33,   // radiusMajor
                                         44,   // radiusMinor
                                         10,   // radiusMin
                                         50,   // radiusMax
                                         2,    // orientation
                                         4,    // tilt
                                         10,   // platformData
                                         true  // synthesized
      );
  expectTransformedEvent(move, transform, &localDelta, &localPosition);

  std::shared_ptr<PointerEvent> remove =
      std::make_shared<PointerRemovedEvent>(0,               // viewId
                                            Duration(2000),  // timeStamp
                                            0,               // pointer
                                            PointerDeviceKind::MOUSE,  // kind
                                            1,                         // device
                                            Offset(20, 30),  // position
                                            true,            // obscured
                                            10,              // pressureMin
                                            60,              // pressureMax
                                            24,              // distanceMax
                                            10,              // radiusMin
                                            50,              // radiusMax
                                            0,               // embedderId
                                            nullptr          // original
      );
  expectTransformedEvent(remove, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> scroll =
      std::make_shared<PointerScrollEvent>(0,               // viewId
                                           0,               // embedderId
                                           Duration(2000),  // timeStamp
                                           0,               // pointer
                                           PointerDeviceKind::MOUSE,  // kind
                                           1,                         // device
                                           Offset(20, 30),  // position
                                           Offset::zero     // scrollDelta
      );
  expectTransformedEvent(scroll, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> zoomstart =
      std::make_shared<PointerPanZoomStartEvent>(0,               // viewId
                                                 0,               // embedderId
                                                 Duration(2000),  // timeStamp
                                                 0,               // pointer
                                                 1,               // device
                                                 Offset(20, 30),  // position
                                                 false            // synthesized
      );
  expectTransformedEvent(zoomstart, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> zoomupdate =
      std::make_shared<PointerPanZoomUpdateEvent>(0,               // viewId
                                                  0,               // embedderId
                                                  Duration(2000),  // timeStamp
                                                  0,               // pointer
                                                  1,               // device
                                                  Offset(20, 30),  // position
                                                  Offset::zero,    // pan
                                                  Offset::zero,    // panDelta
                                                  1.0,             // scale
                                                  0.0,             // rotation
                                                  false  // synthesized
      );
  expectTransformedEvent(zoomupdate, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> zoomend =
      std::make_shared<PointerPanZoomEndEvent>(0,               // viewId
                                               0,               // embedderId
                                               Duration(2000),  // timeStamp
                                               0,               // pointer
                                               1,               // device
                                               Offset(20, 30),  // position
                                               false            // synthesized
      );
  expectTransformedEvent(zoomend, transform, nullptr, &localPosition);

  std::shared_ptr<PointerEvent> up =
      std::make_shared<PointerUpEvent>(0,                         // viewId
                                       0,                         // embedderId
                                       Duration(2000),            // timeStamp
                                       45,                        // pointer
                                       PointerDeviceKind::MOUSE,  // kind
                                       1,                         // device
                                       Offset(20, 30),            // position
                                       4,                         // buttons
                                       true,                      // obscured
                                       34,                        // pressure
                                       10,                        // pressureMin
                                       60,                        // pressureMax
                                       12,                        // distance
                                       24,                        // distanceMax
                                       10,                        // size
                                       33,                        // radiusMajor
                                       44,                        // radiusMinor
                                       10,                        // radiusMin
                                       50,                        // radiusMax
                                       2,                         // orientation
                                       4                          // tilt
      );
  expectTransformedEvent(up, transform, nullptr, &localPosition);
}
}  // namespace testing
}  // namespace keels