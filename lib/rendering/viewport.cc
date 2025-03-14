#include <memory>
#include <map>
#include <algorithm>
#include "flutter/lib/rendering/viewport.h"

namespace keels {
const SemanticsTag RenderViewport::useTwoPaneSemantics = SemanticsTag("RenderViewport.twoPane");

const SemanticsTag RenderViewport::excludeFromScrolling = SemanticsTag("RenderViewport.excludeFromScrolling");

RenderAbstractViewport* RenderAbstractViewport::maybeOf(RenderObject* object) {
    while (object != nullptr) {
        if (isAbstractViewport(object)) {
            return reinterpret_cast<RenderAbstractViewport*>(object);
        }
        object = object->getParent();
    }
    return nullptr;
}

RenderAbstractViewport* RenderAbstractViewport::of(RenderObject* object) {
    auto* viewport = maybeOf(object);
    if (viewport == nullptr) {
        // [TODO] uncomment below
        // throw FlutterError(
        //     "RenderAbstractViewport::of() was called with a render object that was "
        //     "not a descendant of a RenderAbstractViewport.\n"
        //     "No RenderAbstractViewport render object ancestor could be found starting "
        //     "from the passed object.\n"
        // );
    }
    return viewport;
}

bool RenderAbstractViewport::isAbstractViewport(RenderObject* object) {
    auto kind = object->getRenderObjectKind();
    return (kind == RenderObjectKind::LIST_WHEEL_VIEWPORT ||
            kind == RenderObjectKind::VIEWPORT_BASE ||
            kind == RenderObjectKind::SINGLE_CHILD_VIEWPORT ||
            kind == RenderObjectKind::TWO_DIMENSIONAL_VIEWPORT);
}

void RenderViewport::setAnchor(double value) {
    assert(value >= 0.0 && value <= 1.0);
    if (value == _anchor) {
        return;
    }
    _anchor = value;
    RenderBox::markNeedsLayout();
}

void RenderViewport::setCenter(const std::shared_ptr<RenderSliver> &value) {
    if (value == _center) {
        return;
    }
    _center = value;
    RenderBox::markNeedsLayout();
}

void RenderViewport::performLayout() {
    switch (getAxis()) {
        case Axis::VERTICAL:
            getOffset()->applyViewportDimension(getSize().height());
            break;
        case Axis::HORIZONTAL:
            getOffset()->applyViewportDimension(getSize().width());
            break;
    }

    if (!getCenter()) {
        assert(getFirstChild() == nullptr);
        _minScrollExtent = 0.0;
        _maxScrollExtent = 0.0;
        _hasVisualOverflow = false;
        getOffset()->applyContentDimensions(0.0, 0.0);
        return;
    }
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));

    double mainAxisExtent, crossAxisExtent;
    if (getAxis() == Axis::VERTICAL) {
        mainAxisExtent = getSize().height();
        crossAxisExtent = getSize().width();
    } else {
        mainAxisExtent = getSize().width();
        crossAxisExtent = getSize().height();
    }

    const double centerOffsetAdjustment = getCenter()->getCenterOffsetAdjustment();
    const int maxLayoutCycles = _maxLayoutCyclesPerChild * getChildCount();

    double correction;
    int count = 0;
    do {
        // [TODO] support _attemptLayout
        // correction = _attemptLayout(mainAxisExtent, crossAxisExtent, getOffset()->getPixels() + centerOffsetAdjustment);
        correction = 0.0;
        if (correction != 0.0) {
            getOffset()->correctBy(correction);
        } else {
            if (getOffset()->applyContentDimensions(
                std::min(0.0, _minScrollExtent + mainAxisExtent * getAnchor()),
                std::max(0.0, _maxScrollExtent - mainAxisExtent * (1.0 - getAnchor()))
            )) break;
        }
        count++;
    } while (count < maxLayoutCycles);

    assert([&]() {
        if (count >= maxLayoutCycles) {
            // [TODO] uncomment below
            // throw FlutterError("Layout cycle exceeded");
        }
        return true;
    }());
}

double RenderViewport::maxScrollObstructionExtentBefore(const RenderSliver& child) {
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(child.constraints());
    GrowthDirection growthDirection = sliverConstraints->growthDirection;
    
    switch (growthDirection) {
        case GrowthDirection::FORWARD: {
            double pinnedExtent = 0.0;
            auto current = _center;
            while (current.get() != &child) {
                pinnedExtent += current->getGeometry()->maxScrollObstructionExtent();
                current = childAfter(current);
            }
            return pinnedExtent;
        }
        case GrowthDirection::REVERSE: {
            double pinnedExtent = 0.0;
            auto current = childBefore(_center);
            while (current.get() != &child) {
                pinnedExtent += current->getGeometry()->maxScrollObstructionExtent();
                current = childBefore(current);
            }
            return pinnedExtent;
        }
    }
}

void RenderViewport::applyPaintTransform(const RenderObject& child, Matrix4& transform) {
    auto* parentData = static_cast<SliverPhysicalParentData*>(child.parentData.get());
    assert(parentData != nullptr);
    parentData->applyPaintTransform(transform);
}

double RenderViewport::computeChildMainAxisPosition(const RenderSliver& child, double parentMainAxisPosition) {
    auto* parentData = static_cast<SliverPhysicalParentData*>(child.parentData.get());
    assert(parentData != nullptr);
    Offset paintOffset = parentData->paintOffset;
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(child.constraints());
    AxisDirection effectiveDir = applyGrowthDirectionToAxisDirection(
        sliverConstraints->axisDirection, 
        sliverConstraints->growthDirection
    );
    
    switch (effectiveDir) {
        case AxisDirection::DOWN:
            return parentMainAxisPosition - paintOffset.dy();
        case AxisDirection::RIGHT:
            return parentMainAxisPosition - paintOffset.dx();
        case AxisDirection::UP:
            return child.getGeometry()->paintExtent() - (parentMainAxisPosition - paintOffset.dy());
        case AxisDirection::LEFT:
            return child.getGeometry()->paintExtent() - (parentMainAxisPosition - paintOffset.dx());
    }
}

int RenderViewport::getIndexOfFirstChild() {
    assert(getCenter());
    // [TODO] ambiguous conversion from derived class 'keels::RenderViewport' to base class 'RenderObject'
    // assert(static_cast<RenderObject*>(getCenter()->getParent()) == static_cast<RenderObject*>(this));
    assert(getFirstChild());
    
    int count = 0;
    auto child = _center;
    while (child != getFirstChild()) {
        count--;
        child = childBefore(child);
    }
    return count;
}

std::string RenderViewport::labelForChild(int index) {
    return index == 0 ? "center child" : "child " + std::to_string(index);
}

std::vector<std::shared_ptr<RenderSliver>> RenderViewport::getChildrenInPaintOrder() {
    std::vector<std::shared_ptr<RenderSliver>> children;
    if (!getFirstChild()) return children;
    
    // Forward traverse from first to center
    auto child = getFirstChild();
    while (child != _center) {
        children.push_back(child);
        child = childAfter(child);
    }
    
    // Reverse traverse from last to center
    child = getLastChild();
    while (true) {
        children.push_back(child);
        if (child == _center) break;
        child = childBefore(child);
    }
    return children;
}
} // namespace keels