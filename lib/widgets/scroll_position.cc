#include "flutter/lib/widgets/scroll_position.h"

namespace keels {
double ScrollPosition::getMinScrollExtent() const {
    return _minScrollExtent.value();
}

double ScrollPosition::getMaxScrollExtent() const {
    return _maxScrollExtent.value();
}

bool ScrollPosition::hasContentDimensions() const {
    return _minScrollExtent.has_value() && _maxScrollExtent.has_value();
}

double ScrollPosition::getPixels() const {
    return _pixels;
}

bool ScrollPosition::hasPixels() const {
    return _pixels != -1;
}

double ScrollPosition::getViewportDimension() const {
    return _viewportDimension;
}

bool ScrollPosition::hasViewportDimension() const {
    return _viewportDimension != -1;
}

AxisDirection ScrollPosition::getAxisDirection() const {
    return _axisDirection;
}

double ScrollPosition::getDevicePixelRatio() const {
    return _devicePixelRatio;
}

bool ScrollPosition::haveDimensions() const {
    return _haveDimensions;
}
} // namespace keels