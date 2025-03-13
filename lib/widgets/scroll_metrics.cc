#include "flutter/lib/widgets/scroll_metrics.h"

namespace keels {
std::shared_ptr<FixedScrollMetrics> ScrollMetrics::copyWith(
    const std::optional<double>& minScrollExtent,
    const std::optional<double>& maxScrollExtent,
    const double pixels,
    const double viewportDimension,
    const std::optional<AxisDirection>& axisDirection,
    const std::optional<double>& devicePixelRatio
) {
    std::optional<double> minScrollExtentTmp = std::nullopt;
    std::optional<double> maxScrollExtentTmp = std::nullopt;
    if (hasContentDimensions()) {
        minScrollExtentTmp = getMinScrollExtent();
        maxScrollExtentTmp = getMaxScrollExtent();
    }
    
    double pixelsTmp = -1;
    if (hasPixels()) {
        pixelsTmp = getPixels();
    }

    double viewportDimensionTmp = -1;
    if (hasViewportDimension()) {
        viewportDimensionTmp = getViewportDimension();
    }
    return std::make_shared<FixedScrollMetrics>(
        minScrollExtent.has_value() ? minScrollExtent : minScrollExtentTmp,
        maxScrollExtent.has_value() ? maxScrollExtent : maxScrollExtentTmp,
        pixels == -1 ? pixelsTmp : pixels,
        viewportDimension == -1 ? viewportDimensionTmp : viewportDimension,
        axisDirection.value_or(getAxisDirection()),
        devicePixelRatio.value_or(getDevicePixelRatio())
    );
}

Axis ScrollMetrics::getAxis() const {
    return axisDirectionToAxis(getAxisDirection());
}

bool ScrollMetrics::getOutOfRange() const {
    return getPixels() < getMinScrollExtent() || getPixels() > getMaxScrollExtent();
}

bool ScrollMetrics::getAtEdge() const {
    return getPixels() == getMinScrollExtent() || getPixels() == getMaxScrollExtent();
}

double ScrollMetrics::getExtentBefore() const {
    return std::max(getPixels() - getMinScrollExtent(), 0.0);
}

double ScrollMetrics::getExtentInside() const {
    assert(getMinScrollExtent() <= getMaxScrollExtent());
    return getViewportDimension()
        - clampDouble(getMinScrollExtent() - getPixels(), 0, getViewportDimension())
        - clampDouble(getPixels() - getMaxScrollExtent(), 0, getViewportDimension());
}

double ScrollMetrics::getExtentAfter() const {
    return std::max(getMaxScrollExtent() - getPixels(), 0.0);
}

double ScrollMetrics::getExtentTotal() const {
    return getMaxScrollExtent() - getMinScrollExtent() + getViewportDimension();
}

// Implementation of FixedScrollMetrics methods
FixedScrollMetrics::FixedScrollMetrics(
    const std::optional<double>& minScrollExtent,
    const std::optional<double>& maxScrollExtent,
    const double pixels,
    const double viewportDimension,
    AxisDirection axisDirection,
    double devicePixelRatio
) : _minScrollExtent(minScrollExtent),
    _maxScrollExtent(maxScrollExtent),
    _pixels(pixels),
    _viewportDimension(viewportDimension),
    _axisDirection(axisDirection),
    _devicePixelRatio(devicePixelRatio) {}

double FixedScrollMetrics::getMinScrollExtent() const {
    return _minScrollExtent.value();
}

double FixedScrollMetrics::getMaxScrollExtent() const {
    return _maxScrollExtent.value();
}

bool FixedScrollMetrics::hasContentDimensions() const {
    return _minScrollExtent.has_value() && _maxScrollExtent.has_value();
}

double FixedScrollMetrics::getPixels() const {
    return _pixels;
}

bool FixedScrollMetrics::hasPixels() const {
    return _pixels != -1;
}

double FixedScrollMetrics::getViewportDimension() const {
    return _viewportDimension;
}

bool FixedScrollMetrics::hasViewportDimension() const {
    return _viewportDimension != -1;
}

AxisDirection FixedScrollMetrics::getAxisDirection() const {
    return _axisDirection;
}

double FixedScrollMetrics::getDevicePixelRatio() const {
    return _devicePixelRatio;
}

std::string FixedScrollMetrics::toString() const {
    return "FixedScrollMetrics(" +
        std::to_string(getExtentBefore()) + "..[" +
        std::to_string(getExtentInside()) + "].." +
        std::to_string(getExtentAfter()) + ")";
}
} // namespace keels