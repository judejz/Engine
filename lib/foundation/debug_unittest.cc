#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "debug.h"

class DebugInstrumentActionTest : public ::testing::Test {
protected:
    DebugInstrumentActionTest()
        : originalDebugPrintCallback(nullptr, -1) {} // 显式初始化

    void printFunc(const std::string& message) {
        printBuffer << message << std::endl;
    }

    void SetUp() override {
        debugInstrumentationEnabled = true;
        originalDebugPrintCallback = debugPrint;

        // Use a lambda to wrap the non-static member function
        debugPrint = registerDebugPrintCallback([this](const std::string& message) {
            this->printFunc(message);
        });

        // Ensure printBuffer is empty at the start of each test
        printBuffer.str("");
    }

    void TearDown() override {
        debugInstrumentationEnabled = false;
        debugPrint = originalDebugPrintCallback;
        printBuffer.str("");
    }

    DebugPrintWrapper originalDebugPrintCallback;
    std::stringstream printBuffer;
};

TEST_F(DebugInstrumentActionTest, WorksWithNonFailingActions) {
    auto action = []() -> std::optional<int> {
        debugPrint.callback("action()");
        return 1;
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"no-op\" took") != std::string::npos);
}

TEST_F(DebugInstrumentActionTest, HandlesFailingActions) {
    auto action = []() -> std::optional<int> {
        debugPrint.callback("action()");
        return std::nullopt; // 模拟失败
    };

    std::optional<int> result = debugInstrumentAction<int>("fails", action);
    EXPECT_FALSE(result.has_value());

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"fails\" failed") != std::string::npos);
}

TEST_F(DebugInstrumentActionTest, DisabledInstrumentation) {
    debugInstrumentationEnabled = false; // 禁用调试工具

    auto action = []() -> std::optional<int> {
        debugPrint.callback("action()");
        return 1;
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"no-op\" took") == std::string::npos); // 确保没有性能测量输出
}

TEST_F(DebugInstrumentActionTest, NullDebugPrint) {
    debugPrint = DebugPrintWrapper(nullptr, -1); // 设置 debugPrint 为 nullptr
    auto action = []() -> std::optional<int> {
        debugPrint.call("action()"); // 这里不会输出
        return 1;
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.empty()); // 确保没有输出
}