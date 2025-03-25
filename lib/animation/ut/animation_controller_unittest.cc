#include "gtest/gtest.h"
#include "animation_controller.h"
#include "flutter/lib/scheduler/binding.h"
#include "test_tickerprovider.h"

#include <vector>

namespace keels {

class TestSimulation: public Simulation {
  double dx(double time) override { return time; }

  bool isDone(double time) override { return false; }

  double x(double time) override { return time; }
};

void testtick(Duration duration) {
  SchedulerBinding& curInstance = SchedulerBinding::getInstance();
  curInstance.handleBeginFrame(duration);
  curInstance.handleDrawFrame();
}

TEST(AnimationControllerTest, SetValueInStatusCallback) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    bool didComplete = false;
    bool didDismiss = false;
    
    controller->addStatusListener(std::make_shared<AnimationStatusListener>
        ([&](AnimationStatus status) {
            if (status == AnimationStatus::completed) {
                didComplete = true;
                controller->setValue(0.0);
                controller->forward();
            } else if (status == AnimationStatus::dismissed) {
                didDismiss = true;
                controller->setValue(0.0);
                controller->forward();
            }
    }));

    controller->forward();
    ASSERT_FALSE(didComplete);
    ASSERT_FALSE(didDismiss);

    // simulate time tick
    testtick(Duration(1 * 1e6));    // set begin time
    ASSERT_FALSE(didComplete);
    ASSERT_FALSE(didDismiss);

    testtick(Duration(2 * 1e6));    // set end time
    ASSERT_TRUE(didComplete);
    ASSERT_TRUE(didDismiss);
}

TEST(AnimationControllerTest, StatusCallbacksForForwardReverse) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    std::vector<double> valueLog;
    std::vector<AnimationStatus> statusLog;

    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );

    controller->addStatusListener(statusLogFunc);
    
    auto valueLogFunc = std::make_shared<VoidCallback>(
        [&]() { valueLog.push_back(controller->getValue()); }
    );
    controller->addListener(valueLogFunc);

    // verify initial state
    ASSERT_TRUE(statusLog.empty());
    ASSERT_TRUE(valueLog.empty());

    // forward
    controller->forward();
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::forward}));
    ASSERT_TRUE(valueLog.empty());

    // reverse
    controller->reverse();
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::dismissed
    }));
    ASSERT_TRUE(valueLog.empty());

    // reset reverse
    controller->reverse();
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::dismissed
    }));
    ASSERT_TRUE(valueLog.empty()); // keep same state

    // re-test forward
    statusLog.clear();
    controller->forward();
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::forward}));

    // TODO: long-time tick test
    // testtick(Duration(10 * 1e6));
    // testtick(Duration(20 * 1e6));
    // ASSERT_TRUE(statusLog.empty());
    // ASSERT_TRUE(valueLog.empty());
}

TEST(AnimationControllerTest, ForwardReverseFromValues) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    std::vector<double> valueLog;
    std::vector<AnimationStatus> statusLog;

    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );

    controller->addStatusListener(statusLogFunc);
    
    auto valueLogFunc = std::make_shared<VoidCallback>(
        [&]() { valueLog.push_back(controller->getValue()); }
    );
    controller->addListener(valueLogFunc);

    // reverse from 0.2
    controller->reverse(0.2);
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::reverse}));
    ASSERT_EQ(valueLog, std::vector<double>({0.2}));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.2);

    // forward from 0.0
    statusLog.clear();
    valueLog.clear();
    controller->forward(0.0);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::dismissed,
        AnimationStatus::forward
    }));
    ASSERT_EQ(valueLog, std::vector<double>({0.0}));
}

TEST(AnimationControllerTest, DifferentDurations) {
    // forward: 100ms & reverse: 50ms
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller1 = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000), Duration(50 * 1000));

    controller1->forward();
    testtick(Duration(10 * 1000));
    testtick(Duration(30 * 1000));
    ASSERT_NEAR(controller1->getValue(), 0.2, 1e-3);
    
    testtick(Duration(60 * 1000));
    ASSERT_NEAR(controller1->getValue(), 0.5, 1e-3);
    
    testtick(Duration(90 * 1000));
    ASSERT_NEAR(controller1->getValue(), 0.8, 1e-3);
    
    testtick(Duration(120 * 1000));
    ASSERT_NEAR(controller1->getValue(), 1.0, 1e-3);
    controller1->stop();

    controller1->reverse();
    testtick(Duration(210 * 1000));
    testtick(Duration(220 * 1000));
    ASSERT_NEAR(controller1->getValue(), 0.8, 1e-3);
    
    testtick(Duration(260 * 1000));
    ASSERT_NEAR(controller1->getValue(), 0.0, 1e-3);

    // exchange time
    auto controller2 = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(50 * 1000), Duration(100 * 1000));
    controller2->forward();
    testtick(Duration(10 * 1000));
    testtick(Duration(30 * 1000));
    ASSERT_NEAR(controller2->getValue(), 0.4, 1e-3);
    
    testtick(Duration(60 * 1000));
    ASSERT_NEAR(controller2->getValue(), 1.0, 1e-3);

    controller2->reverse();
    testtick(Duration(210 * 1000));
    testtick(Duration(230 * 1000));
    ASSERT_NEAR(controller2->getValue(), 0.8, 1e-3);
    
    testtick(Duration(310 * 1000));
    ASSERT_NEAR(controller2->getValue(), 0.0, 1e-3);
}


