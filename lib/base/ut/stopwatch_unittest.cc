#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include <memory>
#include "stopwatch.h"

namespace keels {

// 定义一个测试夹具类，用于初始化 Stopwatch 类
class StopwatchTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 在每个测试用例前初始化 Stopwatch
        stopwatch.reset(new Stopwatch());
    }

    void TearDown() override {
        // 清理工作可以放在这里
    }

    std::shared_ptr<keels::Stopwatch> stopwatch;
};

TEST_F(StopwatchTest, elapsedMicroseconds) {
    stopwatch->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stopwatch->start();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stopwatch->stop();
    int64_t elapsedUs = stopwatch->elapsedMicroseconds();
    EXPECT_GE(elapsedUs, 10000);
    EXPECT_LE(elapsedUs, 20000);
}

TEST_F(StopwatchTest, elapsedMilliseconds) {
    stopwatch->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stopwatch->start();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stopwatch->stop();
    int64_t elapsedMs = stopwatch->elapsedMilliseconds();
    EXPECT_GE(elapsedMs, 10);
    EXPECT_LE(elapsedMs, 20);
}

TEST_F(StopwatchTest, reset) {
    stopwatch->stop();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    stopwatch->reset();
    EXPECT_EQ(stopwatch->elapsedMicroseconds(), 0);
    EXPECT_EQ(stopwatch->elapsedMilliseconds(), 0);
}

TEST_F(StopwatchTest, isRunning) {
    stopwatch->start();
    EXPECT_TRUE(stopwatch->isRunning());
    stopwatch->stop();
    EXPECT_FALSE(stopwatch->isRunning());
    stopwatch->start();
    EXPECT_TRUE(stopwatch->isRunning());
}

}  // namespace keels