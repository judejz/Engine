#include "print.h"
#include <gtest/gtest.h>
#include <sstream>
#include <chrono>
#include <iostream>
#include <thread>

using namespace std::chrono_literals;

namespace keels {
    class OutputCapturer {
    public:
        OutputCapturer() : original(std::cout.rdbuf(buffer.rdbuf())) {}

        ~OutputCapturer() { std::cout.rdbuf(original); }

        std::vector<std::string> getLines() {
            std::vector<std::string> lines;
            std::string line;
            while (std::getline(buffer, line)) {
                lines.push_back(line);
            }
            return lines;
        }

        std::stringstream buffer;

        std::streambuf *original;
    };
} // namespace keels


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
        debugPrintDone().wait();
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello, world"}));
    }

    {
        OutputCapturer oc;
        debugPrintThrottled("Hello, world", 10);
        debugPrintDone().wait();
        EXPECT_EQ(oc.getLines(), (std::vector<std::string>{"Hello,", "world"}));
    }
}
