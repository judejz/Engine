#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "debug.h"

using namespace keels;
class DebugInstrumentActionTest : public ::testing::Test {
protected:
    DebugInstrumentActionTest()
        : originalDebugPrintCallback(nullptr, -1) {} // 显式初始化

    void printFunc(const std::string& message) {
        printBuffer << message << std::endl;
    }

    void SetUp() override {
        debugInstrumentationEnabled = true;
        originalDebugPrintCallback = debugPrintWrapper;

        // Use a lambda to wrap the non-static member function
        debugPrintWrapper = registerDebugPrintCallback(
            [this](const std::optional<std::string>& message, const std::optional<int64_t>& wrapWidth) {
                if (message.has_value()) {
                    this->printFunc(message.value());
                }
            }
        );

        // Ensure printBuffer is empty at the start of each test
        printBuffer.str("");
    }

    void TearDown() override {
        debugInstrumentationEnabled = false;
        debugPrintWrapper = originalDebugPrintCallback;
        printBuffer.str("");
    }

    DebugPrintWrapper originalDebugPrintCallback;
    std::stringstream printBuffer;
};

TEST_F(DebugInstrumentActionTest, WorksWithNonFailingActions) {
    auto action = [](){
        return std::async(std::launch::async, []() -> std::optional<int> { 
            debugPrintWrapper.callback("action()", std::nullopt);
            return std::make_optional(1);
        });
    };

    auto result = debugInstrumentAction<int>("no-op", action).get();
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"no-op\" took") != std::string::npos);
}

TEST_F(DebugInstrumentActionTest, HandlesFailingActions) {
    auto action = [](){
        return std::async(std::launch::async, []() -> std::optional<int> { 
            debugPrintWrapper.callback("action()", std::nullopt);
            return std::nullopt; // execute failed
        });
    };

    std::optional<int> result = debugInstrumentAction<int>("fails", action).get();
    EXPECT_FALSE(result.has_value());

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"fails\" failed") != std::string::npos);
}

TEST_F(DebugInstrumentActionTest, DisabledInstrumentation) {
    debugInstrumentationEnabled = false; // 禁用调试工具

    auto action = [](){
        return std::async(std::launch::async, []() -> std::optional<int> { 
            debugPrintWrapper.callback("action()", std::nullopt);
            return std::make_optional(1);
        });
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action).get();
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"no-op\" took") == std::string::npos); // 确保没有性能测量输出
}

TEST_F(DebugInstrumentActionTest, NullDebugPrint) {
    debugPrintWrapper = DebugPrintWrapper(nullptr, -1); // 设置 debugPrint 为 nullptr
    auto action = [](){
        return std::async(std::launch::async, []() -> std::optional<int> { 
            debugPrintWrapper.call("action()"); // 这里不会输出
            return std::make_optional(1);
        });
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action).get();
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    EXPECT_TRUE(output.empty()); // 确保没有输出
}