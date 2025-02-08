#include "assertions.h"
#include <gtest/gtest.h>

namespace keels {
    TEST(AssertionsTest, FlutterErrorDefaultConstructor) {
        // TODO add UT
        FlutterError error(
            "My Error Summary.\n",
            "My first description.\n",
            "My second description."
        );
    }
}