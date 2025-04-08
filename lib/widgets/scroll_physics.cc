#include "flutter/lib/widgets/scroll_physics.h"
#include "flutter/lib/gestures/constants.h"

namespace keels {
ScrollPhysics::ScrollPhysics(const std::shared_ptr<ScrollPhysics>& parent) : parent(parent) {}

SpringDescription ScrollPhysics::_kDefaultSpring = SpringDescription::withDampingRatio(0.5, 100.0, 1.1);

const std::shared_ptr<ScrollPhysics> ScrollPhysics::buildParent(const std::shared_ptr<ScrollPhysics>& ancestor) {
    if (parent != nullptr) {
        return parent->applyTo(ancestor);
    }
    return ancestor;
}

const std::shared_ptr<ScrollPhysics> ScrollPhysics::applyTo(const std::shared_ptr<ScrollPhysics>& ancestor) {
    return std::make_shared<ScrollPhysics>(buildParent(ancestor));
}

double ScrollPhysics::applyPhysicsToUserOffset(const ScrollMetrics& position, double offset) {
    if (parent != nullptr) {
        return parent->applyPhysicsToUserOffset(position, offset);
    }
    return offset;
}

bool ScrollPhysics::shouldAcceptUserOffset(const ScrollMetrics& position) {
    if (!getAllowUserScrolling()) {
        return false;
    }

    if (parent == nullptr) {
        return position.getPixels() != 0.0 || position.getMinScrollExtent() != position.getMaxScrollExtent();
    }
    return parent->shouldAcceptUserOffset(position);
}

// [TODO] : depend on class BuildContext
// bool ScrollPhysics::recommendDeferredLoading(double velocity, const ScrollMetrics& metrics, BuildContext context) {
//     if (!parent) {
//         // FIXME: Replace View.of(context).physicalSize.longestSide with a suitable alternative.
//         const double maxPhysicalPixels = 1000.0; // Placeholder value
//         return std::abs(velocity) > maxPhysicalPixels;
//     }
//     return parent->recommendDeferredLoading(velocity, metrics);
// }

double ScrollPhysics::applyBoundaryConditions(const std::shared_ptr<ScrollMetrics>& position, double value) {
    if (parent != nullptr) {
        return parent->applyBoundaryConditions(position, value);
    }
    return 0.0;
}

double ScrollPhysics::adjustPositionForNewDimensions(
    const ScrollMetrics& oldPosition,
    const ScrollMetrics& newPosition,
    bool isScrolling,
    double velocity
) {
    if (parent != nullptr) {
        return parent->adjustPositionForNewDimensions(oldPosition, newPosition, isScrolling, velocity);
    }
    return newPosition.getPixels();
}

const std::shared_ptr<Simulation> ScrollPhysics::createBallisticSimulation(const ScrollMetrics& position, double velocity) {
    if (parent != nullptr) {
        return parent->createBallisticSimulation(position, velocity);
    }
    return nullptr;
}

const SpringDescription& ScrollPhysics::getSpring() {
    if (parent != nullptr) {
        return parent->getSpring();
    }
    return _kDefaultSpring;
}

// [TODO] : depend on WidgetsBinding.instance.window.devicePixelRatio
const Tolerance ScrollPhysics::getTolerance() {
    return toleranceFor(FixedScrollMetrics(std::nullopt, std::nullopt, -1, -1, AxisDirection::DOWN, -1));
}

const Tolerance ScrollPhysics::toleranceFor(const ScrollMetrics& metrics) {
    if (parent != nullptr) {
        return parent->toleranceFor(metrics);
    }
    return Tolerance(1.0 / metrics.getDevicePixelRatio(), 1e-3, 1.0 / (0.050 * metrics.getDevicePixelRatio()));
}

double ScrollPhysics::getMinFlingDistance() {
    if (parent != nullptr) {
        return parent->getMinFlingDistance();
    }
    return kTouchSlop; // Placeholder for kTouchSlop
}

double ScrollPhysics::getMinFlingVelocity() {
    if (parent != nullptr) {
        return parent->getMinFlingVelocity();
    }
    return kMinFlingVelocity; // Placeholder for kMinFlingVelocity
}

double ScrollPhysics::getMaxFlingVelocity() {
    if (parent != nullptr) {
        return parent->getMaxFlingVelocity();
    }
    return kMaxFlingVelocity; // Placeholder for kMaxFlingVelocity
}

double ScrollPhysics::carriedMomentum(double existingVelocity) {
    if (parent != nullptr) {
        return parent->carriedMomentum(existingVelocity);
    }
    return 0.0;
}

const std::optional<double> ScrollPhysics::getDragStartDistanceMotionThreshold() {
    if (parent != nullptr) {
        return parent->getDragStartDistanceMotionThreshold();
    }
    return std::nullopt;
}

bool ScrollPhysics::getAllowImplicitScrolling() {
    return true;
}

bool ScrollPhysics::getAllowUserScrolling() {
    return true;
}

std::string ScrollPhysics::toString() const {
    if (parent == nullptr) {
        return "ScrollPhysics";
    }
    return "ScrollPhysics -> " + parent->toString();
}
} // namespace keels