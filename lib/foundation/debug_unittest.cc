#include <gtest/gtest.h>
#include <sstream>
#include <optional>
#include "debug.h"

class DebugInstrumentActionTest : public ::testing::Test {
protected:
    void SetUp() override {
        debugInstrumentationEnabled = true;
        originalDebugPrintCallback = debugPrint;
        debugPrint = [this](const std::string& message) {
            printBuffer << message << std::endl;
        };
    }

    void TearDown() override {
        debugInstrumentationEnabled = false;
        debugPrint = originalDebugPrintCallback;
        printBuffer.str("");
    }

    DebugPrintCallback originalDebugPrintCallback;
    std::stringstream printBuffer;
};

TEST_F(DebugInstrumentActionTest, WorksWithNonFailingActions) {
    auto action = []() -> std::optional<int> {
        debugPrint("action()");
        return 1;
    };

    std::optional<int> result = debugInstrumentAction<int>("no-op", action);
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 1);

    std::string output = printBuffer.str();
    std::cout << "Actual output: " << output << std::endl; // 打印调试信息
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"no-op\" took") != std::string::npos);
}

TEST_F(DebugInstrumentActionTest, HandlesFailingActions) {
    auto action = []() -> std::optional<int> {
        debugPrint("action()");
        return std::nullopt; // 模拟失败
    };

    std::optional<int> result = debugInstrumentAction<int>("fails", action);
    EXPECT_FALSE(result.has_value());

    std::string output = printBuffer.str();
    std::cout << "Actual output: " << output << std::endl; // 打印调试信息
    EXPECT_TRUE(output.find("action()") != std::string::npos);
    EXPECT_TRUE(output.find("Action \"fails\" failed") != std::string::npos);
}

//int main(int argc, char** argv) {
//    ::testing::InitGoogleTest(&argc, argv);
//    return RUN_ALL_TESTS();
//}
