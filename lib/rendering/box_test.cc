#include "box.h"
#include <gtest/gtest.h>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cmath>

class MissingPerformLayoutRenderBox : public RenderBox {
public:
    void triggerExceptionSettingSizeOutsideOfLayout() {
        setSize(Size(200, 200));
    }

    // performLayout is left unimplemented to test the error reported if it is missing.
};

class FakeMissingSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        setSize(constraints_.biggest);
    }

    bool hasSize() const override {
        return !fakeMissingSize_ && RenderBox::hasSize();
    }

    void setFakeMissingSize(bool value) { fakeMissingSize_ = value; }
    bool getFakeMissingSize() { return fakeMissingSize_; }

private:
    bool fakeMissingSize_ = false;
};

class MissingSetSizeRenderBox : public RenderBox {
public:
    void performLayout() override {
        // Intentionally left empty to test error handling
    }
};

class BadBaselineRenderBox : public RenderBox {
public:
    void performLayout() override {
        setSize(constraints_.biggest);
    }

    double computeDistanceToActualBaseline() override {
        throw std::runtime_error("Baseline computation failed.");
    }
};
