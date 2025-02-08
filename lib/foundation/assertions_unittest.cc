#include "assertions.h"
#include <gtest/gtest.h>

namespace keels {
    // TODO 补充UT
    TEST(AssertionsTest, FlutterErrorDefaultConstructor) {
        FlutterError error(
            'My Error Summary.\n'
            'My first description.\n'
            'My second description.',
        );
    }
}