TEST(AnimationControllerTest, ForwardFromValue) {
    std::vector<double> valueLog;
    std::vector<AnimationStatus> statusLog;

    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );

    controller->addStatusListener(statusLogFunc);
    
    auto valueLogFunc = std::make_shared<VoidCallback>(
        [&]() { valueLog.push_back(controller->getValue()); }
    );
    controller->addListener(valueLogFunc);

    controller->forward(0.2);
    
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::forward}));
    ASSERT_EQ(valueLog, std::vector<double>({0.2}));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.2);
}

TEST(AnimationControllerTest, FlingToBounds) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto defaultController = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    defaultController->fling();

/// TODO: this test is not correct now because SpringSimulation is not correctly defined yet.
    testtick(Duration(1 * 1e6));
    testtick(Duration(2 * 1e6));
    ASSERT_DOUBLE_EQ(defaultController->getValue(), 1.0);
    defaultController->stop();

//     // 测试自定义范围[-30,45]
//     auto customController = std::make_unique<AnimationController>(
//         testTickProvider,
//         /*lowerBound=*/-30.0,
//         /*upperBound=*/45.0,
//         std::nullopt,
//         Duration(100 * 1000)
//     );
    
//     customController->fling();
//     // customController->testtick(Duration::seconds(3));
//     // customController->testtick(Duration::seconds(4));
//     ASSERT_DOUBLE_EQ(customController->getValue(), 45.0);

//     customController->fling(-1.0);
//     // customController->testtick(Duration::seconds(5));
//     // customController->testtick(Duration::seconds(6));
//     ASSERT_DOUBLE_EQ(customController->getValue(), -30.0);
}

/// TODO: this test is not correct now because SpringSimulation is not correctly defined yet.
// TEST(AnimationControllerTest, CustomSpringDescription) {
//     auto defaultController = make_shared<AnimationController>(testVSync);
//     auto customController = make_shared<AnimationController>(testVSync);

//     // 应用自定义弹簧参数
//     SpringDescription customSpring{
//         .mass = 0.01,
//         .stiffness = 10.0,
//         .dampingRatio = 2.0
//     };

//     defaultController->fling();
//     customController->fling(customSpring);

//     // 验证不同弹簧参数的效果
//     defaultController->testtick(Duration::zero());
//     customController->testtick(Duration::zero());
//     defaultController->testtick(Duration::milliseconds(50));
//     customController->testtick(Duration::milliseconds(50));
    
//     ASSERT_LT(customController->getValue(), defaultController->getValue());
// }

TEST(AnimationControllerTest, LastElapsedDuration) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(100 * 1000));
    controller->forward();
    
    testtick(Duration(20 * 1000));
    testtick(Duration(30 * 1000));
    testtick(Duration(40 * 1000));
    
    ASSERT_EQ(controller->getlastElapsedDuration().value(), Duration(20 * 1000));
}

/// TODO: this test is not correct now because toString is not right for now.
// TEST(AnimationControllerTest, ToStringSanity) {
//     controller = make_shared<AnimationController>(shortDuration, testVSync);
    
//     // 验证基础字符串格式
//     ASSERT_TRUE(controller->toString().find("AnimationController") != string::npos);
    
//     // 验证不同状态下的输出
//     controller->forward();
//     controller->testtick(Duration::milliseconds(10));
//     ASSERT_TRUE(controller->toString().find("Forward") != string::npos);

//     controller->reverse();
//     controller->testtick(Duration::milliseconds(20));
//     ASSERT_TRUE(controller->toString().find("reverse") != string::npos);
// }

