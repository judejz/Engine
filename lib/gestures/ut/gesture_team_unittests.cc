// Copyright 2014 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <functional>
#include "team.h"

// 假设的 GestureArenaTeam 和 GestureRecognizer 类
class GestureArenaTeam {
public:
    GestureArenaTeam() = default;
    void captain(PassiveGestureRecognizer* recognizer) { _captain = recognizer; }
    PassiveGestureRecognizer* _captain = nullptr;
};

class PointerDownEvent {
public:
    PointerDownEvent(int pointer) : _pointer(pointer) {}
    int pointer() const { return _pointer; }
private:
    int _pointer;
};

class DragStartDetails {
public:
    DragStartDetails() = default;
};

class PointerEvent {
public:
    PointerEvent() = default;
};

class PointerUpEvent : public PointerEvent {
public:
    PointerUpEvent(int pointer) : _pointer(pointer) {}
    int pointer() const { return _pointer; }
private:
    int _pointer;
};

class PointerCancelEvent : public PointerEvent {
public:
    PointerCancelEvent(int pointer) : _pointer(pointer) {}
    int pointer() const { return _pointer; }
private:
    int _pointer;
};

class OneSequenceGestureRecognizer {
public:
    OneSequenceGestureRecognizer() = default;
    virtual void addPointer(const PointerDownEvent& event) = 0;
    virtual void didStopTrackingLastPointer(int pointer) = 0;
    virtual void handleEvent(const PointerEvent& event) = 0;
    virtual void acceptGesture(int pointer) = 0;
    virtual void rejectGesture(int pointer) = 0;
    virtual std::string getDebugDescription() const = 0;
    GestureArenaTeam* team = nullptr;
};

class HorizontalDragGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    void addPointer(const PointerDownEvent& event) override {
        // 模拟逻辑
    }
    void didStopTrackingLastPointer(int pointer) override {
        // 模拟逻辑
    }
    void handleEvent(const PointerEvent& event) override {
        // 模拟逻辑
    }
    void acceptGesture(int pointer) override {
        if (_onStart) {
            DragStartDetails details;
            _onStart(details);
        }
    }
    void rejectGesture(int pointer) override {
        // 模拟逻辑
    }
    std::string getDebugDescription() const override {
        return "horizontal drag";
    }
    void setOnStart(std::function<void(const DragStartDetails&)> onStart) {
        _onStart = onStart;
    }
private:
    std::function<void(const DragStartDetails&)> _onStart;
};

class VerticalDragGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    void addPointer(const PointerDownEvent& event) override {
        // 模拟逻辑
    }
    void didStopTrackingLastPointer(int pointer) override {
        // 模拟逻辑
    }
    void handleEvent(const PointerEvent& event) override {
        // 模拟逻辑
    }
    void acceptGesture(int pointer) override {
        if (_onStart) {
            DragStartDetails details;
            _onStart(details);
        }
    }
    void rejectGesture(int pointer) override {
        // 模拟逻辑
    }
    std::string getDebugDescription() const override {
        return "vertical drag";
    }
    void setOnStart(std::function<void(const DragStartDetails&)> onStart) {
        _onStart = onStart;
    }
private:
    std::function<void(const DragStartDetails&)> _onStart;
};

class TapGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    void addPointer(const PointerDownEvent& event) override {
        // 模拟逻辑
    }
    void didStopTrackingLastPointer(int pointer) override {
        // 模拟逻辑
    }
    void handleEvent(const PointerEvent& event) override {
        if (dynamic_cast<const PointerUpEvent*>(&event)) {
            if (_onTap) {
                _onTap();
            }
        }
    }
    void acceptGesture(int pointer) override {
        // 模拟逻辑
    }
    void rejectGesture(int pointer) override {
        // 模拟逻辑
    }
    std::string getDebugDescription() const override {
        return "tap";
    }
    void setOnTap(std::function<void()> onTap) {
        _onTap = onTap;
    }
private:
    std::function<void()> _onTap;
};

class PassiveGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    PassiveGestureRecognizer() = default;
    void addPointer(const PointerDownEvent& event) override {
        startTrackingPointer(event.pointer());
    }
    void didStopTrackingLastPointer(int pointer) override {
        resolve(GestureDisposition::rejected);
    }
    void handleEvent(const PointerEvent& event) override {
        if (dynamic_cast<const PointerUpEvent*>(&event) || dynamic_cast<const PointerCancelEvent*>(&event)) {
            stopTrackingPointer(event.pointer());
        }
    }
    void acceptGesture(int pointer) override {
        if (onGestureAccepted) {
            onGestureAccepted();
        }
    }
    void rejectGesture(int pointer) override {
        // 模拟逻辑
    }
    std::string getDebugDescription() const override {
        return "passive";
    }
    std::function<void()> onGestureAccepted;
};

// 假设的 GestureDisposition 类
enum class GestureDisposition {
    rejected,
    accepted
};

// 假设的 TestWidgetsFlutterBinding 类
class TestWidgetsFlutterBinding {
public:
    static void ensureInitialized() {
        // 模拟逻辑
    }
};

// 假设的 TestPointer 类
class TestPointer {
public:
    TestPointer(int pointer) : _pointer(pointer) {}
    PointerDownEvent down(const Offset& origin) {
        return PointerDownEvent(_pointer);
    }
    PointerUpEvent up() {
        return PointerUpEvent(_pointer);
    }
    PointerEvent move(const Offset& position) {
        // 返回一个 PointerEvent，这里简化处理
        return PointerEvent();
    }
private:
    int _pointer;
};

