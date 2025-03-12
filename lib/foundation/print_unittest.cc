#include "flutter/lib/foundation/print.h"
#include "flutter/lib/foundation/capture_output.h"
#include <gtest/gtest.h>
#include <sstream>
#include <chrono>
#include <iostream>
#include <thread>
#include <optional>
#include <vector>
#include <string>

using namespace keels;

TEST(PrintTest, DebugPrint) {
    {
        OutputCapturer oc;
        debugPrintSynchronously("Hello, world");
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello, world"}));
    }

    {
        OutputCapturer oc;
        debugPrintSynchronously("Hello, world", 10);
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello,", "world"}));
    }

    for (int64_t i = 0; i < 14; ++i) {
        OutputCapturer oc;
        debugPrintSynchronously("Hello,   world", i);
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello,", "world"}));
    }

    {
        OutputCapturer oc;
        debugPrintThrottled("Hello, world");
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello, world"}));
    }

    {
        OutputCapturer oc;
        debugPrintThrottled("Hello, world", 10);
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello,", "world"}));
    }
}

TEST(PrintTest, DebugPrintThrottling) {
    {
        OutputCapturer oc;
        debugPrintThrottled(std::string(22 * 1024, 'A') + "\nB");
        EXPECT_EQ(oc.getLines().size(), static_cast<size_t>(1));
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EXPECT_EQ(oc.getLines().size(), static_cast<size_t>(2));
    }
    {
        OutputCapturer oc;
        debugPrintThrottled(std::string(22 * 1024, 'C'));
        debugPrintThrottled("D");
        EXPECT_EQ(oc.getLines().size(), static_cast<size_t>(1));
        std::this_thread::sleep_for(std::chrono::seconds(2));
        EXPECT_EQ(oc.getLines().size(), static_cast<size_t>(2));
    }
}

TEST(PrintTest, DebugPrintCanPrintNull) {
    {
        OutputCapturer oc;
        debugPrintThrottled(std::nullopt);
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"null"}));
    }
    {
        OutputCapturer oc;
        debugPrintThrottled(std::nullopt, 80);
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"null"}));
    }
}