TEST(AnimationControllerTest, VelocityCalculation) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(1000 * 1000));

    // speedtest in middle
    controller->forward();
    testtick(Duration(0));
    testtick(Duration(500 * 1000));
    ASSERT_GE(controller->getVelocity(), 0.9);
    ASSERT_LE(controller->getVelocity(), 1.1);

    // speedtest at edge
    controller->forward(0.5);
    ASSERT_GE(controller->getVelocity(), 0.4);
    ASSERT_LE(controller->getVelocity(), 0.6);
    testtick(Duration(0));
    ASSERT_GE(controller->getVelocity(), 0.4);
    ASSERT_LE(controller->getVelocity(), 0.6);
    testtick(Duration(5 * 1000));
    ASSERT_GE(controller->getVelocity(), 0.9);
    ASSERT_LE(controller->getVelocity(), 1.1);

    // speedtest when stop
    controller->forward(1.0);
    ASSERT_DOUBLE_EQ(controller->getVelocity(), 0.0);
    testtick(Duration(0));
    ASSERT_DOUBLE_EQ(controller->getVelocity(), 0.0);
    testtick(Duration(500 * 1000));
    ASSERT_DOUBLE_EQ(controller->getVelocity(), 0.0);
}

/// TODO: this test is not correct now because toString is not right for now.
// TEST(AnimationControllerTest, DisposedControllerToString) {
//     controller = make_shared<AnimationController>(shortDuration, testVSync);
//     controller->dispose();
    
//     ASSERT_TRUE(controller->toString().find("DISPOSED") != string::npos);
// }

/// TODO: this test is not correct now because Exceptions is not handled yet.
// TEST(AnimationControllerTest, ErrorHandling) {
//     controller = make_shared<AnimationController>(testVSync);

//     // 验证未初始化时的异常
//     ASSERT_THROW(controller->forward(), AnimationException);
//     ASSERT_THROW(controller->reverse(), AnimationException);
//     ASSERT_THROW(controller->animateTo(0.5), AnimationException);

//     // 验证重复释放
//     controller->dispose();
//     ASSERT_THROW(controller->dispose(), AnimationException);
    
//     try {
//         controller->dispose();
//     } catch (const AnimationException& e) {
//         ASSERT_TRUE(string(e.what()).find("multiple dispose") != string::npos);
//     }
// }

/// TODO: this test is not correct now because Exceptions is not handled yet.
// TEST(AnimationControllerTest, RepeatWithoutPeriodThrows) {
//     TestTickerProvider testTickProvider = TestTickerProvider();
//     auto controller = std::make_unique<AnimationController>(
//         testTickProvider, 0.0, 1.0, std::nullopt);

//     ASSERT_THROW(controller->repeat(), AnimationException);
//     ASSERT_THROW(controller->repeat(), AnimationException);
// }

TEST(AnimationControllerTest, NoAnimateWhenAtTarget) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.5, Duration(100 * 1000));

    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );

    controller->addStatusListener(statusLogFunc);

    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);

    controller->animateTo(0.5, Duration(100 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::completed}));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
}

TEST(AnimationControllerTest, NoAnimateAtUpperBound) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 1.0, Duration(100 * 1000));
    
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);
    
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);

    controller->animateTo(1.0, Duration(100 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::completed}));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
}

TEST(AnimationControllerTest, NoAnimateAtLowerBound) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(100 * 1000));
    
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);

    controller->animateTo(0.0, Duration(100 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::completed}));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
}

TEST(AnimationControllerTest, MidFlightForwardStop) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(1000 * 1000));
    
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);

    controller->forward();
    testtick(Duration(0));
    testtick(Duration(500 * 1000));
    ASSERT_GE(controller->getValue(), 0.4);
    ASSERT_LE(controller->getValue(), 0.6);
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>({AnimationStatus::forward}));
    
    const double currentValue = controller->getValue();
    controller->animateTo(currentValue, Duration(100 * 1000));
    
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
    ASSERT_DOUBLE_EQ(controller->getValue(), currentValue);
}

TEST(AnimationControllerTest, ZeroDurationAnimateTo) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.2, 1.0, std::nullopt, Duration(100 * 1000));

    controller->animateTo(1.0, Duration(0));
    ASSERT_EQ(SchedulerBinding::getInstance().getTransientCallbackCount(), 0);  // Expected no animation
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
}

TEST(AnimationControllerTest, ResetBehavior) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(100 * 1000));
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    // Initial reset
    controller->reset();
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::dismissed);

    // Reset during forward
    statusLog.clear();
    controller->forward();
    testtick(Duration(0));
    testtick(Duration(50 * 1000));
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward
    }));
    controller->reset();
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::dismissed
    }));

    // Reset during reverse
    controller->setValue(1.0);
    statusLog.clear();
    controller->reverse();
    testtick(Duration(0));
    testtick(Duration(50 * 1000));
    controller->reset();
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::reverse,
        AnimationStatus::dismissed
    }));

    // Reset after complete
    statusLog.clear();
    controller->forward();
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_EQ(controller->getStatus(), AnimationStatus::completed);
    controller->reset();
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed,
        AnimationStatus::dismissed
    }));
}

