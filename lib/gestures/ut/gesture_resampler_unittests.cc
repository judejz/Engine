#include "events.h"
#include "flutter/testing/testing.h"
#include "gtest/gtest.h"
#include "resampler.h"

namespace keels {
namespace testing {
class ResamplerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // TestWidgetsFlutterBinding::EnsureInitialized();
  }

  void TearDown() override {}

  std::shared_ptr<PointerEvent>
  createSimulatedPointerAddedEvent(int timeStampUs, double x, double y) {
    return std::make_shared<PointerAddedEvent>(
        0,                         // viewId
        Duration(timeStampUs),     // timeStamp
        0,                         // pointer
        PointerDeviceKind::TOUCH,  // kind
        10,                        // device
        Offset(x, y),              // position
        false,                     // obscured
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        0.0,                       // distance
        0.0,                       // distanceMax
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0.0,                       // orientation
        0.0,                       // tilt
        0                          // embedderId
    );
  }

  std::shared_ptr<PointerEvent>
  createSimulatedPointerRemovedEvent(int timeStampUs, double x, double y) {
    return std::make_shared<PointerRemovedEvent>(
        0,                         // viewId
        Duration(timeStampUs),     // timeStamp
        0,                         // pointer
        PointerDeviceKind::TOUCH,  // kind
        0,                         // device
        Offset(x, y),              // position
        false,                     // obscured
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        0.0,                       // distanceMax
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0,                         // embedderId
        nullptr                    // original
    );
  }

  std::shared_ptr<PointerEvent> createSimulatedPointerDownEvent(int timeStampUs,
                                                                double x,
                                                                double y) {
    return std::make_shared<PointerDownEvent>(
        0,                         // viewId
        0,                         // embedderId
        Duration(timeStampUs),     // timeStamp
        0,                         // pointer
        PointerDeviceKind::TOUCH,  // kind
        0,                         // device
        Offset(x, y),              // position
        kPrimaryButton,            // buttons
        false,                     // obscured
        1.0,                       // pressure
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        0.0,                       // distanceMax
        0.0,                       // size
        0.0,                       // radiusMajor
        0.0,                       // radiusMinor
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0.0,                       // orientation
        0.0                        // tilt
    );
  }

  std::shared_ptr<PointerEvent> createSimulatedPointerMoveEvent(int timeStampUs,
                                                                double x,
                                                                double y,
                                                                double deltaX,
                                                                double deltaY) {
    return std::make_shared<PointerMoveEvent>(
        0,                         // viewId
        0,                         // embedderId
        Duration(timeStampUs),     // timeStamp
        0,                         // pointer
        PointerDeviceKind::TOUCH,  // kind
        0,                         // device
        Offset(x, y),              // position
        Offset(deltaX, deltaY),    // delta
        kPrimaryButton,            // buttons
        false,                     // obscured
        1.0,                       // pressure
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        0.0,                       // distanceMax
        0.0,                       // size
        0.0,                       // radiusMajor
        0.0,                       // radiusMinor
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0.0,                       // orientation
        0.0,                       // tilt
        0,                         // platformData
        false                      // synthesized
    );
  }

  std::shared_ptr<PointerEvent> createSimulatedPointerHoverEvent(
      int timeStampUs,
      double x,
      double y,
      double deltaX,
      double deltaY) {
    return std::make_shared<PointerHoverEvent>(
        0,                         // viewId
        0,                         // embedderId
        Duration(timeStampUs),     // timeStamp
        0,                         // pointer
        PointerDeviceKind::TOUCH,  // kind: PointerDeviceKind.Unknown
        0,                         // device
        Offset(x, y),              // position
        Offset(deltaX, deltaY),    // delta
        0,                         // buttons
        false,                     // obscured
        1.0,                       // pressureMin
        1.0,                       // pressureMax
        11,                        // distance
        0.0,                       // distanceMax
        0.0,                       // size
        0.0,                       // radiusMajor
        0.0,                       // radiusMinor
        0.0,                       // radiusMin
        0.0,                       // radiusMax
        0.0,                       // orientation
        0.0,                       // tilt
        false                      // synthesized
    );
  }

