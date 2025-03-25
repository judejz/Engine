
#include "gtest/gtest.h"
#include "flutter/lib/gestures/scale.h"
#include "flutter/lib/gestures/test_pointer.h"
#include "flutter/lib/gestures/ut/gesture_tester.h"
#include "flutter/lib/gestures/tap.h"
#include "flutter/lib/gestures/multitap.h"


namespace keels {

class GestureMultiTapTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(GestureMultiTapTest, ShouldRecognizePan) {
    testing::GestureTester tester;
    auto tap = std::make_shared<MultiTapGestureRecognizer>(kLongPressTimeout);
    std::vector<std::string> log{};
    std::vector<std::string> expLog{};
    tap->onTapDown = [&log](int64_t pointer, const TapDownDetails& details) {
         log.push_back("tap-down " + std::to_string(pointer));
    };
    tap->onTapUp = [&log](int64_t pointer, const TapUpDetails& details) {
        log.push_back("tap-up " + std::to_string(pointer));
    };
    tap->onTap = [&log](int64_t pointer) {
        log.push_back("tap " + std::to_string(pointer));
    };
    tap->onLongTapDown = [&log](int64_t pointer, const TapDownDetails& details) {
        log.push_back("long-tap-down " + std::to_string(pointer));
    };
    tap->onTapCancel = [&log](int64_t pointer) {
        log.push_back("tap-cancel " + std::to_string(pointer));
    };

    TestPointer pointer5(5);
    auto down5 = std::make_shared<PointerDownEvent>(
        pointer5.down(std::make_shared<Offset>(10.0, 10.0))
    );
    tap->addPointer(down5);
    tester.closeArena(5);
    expLog = {"tap-down 5"};
    EXPECT_EQ(log, expLog);
    log.clear();
    tester.route(down5);
    EXPECT_TRUE(log.empty());

    TestPointer pointer6(6);
    auto down6 = std::make_shared<PointerDownEvent>(
        pointer6.down(std::make_shared<Offset>(15.0, 15.0))
    );
    tap->addPointer(down6);
    tester.closeArena(6);
    expLog = {"tap-down 6"};
    EXPECT_EQ(log, expLog);
    log.clear();
    tester.route(down6);
    EXPECT_TRUE(log.empty());
    
    auto move5 = std::make_shared<PointerMoveEvent>(
        pointer5.move(std::make_shared<Offset>(11.0, 12.0))
    );
    tester.route(move5);
    EXPECT_TRUE(log.empty());

    auto move6 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(14.0, 13.0))
    );
    tester.route(move6);
    EXPECT_TRUE(log.empty());

    auto up5 = std::make_shared<PointerUpEvent>(
        pointer5.up()
    );
    tester.route(up5);
    expLog = {"tap-up 5", "tap 5"};
    EXPECT_EQ(log, expLog);
    log.clear();

    // NEED TO FIX
    // tester.async_flushMicrotasks();
    // expLog = {"long-tap-down 6"};
    // EXPECT_EQ(log, expLog);
    // log.clear();

    auto move7 = std::make_shared<PointerMoveEvent>(
        pointer6.move(std::make_shared<Offset>(40.0, 30.0))
    );
    tester.route(move7);
    expLog = {"tap-cancel 6"};
    EXPECT_EQ(log, expLog);
    log.clear();

    auto up6 = std::make_shared<PointerUpEvent>(
        pointer6.up()
    );
    tester.route(up6);
    EXPECT_TRUE(log.empty());
    tap->dispose();
}