TEST(AnimationControllerTest, DirectValueSetting) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0);

    controller->setValue(0.5);
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::forward);

    controller->setValue(1.0);
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::completed);

    controller->setValue(0.5);
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::forward);

    controller->setValue(0.0);
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::dismissed);
}

TEST(AnimationControllerTest, AnimateToStatusTransition) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(100 * 1000));
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::dismissed);

    // 0.0 -> 0.5
    controller->animateTo(0.5);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
    statusLog.clear();

    // 0.5 -> 1.0
    controller->animateTo(1.0);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
    statusLog.clear();

    // 1.0 -> 0.5
    controller->animateTo(0.5);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
    statusLog.clear();

    // 0.5 -> 0.0
    controller->animateTo(0.0);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
}

TEST(AnimationControllerTest, AnimateToAfterReverseStatusTransition) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 1.0, Duration(100 * 1000)
    );
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
    ASSERT_EQ(controller->getStatus(), AnimationStatus::completed);

    controller->reverse();
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::reverse,
        AnimationStatus::dismissed
    }));
    statusLog.clear();

    controller->animateTo(0.5);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::forward,
        AnimationStatus::completed
    }));
}

// Calling repeat with reverse set to true makes the animation alternate
//  between lowerBound and upperBound values on each repeat
TEST(AnimationControllerTest, RepeatWithReverse) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(100 * 1000));

    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);

    // repeat with reverse = true
    controller->repeat(true);
    testtick(Duration(0));
    testtick(Duration(25 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.25);

    testtick(Duration(0));
    testtick(Duration(125 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.75);

    // begin from 1.0
    controller->reset();
    controller->setValue(1.0);
    controller->repeat(true);
    testtick(Duration(0));
    testtick(Duration(25 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.75);
    testtick(Duration(0));
    testtick(Duration(125 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.25);

    // begin from middle value
    controller->reset();
    controller->setValue(0.5);
    controller->repeat(true);
    testtick(Duration(0));
    testtick(Duration(50 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
    testtick(Duration(0));
    testtick(Duration(150 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
}

// Calling repeat with specified min and max values between 0 and 1 makes 
//  the animation alternate between min and max values on each repeat
TEST(AnimationControllerTest, RepeatWithCustomRange) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, 0.0, Duration(100 * 1000));

    // self-defined range
    controller->repeat(true, 0.5, 1.0);
    testtick(Duration(0));
    testtick(Duration(50 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.75);
    testtick(Duration(0));
    testtick(Duration(100 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);

    testtick(Duration(0));
    testtick(Duration(200 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);

    // same value
    controller->reset();
    controller->repeat(true, 1.0, 1.0);
    testtick(Duration(0));
    testtick(Duration(25 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);

    testtick(Duration(0));
    testtick(Duration(125 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);

    // middle
    controller->reset();
    controller->setValue(0.2);
    controller->repeat(true, 0.2, 0.6);
    testtick(Duration(0));
    testtick(Duration(50 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.4);
}

// Calling repeat with negative min value and positive max value makes the
//  animation alternate between min and max values on each repeat
TEST(AnimationControllerTest, RepeatWithNegativeRange) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, -1.0, 3.0, 1.0, Duration(100 * 1000));

    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);

    // repeat in positive range
    controller->repeat(false, 1.0, 3.0);
    testtick(Duration(0));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
    testtick(Duration(50 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 2.0);

    // repeat in negative range
    controller->reset();
    controller->setValue(0.0);
    controller->repeat(false, -1.0, 3.0);
    testtick(Duration(0));
    ASSERT_DOUBLE_EQ(controller->getValue(), 0.0);
    testtick(Duration(25 * 1000));
    ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
}

TEST(AnimationControllerTest, AnimationBehaviorDefaults) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    
    // constructor1
    auto normalController = std::make_unique<AnimationController>(testTickProvider, 0.0, 1.0);
    ASSERT_EQ(normalController->getAnimationBehavior(), AnimationBehavior::Normal);

    // constructor2
    auto preserveController = std::make_unique<AnimationController>(
        testTickProvider, 0.0, Duration::Zero(), Duration::Zero(), AnimationBehavior::Preserve);
    ASSERT_EQ(preserveController->getAnimationBehavior(), AnimationBehavior::Preserve);
}


/// TODO:debugSemanticsDisableAnimations
// TEST(AnimationControllerTest, AnimationBehaviorPreserve) {
//     TestTickerProvider testTickProvider = TestTickerProvider();
//     auto controller = std::make_unique<AnimationController>(
//         testTickProvider, 0.0, 1.0, std::nullopt, Duration::Zero(), Duration::Zero(),
//         AnimationBehavior::Preserve
//     );

//     controller->animateTo(1.0, Duration(100 * 1000));
//     testtick(Duration(0));
//     testtick(Duration(50 * 1000));
//     ASSERT_DOUBLE_EQ(controller->getValue(), 0.5);
//     ASSERT_EQ(controller->getStatus(), AnimationStatus::forward);

//     testtick(Duration(0));
//     testtick(Duration(150 * 1000));
//     ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
//     ASSERT_EQ(controller->getStatus(), AnimationStatus::completed);
// }

// TEST(AnimationControllerTest, AnimationBehaviorNormalSpeed) {
//     TestTickerProvider testTickProvider;
//     auto controller = std::make_unique<AnimationController>(testTickProvider);

//     controller->animateTo(1.0, Duration(100 * 1000));
//     testTickProvider.tick(Duration(2500)); // 2.5ms = 20x speed
//     ASSERT_NEAR(controller->getValue(), 0.5, 0.01);

//     testTickProvider.tick(Duration(5100)); // 5.1ms
//     ASSERT_DOUBLE_EQ(controller->getValue(), 1.0);
// }

// TEST(AnimationControllerTest, BehaviorSpeedComparison) {
//     TestTickerProvider testTickProvider;
    
//     auto normalController = std::make_unique<AnimationController>(testTickProvider);
//     auto preserveController = std::make_unique<AnimationController>(
//         testTickProvider, 
//         AnimationBehavior::Preserve
//     );

//     normalController->fling();
//     preserveController->fling();
//     testTickProvider.tick(Duration(50 * 1000));
    
//     ASSERT_LT(preserveController->getValue(), normalController->getValue());
// }

/// TODO: this test is not correct now because Exceptions is not handled yet.
// TEST(AnimationControllerTest, DisposedControllerAsserts) {
//     TestTickerProvider testTickProvider;
//     auto controller = std::make_unique<AnimationController>(testTickProvider);
//     controller->dispose();

//     ASSERT_THROW(controller->animateTo(0.0), AnimationException);
//     ASSERT_THROW(controller->forward(), AnimationException);
//     ASSERT_THROW(controller->reverse(), AnimationException);
// }

TEST(AnimationControllerTest, SimulationForward) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(1000 * 1000));
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    controller->animateWith(std::make_unique<TestSimulation>());
    testtick(Duration(0));
    testtick(Duration(2000 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::forward});
}

TEST(AnimationControllerTest, SimulationAfterReverse) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(1000 * 1000));
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    // first:reverse
    controller->reverse(1.0);
    testtick(Duration(0));
    testtick(Duration(2000 * 1000));
    ASSERT_EQ(statusLog, (std::vector<AnimationStatus>{
        AnimationStatus::completed,
        AnimationStatus::reverse,
        AnimationStatus::dismissed
    }));
    statusLog.clear();

    // second: simulation
    controller->animateWith(std::make_unique<TestSimulation>());
    testtick(Duration(0));
    testtick(Duration(2000 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::forward});
}

TEST(AnimationControllerTest, RepeatStatusTransition) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt, Duration(1000 * 1000));
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    controller->repeat(true);
    testtick(Duration(0));
    testtick(Duration(999 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::forward});
    
    statusLog.clear();
    testtick(Duration(1000 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::reverse});
}

TEST(AnimationControllerTest, AnimateBackWithReverseDuration) {
    TestTickerProvider testTickProvider = TestTickerProvider();
    std::vector<AnimationStatus> statusLog;
    
    auto controller = std::make_unique<AnimationController>(
        testTickProvider, 0.0, 1.0, std::nullopt,
        Duration::Zero(),  // duration
        Duration(2000 * 1000)  // reverseDuration
    );
    auto statusLogFunc = std::make_shared<AnimationStatusListener>(
        [&](AnimationStatus status) { statusLog.push_back(status); }
    );
    controller->addStatusListener(statusLogFunc);

    controller->animateBack(0.8);
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::reverse});
    
    statusLog.clear();
    testtick(Duration(0));
    testtick(Duration(2000 * 1000));
    ASSERT_EQ(statusLog, std::vector<AnimationStatus>{AnimationStatus::dismissed});
}

}   // namespace keels