#include "flutter/testing/testing.h"
#include "recognizer.h"
#include "gtest/gtest.h"

namespace keels {
namespace testing {
class RecognizerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // TestWidgetsFlutterBinding::EnsureInitialized();
    }
    void TearDown() override {}
};

} // namespace testing
} // namespace keels