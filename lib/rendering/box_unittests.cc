#include "box.h"
#include <gtest/gtest.h>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cmath>

using namespace keels;

class MissingPerformLayoutRenderBox : public RenderBox {
public:
    void triggerExceptionSettingSizeOutsideOfLayout() {
        setSize(Size(200, 200));
    }

    // performLayout is left unimplemented to test the error reported if it is missing.
};

class MissingSetSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        // Intentionally left empty to test error handling
    }
};