  std::shared_ptr<PointerEvent> createSimulatedPointerUpEvent(int timeStampUs,
                                                              double x,
                                                              double y) {
    return std::make_shared<PointerUpEvent>(0,  // viewId
                                            0,  // embedderId
                                            Duration(timeStampUs),  // timeStamp
                                            0,                      // pointer
                                            PointerDeviceKind::TOUCH,  // kind
                                            0,                         // device
                                            Offset(x, y),  // position
                                            0,             // buttons
                                            false,         // obscured
                                            0.0,           // pressure
                                            1.0,           // pressureMin
                                            1.0,           // pressureMax
                                            0.0,           // distance
                                            0.0,           // distanceMax
                                            0.0,           // size
                                            0.0,           // radiusMajor
                                            0.0,           // radiusMinor
                                            0.0,           // radiusMin
                                            0.0,           // radiusMax
                                            0.0,           // orientation
                                            0.0            // tilt
    );
  }
};

TEST_F(ResamplerTest, basic) {
  PointerEventResampler resampler = PointerEventResampler();
  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 50.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerHoverEvent(2000, 10.0, 40.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerDownEvent(2000, 10.0, 40.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(3000, 20.0, 30.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerMoveEvent(4000, 30.0, 20.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerUpEvent(4000, 30.0, 20.0);
  std::shared_ptr<PointerEvent> event6 =
      createSimulatedPointerHoverEvent(5000, 40.0, 10.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event7 =
      createSimulatedPointerHoverEvent(6000, 50.0, 0.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event8 =
      createSimulatedPointerRemovedEvent(6000, 50.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  resampler.addEvent(event6);
  resampler.addEvent(event7);
  resampler.addEvent(event8);

  std::vector<std::shared_ptr<PointerEvent>> result;
  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 0);
  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_EQ(static_cast<int>(result.size()), 1);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 45.0);

  resampler.sample(Duration(2500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_EQ(static_cast<int>(result.size()), 3);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[1]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 35.0);
  EXPECT_EQ(result[1]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[1]->getDelta().dy(), -10.0);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[2]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 35.0);

  resampler.sample(Duration(3500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_EQ(static_cast<int>(result.size()), 4);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 3500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[3]->getPosition().dx(), 25.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 25.0);
  EXPECT_EQ(result[3]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[3]->getDelta().dy(), -10.0);

  resampler.sample(Duration(4500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 4500);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[4]->getPosition().dx(), 35.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 15.0);
  EXPECT_EQ(result[4]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[4]->getDelta().dy(), -10.0);
  EXPECT_EQ(result[4]->getButtons(), kPrimaryButton);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 4500);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[5]->getPosition().dx(), 35.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 15.0);

  resampler.sample(Duration(5500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 7);
  EXPECT_EQ(result[6]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[6]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[6]->getPosition().dx(), 45.0);
  EXPECT_EQ(result[6]->getPosition().dy(), 5.0);
  EXPECT_EQ(result[6]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[6]->getDelta().dy(), -10.0);

  resampler.sample(Duration(6500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 9);
  EXPECT_EQ(result[7]->getTimeStamp().inMicroseconds(), 6500);
  EXPECT_TRUE(result[7]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[7]->getPosition().dx(), 50.0);
  EXPECT_EQ(result[7]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[7]->getDelta().dx(), 5.0);
  EXPECT_EQ(result[7]->getDelta().dy(), -5.0);
  EXPECT_EQ(result[8]->getTimeStamp().inMicroseconds(), 6500);
  EXPECT_TRUE(result[8]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[8]->getPosition().dx(), 50.0);
  EXPECT_EQ(result[8]->getPosition().dy(), 0.0);

  resampler.sample(Duration(7500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 9);
}

TEST_F(ResamplerTest, stream) {
  PointerEventResampler resampler = PointerEventResampler();
  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 50.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerHoverEvent(2000, 10.0, 40.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerDownEvent(2000, 10.0, 40.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(3000, 20.0, 30.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerMoveEvent(4000, 30.0, 20.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerUpEvent(4000, 30.0, 20.0);
  std::shared_ptr<PointerEvent> event6 =
      createSimulatedPointerHoverEvent(5000, 40.0, 10.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event7 =
      createSimulatedPointerHoverEvent(6000, 50.0, 0.0, 10.0, -10.0);
  std::shared_ptr<PointerEvent> event8 =
      createSimulatedPointerRemovedEvent(6000, 50.0, 0.0);
  resampler.addEvent(event0);

  std::vector<std::shared_ptr<PointerEvent>> result;
  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 0);

  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 0);

  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 1);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 45.0);

  resampler.addEvent(event3);
  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 1);

  resampler.sample(Duration(2500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 3);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[1]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 35.0);
  EXPECT_EQ(result[1]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[1]->getDelta().dy(), -10.0);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[2]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 35.0);

  resampler.addEvent(event4);
  resampler.addEvent(event5);
  resampler.sample(Duration(2500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 3);

  resampler.sample(Duration(3500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 3500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[3]->getPosition().dx(), 25.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 25.0);
  EXPECT_EQ(result[3]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[3]->getDelta().dy(), -10.0);

  resampler.addEvent(event6);
  resampler.sample(Duration(3500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);

  resampler.sample(Duration(4500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 4500);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[4]->getPosition().dx(), 35.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 15.0);
  EXPECT_EQ(result[4]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[4]->getDelta().dy(), -10.0);
  EXPECT_EQ(result[4]->getButtons(), kPrimaryButton);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 4500);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[5]->getPosition().dx(), 35.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 15.0);

  resampler.addEvent(event7);
  resampler.addEvent(event8);
  resampler.sample(Duration(4500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
  resampler.sample(Duration(5500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 7);
  EXPECT_EQ(result[6]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[6]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[6]->getPosition().dx(), 45.0);
  EXPECT_EQ(result[6]->getPosition().dy(), 5.0);
  EXPECT_EQ(result[6]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[6]->getDelta().dy(), -10.0);

  resampler.sample(Duration(6500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 9);
  EXPECT_EQ(result[7]->getTimeStamp().inMicroseconds(), 6500);
  EXPECT_TRUE(result[7]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[7]->getPosition().dx(), 50.0);
  EXPECT_EQ(result[7]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[7]->getDelta().dx(), 5.0);
  EXPECT_EQ(result[7]->getDelta().dy(), -5.0);
  EXPECT_EQ(result[8]->getTimeStamp().inMicroseconds(), 6500);
  EXPECT_TRUE(result[8]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[8]->getPosition().dx(), 50.0);
  EXPECT_EQ(result[8]->getPosition().dy(), 0.0);

  resampler.sample(Duration(7500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 9);
}

TEST_F(ResamplerTest, quick_top) {
  PointerEventResampler resampler = PointerEventResampler();
  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerUpEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerRemovedEvent(1000, 0.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  std::vector<std::shared_ptr<PointerEvent>> result;
  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 4);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);

  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);

  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[2]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);

  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[3]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
}

TEST_F(ResamplerTest, advance_slowly) {
  PointerEventResampler resampler = PointerEventResampler();
  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(2000, 10.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(3000, 20.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerUpEvent(3000, 20.0, 0.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerRemovedEvent(3000, 20.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  std::vector<std::shared_ptr<PointerEvent>> result;

  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 2);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);
  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 2);

  resampler.sample(Duration(1750), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 3);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 1750);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 7.5);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 2.5);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);

  resampler.sample(Duration(2000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 2000);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[3]->getPosition().dx(), 10.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[3]->getDelta().dx(), 2.5);
  EXPECT_EQ(result[3]->getDelta().dy(), 0.0);

  resampler.sample(Duration(3000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 7);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 3000);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[4]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[4]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[4]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 3000);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[5]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 0.0);

  EXPECT_EQ(result[6]->getTimeStamp().inMicroseconds(), 3000);
  EXPECT_TRUE(result[6]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[6]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[6]->getPosition().dy(), 0.0);
}

TEST_F(ResamplerTest, advance_fast) {
  PointerEventResampler resampler = PointerEventResampler();
  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(2000, 5.0, 0.0, 5.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(3000, 20.0, 0.0, 15.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerUpEvent(4000, 30.0, 0.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerRemovedEvent(4000, 30.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  std::vector<std::shared_ptr<PointerEvent>> result;

  resampler.sample(Duration(2500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 2);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 12.5);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 12.5);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);

  resampler.sample(Duration(5500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 5);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 17.5);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[3]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[4]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);

  resampler.sample(Duration(6500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 5);
}

TEST_F(ResamplerTest, skip) {
  PointerEventResampler resampler = PointerEventResampler();

  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(2000, 10.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerUpEvent(3000, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerHoverEvent(4000, 20.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerDownEvent(4000, 20.0, 0.0);
  std::shared_ptr<PointerEvent> event6 =
      createSimulatedPointerMoveEvent(5000, 30.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event7 =
      createSimulatedPointerUpEvent(5000, 30.0, 0.0);
  std::shared_ptr<PointerEvent> event8 =
      createSimulatedPointerRemovedEvent(5000, 30.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  resampler.addEvent(event6);
  resampler.addEvent(event7);
  resampler.addEvent(event8);
  std::vector<std::shared_ptr<PointerEvent>> result;
  resampler.sample(Duration(1500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 2);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);

  resampler.sample(Duration(5500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 7);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 25.0);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[3]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[4]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[5]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[6]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[6]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[6]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[6]->getPosition().dy(), 0.0);

  resampler.sample(Duration(6500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 7);
}

TEST_F(ResamplerTest, skip_all) {
  PointerEventResampler resampler = PointerEventResampler();

  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(4000, 30.0, 0.0, 30.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerUpEvent(4000, 30.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerRemovedEvent(4000, 30.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  std::vector<std::shared_ptr<PointerEvent>> result;

  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 0);

  resampler.sample(Duration(5500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[2]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 5500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[3]->getPosition().dx(), 30.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  resampler.sample(Duration(6500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);
}

TEST_F(ResamplerTest, stop) {
  PointerEventResampler resampler = PointerEventResampler();

  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(2000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(3000, 10.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(4000, 20.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerUpEvent(4000, 20.0, 0.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerRemovedEvent(5000, 20.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  std::vector<std::shared_ptr<PointerEvent>> result;

  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 0);
  resampler.stop(
      [&](std::shared_ptr<PointerEvent> event) { result.push_back(event); });
  EXPECT_TRUE(result.size() == 6);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1000);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 2000);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 3000);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 10.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 4000);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[3]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[3]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[3]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 4000);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[4]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 5000);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[5]->getPosition().dx(), 20.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 0.0);

  resampler.sample(Duration(10000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
}

TEST_F(ResamplerTest, sync_move) {
  PointerEventResampler resampler = PointerEventResampler();

  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(2000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(3000, 10.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerUpEvent(4000, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerRemovedEvent(5000, 10.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  std::vector<std::shared_ptr<PointerEvent>> result;
  resampler.sample(Duration(500), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 0);
  resampler.sample(Duration(2000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 2);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 2000);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 2000);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 0.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);

  resampler.sample(Duration(5000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  EXPECT_TRUE(result.size() == 5);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 5000);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 10.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 5000);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[3]->getPosition().dx(), 10.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 5000);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[4]->getPosition().dx(), 10.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);
  resampler.sample(Duration(10000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 5);
}

TEST_F(ResamplerTest, next_sample_time) {
  PointerEventResampler resampler = PointerEventResampler();

  std::shared_ptr<PointerEvent> event0 =
      createSimulatedPointerAddedEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event1 =
      createSimulatedPointerDownEvent(1000, 0.0, 0.0);
  std::shared_ptr<PointerEvent> event2 =
      createSimulatedPointerMoveEvent(2000, 10.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event3 =
      createSimulatedPointerMoveEvent(3000, 20.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event4 =
      createSimulatedPointerUpEvent(3000, 20.0, 0.0);
  std::shared_ptr<PointerEvent> event5 =
      createSimulatedPointerHoverEvent(4000, 30.0, 0.0, 10.0, 0.0);
  std::shared_ptr<PointerEvent> event6 =
      createSimulatedPointerRemovedEvent(4000, 30.0, 0.0);

  resampler.addEvent(event0);
  resampler.addEvent(event1);
  resampler.addEvent(event2);
  resampler.addEvent(event3);
  resampler.addEvent(event4);
  resampler.addEvent(event5);
  resampler.addEvent(event6);
  std::vector<std::shared_ptr<PointerEvent>> result;
  Duration sampleTime = Duration(500);
  Duration nextSampleTime = Duration(1500);
  resampler.sample(sampleTime, nextSampleTime,
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });

  sampleTime = nextSampleTime;
  nextSampleTime = Duration(2500);
  resampler.sample(sampleTime, nextSampleTime,
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 2);
  EXPECT_EQ(result[0]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[0]->getType() == PointerEventType::kPointerAdded);
  EXPECT_EQ(result[0]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[0]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[1]->getTimeStamp().inMicroseconds(), 1500);
  EXPECT_TRUE(result[1]->getType() == PointerEventType::kPointerDown);
  EXPECT_EQ(result[1]->getPosition().dx(), 5.0);
  EXPECT_EQ(result[1]->getPosition().dy(), 0.0);

  sampleTime = nextSampleTime;
  nextSampleTime = Duration(3500);
  resampler.sample(sampleTime, nextSampleTime,
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 4);
  EXPECT_EQ(result[2]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[2]->getType() == PointerEventType::kPointerMove);
  EXPECT_EQ(result[2]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[2]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[2]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[2]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[3]->getTimeStamp().inMicroseconds(), 2500);
  EXPECT_TRUE(result[3]->getType() == PointerEventType::kPointerUp);
  EXPECT_EQ(result[3]->getPosition().dx(), 15.0);
  EXPECT_EQ(result[3]->getPosition().dy(), 0.0);

  sampleTime = nextSampleTime;
  nextSampleTime = Duration(4500);
  resampler.sample(sampleTime, nextSampleTime,
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
  EXPECT_EQ(result[4]->getTimeStamp().inMicroseconds(), 3500);
  EXPECT_TRUE(result[4]->getType() == PointerEventType::kPointerHover);
  EXPECT_EQ(result[4]->getPosition().dx(), 25.0);
  EXPECT_EQ(result[4]->getPosition().dy(), 0.0);
  EXPECT_EQ(result[4]->getDelta().dx(), 10.0);
  EXPECT_EQ(result[4]->getDelta().dy(), 0.0);
  EXPECT_EQ(result[5]->getTimeStamp().inMicroseconds(), 3500);
  EXPECT_TRUE(result[5]->getType() == PointerEventType::kPointerRemoved);
  EXPECT_EQ(result[5]->getPosition().dx(), 25.0);
  EXPECT_EQ(result[5]->getPosition().dy(), 0.0);
  resampler.sample(Duration(10000), Duration::Zero(),
                   [&result](std::shared_ptr<PointerEvent> event) {
                     result.push_back(event);
                   });
  EXPECT_TRUE(result.size() == 6);
}

}  // namespace testing
}  // namespace keels