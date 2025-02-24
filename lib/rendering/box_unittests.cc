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
        // There is a discrepancy between the Linux and macOS platforms where macOS
        // has a same-named 'size' causing compilation failure.
        //  The current modification specifies the 'size' in the Keel namespace.
        setSize(keels::Size(200, 200));
    }

    // performLayout is left unimplemented to test the error reported if it is missing.
};

class MissingSetSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        // Intentionally left empty to test error handling
    }
};