// 假设的 Offset 类
class Offset {
public:
    Offset(double x, double y) : _x(x), _y(y) {}
    Offset operator+(const Offset& other) const {
        return Offset(_x + other._x, _y + other._y);
    }
    double x() const { return _x; }
    double y() const { return _y; }
private:
    double _x, _y;
};

// 假设的 GestureTester 类
class GestureTester {
public:
    GestureTester() = default;
    void closeArena(int pointer) {
        // 模拟逻辑
    }
    void route(const PointerDownEvent& event) {
        // 模拟逻辑
    }
    void route(const PointerEvent& event) {
        // 模拟逻辑
    }
};

// 假设的 GestureArena 类
class GestureArena {
public:
    GestureArena() = default;
    void resolve(int pointer, GestureDisposition disposition) {
        // 模拟逻辑
    }
};

// 假设的 GestureArenaTeam 类中 resolve 方法的调用逻辑
void resolve(GestureArenaTeam* team, int pointer, GestureDisposition disposition) {
    // 模拟逻辑
}

// 假设的 GestureArenaTeam 类中 startTrackingPointer 和 stopTrackingPointer 方法的调用逻辑
void startTrackingPointer(GestureArenaTeam* team, int pointer) {
    // 模拟逻辑
}

void stopTrackingPointer(GestureArenaTeam* team, int pointer) {
    // 模拟逻辑
}

// 测试用例类
class GestureTest : public ::testing::Test {
protected:
    void SetUp() override {
        tester = std::make_unique<GestureTester>();
    }

    std::unique_ptr<GestureTester> tester;
    std::vector<std::string> log;
};

// 测试 GestureArenaTeam 拒绝测试
TEST_F(GestureTest, GestureArenaTeamRejectionTest) {
    GestureArenaTeam team;
    HorizontalDragGestureRecognizer horizontalDrag;
    VerticalDragGestureRecognizer verticalDrag;
    TapGestureRecognizer tap;

    horizontalDrag.team = &team;
    verticalDrag.team = &team;

    EXPECT_EQ(horizontalDrag.team, &team);
    EXPECT_EQ(verticalDrag.team, &team);
    EXPECT_EQ(tap.team, nullptr);

    horizontalDrag.setOnStart([this](const DragStartDetails& details) { log.push_back("horizontal-drag-start"); });
    verticalDrag.setOnStart([this](const DragStartDetails& details) { log.push_back("vertical-drag-start"); });
    tap.setOnTap([this]() { log.push_back("tap"); });

    auto test = [&](const Offset& delta) {
        const Offset origin(10.0, 10.0);
        TestPointer pointer(5);
        PointerDownEvent down = pointer.down(origin);
        horizontalDrag.addPointer(down);
        verticalDrag.addPointer(down);
        tap.addPointer(down);
        EXPECT_TRUE(log.empty());
        tester->closeArena(down.pointer());
        EXPECT_TRUE(log.empty());
        tester->route(down);
        EXPECT_TRUE(log.empty());
        tester->route(pointer.move(origin + delta));
        tester->route(pointer.up());
    };

    test(Offset(0.0, 0.0));
    EXPECT_EQ(log, std::vector<std::string>{"tap"});
    log.clear();

    test(Offset(0.0, 30.0));
    EXPECT_EQ(log, std::vector<std::string>{"vertical-drag-start"});
    log.clear();

    horizontalDrag.dispose();
    verticalDrag.dispose();
    tap.dispose();
}

// 测试 GestureArenaTeam 领袖
TEST_F(GestureTest, GestureArenaTeamCaptain) {
    GestureArenaTeam team;
    PassiveGestureRecognizer captain;
    HorizontalDragGestureRecognizer horizontalDrag;
    VerticalDragGestureRecognizer verticalDrag;
    TapGestureRecognizer tap;

    captain.team = &team;
    horizontalDrag.team = &team;
    verticalDrag.team = &team;

    team.captain(&captain);

    captain.onGestureAccepted = [this]() { log.push_back("captain accepted gesture"); };
    horizontalDrag.setOnStart([this](const DragStartDetails& details) { log.push_back("horizontal-drag-start"); });
    verticalDrag.setOnStart([this](const DragStartDetails& details) { log.push_back("vertical-drag-start"); });
    tap.setOnTap([this]() { log.push_back("tap"); });

    auto test = [&](const Offset& delta) {
        const Offset origin(10.0, 10.0);
        TestPointer pointer(5);
        PointerDownEvent down = pointer.down(origin);
        captain.addPointer(down);
        horizontalDrag.addPointer(down);
        verticalDrag.addPointer(down);
        tap.addPointer(down);
        EXPECT_TRUE(log.empty());
        tester->closeArena(down.pointer());
        EXPECT_TRUE(log.empty());
        tester->route(down);
        EXPECT_TRUE(log.empty());
        tester->route(pointer.move(origin + delta));
        tester->route(pointer.up());
    };

    test(Offset(0.0, 0.0));
    EXPECT_EQ(log, std::vector<std::string>{"tap"});
    log.clear();

    test(Offset(0.0, 30.0));
    EXPECT_EQ(log, std::vector<std::string>{"captain accepted gesture"});
    log.clear();

    horizontalDrag.dispose();
    verticalDrag.dispose();
    tap.dispose();
    captain.dispose();
}

// 假设的 dispose 方法
void HorizontalDragGestureRecognizer::dispose() {
    // 模拟逻辑
}

void VerticalDragGestureRecognizer::dispose() {
    // 模拟逻辑
}

void TapGestureRecognizer::dispose() {
    // 模拟逻辑
}

void PassiveGestureRecognizer::dispose() {
    // 模拟逻辑
}