TEST_F(GestureMultiTapTest, CanFilterBasedOnDeviceKind) {
    testing::GestureTester tester;
    auto tap = std::make_shared<MultiTapGestureRecognizer>(
        kLongPressTimeout,
        "MultiTapGestureRecognizer",
        std::set<PointerDeviceKind>{PointerDeviceKind::TOUCH}
    );
    std::vector<std::string> log{};
    std::vector<std::string> expLog{};

    tap->onTapDown = [&log](int64_t pointer, const TapDownDetails& details) {
        log.push_back("tap-down " + std::to_string(pointer));
    };
    tap->onTapUp = [&log](int64_t pointer, const TapUpDetails& details) {
        log.push_back("tap-up " + std::to_string(pointer));
    };
    tap->onTap = [&log](int64_t pointer) {
        log.push_back("tap " + std::to_string(pointer));
    };
    tap->onLongTapDown = [&log](int64_t pointer, const TapDownDetails& details) {
        log.push_back("long-tap-down " + std::to_string(pointer));
    };
    tap->onTapCancel = [&log](int64_t pointer) {
        log.push_back("tap-cancel " + std::to_string(pointer));
    };

    TestPointer touchPointer5(5, PointerDeviceKind::TOUCH);
    auto down5 = std::make_shared<PointerDownEvent>(
        touchPointer5.down(std::make_shared<Offset>(10.0, 10.0))
    );
    tap->addPointer(down5);
    tester.closeArena(5);
    expLog = {"tap-down 5"};
    EXPECT_EQ(log, expLog);
    log.clear();
    tester.route(down5);
    EXPECT_TRUE(log.empty());

    TestPointer mousePointer6(6, PointerDeviceKind::MOUSE);
    auto down6 = std::make_shared<PointerDownEvent>(
        mousePointer6.down(std::make_shared<Offset>(20.0, 20.0))
    );
    tap->addPointer(down6);
    tester.closeArena(6);
    EXPECT_TRUE(log.empty());
    log.clear();
    tester.route(down6);
    EXPECT_TRUE(log.empty());

    TestPointer touchPointer7(7, PointerDeviceKind::TOUCH);
    auto down7 = std::make_shared<PointerDownEvent>(
        touchPointer7.down(std::make_shared<Offset>(15.0, 15.0))
    );
    tap->addPointer(down7);
    tester.closeArena(7);
    expLog = {"tap-down 7"};
    EXPECT_EQ(log, expLog);
    log.clear();
    tester.route(down7);
    EXPECT_TRUE(log.empty());

    auto move5 = std::make_shared<PointerMoveEvent>(
        touchPointer5.move(std::make_shared<Offset>(11.0, 12.0))
    );
    tester.route(move5);
    EXPECT_TRUE(log.empty());

    auto move6_1 = std::make_shared<PointerMoveEvent>(
        mousePointer6.move(std::make_shared<Offset>(21.0, 18.0))
    );
    tester.route(move6_1);
    EXPECT_TRUE(log.empty());

    auto move6_2 = std::make_shared<PointerMoveEvent>(
        mousePointer6.move(std::make_shared<Offset>(50.0, 40.0))
    );
    tester.route(move6_2);
    EXPECT_TRUE(log.empty());

    auto move7 = std::make_shared<PointerMoveEvent>(
        touchPointer7.move(std::make_shared<Offset>(14.0, 13.0))
    );
    tester.route(move7);
    EXPECT_TRUE(log.empty());

    auto up5 = std::make_shared<PointerUpEvent>(touchPointer5.up());
    tester.route(up5);
    expLog = {"tap-up 5", "tap 5"};
    EXPECT_EQ(log, expLog);
    log.clear();

    auto up6 = std::make_shared<PointerUpEvent>(mousePointer6.up());
    tester.route(up6);
    EXPECT_TRUE(log.empty());

    // tester.async_elapse(kLongPressTimeout + kPressTimeout);
    // expLog = {"long-tap-down 7"};
    // EXPECT_EQ(log, expLog);
    // log.clear();

    auto move7Cancel = std::make_shared<PointerMoveEvent>(
        touchPointer7.move(std::make_shared<Offset>(40.0, 30.0))
    );
    tester.route(move7Cancel);
    expLog = {"tap-cancel 7"};
    EXPECT_EQ(log, expLog);
    log.clear();

    tap->dispose();
}

}   // namespace keels