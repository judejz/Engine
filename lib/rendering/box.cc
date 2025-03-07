#include "box.h"
#include "lerp.h"
#include "math.h"
#include "flutter/lib/base/clamp.h"
#include "flutter/lib/painting/matrix_utils.h"
#include <algorithm>
#include <sstream>
#include <cmath>
#include <string>
#include <cassert>
#include <cstdint>
#include <limits>

namespace keels {
_DryLayout _DryLayout::dryLayout = _DryLayout();
_Baseline _Baseline::baseline = _Baseline();

BoxConstraints BoxConstraints::tight(const Size& size) {
    return BoxConstraints(size.width(), size.width(), size.height(), size.height());
}

BoxConstraints BoxConstraints::tightFor(std::optional<double> width, std::optional<double> height) {
    return BoxConstraints(
        width.has_value() ? width.value() : 0.0,
        width.has_value() ? width.value() : std::numeric_limits<double>::infinity(),
        height.has_value() ? height.value() : 0.0,
        height.has_value() ? height.value() : std::numeric_limits<double>::infinity()
    );
}

BoxConstraints BoxConstraints::tightForFinite(double width, double height) { 

    double tempMinWidth = (width != std::numeric_limits<double>::infinity()) ? width : 0.0;
    double tempMaxWidth = (width != std::numeric_limits<double>::infinity()) ? width : std::numeric_limits<double>::infinity();
    double tempMinHeight = (height != std::numeric_limits<double>::infinity()) ? height : 0.0;
    double tempMaxHeight = (height != std::numeric_limits<double>::infinity()) ? height : std::numeric_limits<double>::infinity();
    return BoxConstraints(tempMinWidth, tempMaxWidth, tempMinHeight, tempMaxHeight);
}

BoxConstraints BoxConstraints::loose(const Size& size) {
    return BoxConstraints(0.0, size.width(), 0.0, size.height());
}

BoxConstraints BoxConstraints::expand(std::optional<double> width, std::optional<double> height) {
    return BoxConstraints(
        (width != std::nullopt) ? width.value() : std::numeric_limits<double>::infinity(),
        (width != std::nullopt) ? width.value() : std::numeric_limits<double>::infinity(),
        (height != std::nullopt) ? height.value() : std::numeric_limits<double>::infinity(),
        (height != std::nullopt) ? height.value() : std::numeric_limits<double>::infinity()
    );
}

BoxConstraints BoxConstraints::fromViewConstraints(ViewConstraints constraints) {
    return BoxConstraints(constraints.minWidth,
      constraints.maxWidth,
      constraints.minHeight,
      constraints.maxHeight);
}

BoxConstraints BoxConstraints::copyWith(std::optional<double> minWidthArg,
                                   std::optional<double> maxWidthArg,
                                   std::optional<double> minHeightArg,
                                   std::optional<double> maxHeightArg) const {
    return BoxConstraints(
        minWidthArg.has_value() ? minWidthArg.value() : this->minWidth,
        maxWidthArg.has_value() ? maxWidthArg.value() : this->maxWidth,
        minHeightArg.has_value() ? minHeightArg.value() : this->minHeight,
        maxHeightArg.has_value() ? maxHeightArg.value() : this->maxHeight
    );
}


BoxConstraints BoxConstraints::deflate(const EdgeInsetsGeometry& edges) const {
    // assert(debugAssertIsValid());
    double horizontal = edges.horizontal();
    double vertical = edges.vertical();
    double deflatedMinWidth = std::max(0.0, minWidth - horizontal);
    double deflatedMinHeight = std::max(0.0, minHeight - vertical);
    return BoxConstraints(
        deflatedMinWidth,
        std::max(deflatedMinWidth, maxWidth - horizontal),
        deflatedMinHeight,
        std::max(deflatedMinHeight, maxHeight - vertical)
    );
}

BoxConstraints BoxConstraints::loosen() const {
    // assert(debugAssertIsValid());
    return BoxConstraints(
        0.0,
        maxWidth,
        0.0,
        maxHeight
    );
}

BoxConstraints BoxConstraints::enforce(const BoxConstraints& constraints) const {
    return BoxConstraints(
        clampDouble(minWidth, constraints.minWidth, constraints.maxWidth),
        clampDouble(maxWidth, constraints.minWidth, constraints.maxWidth),
        clampDouble(minHeight, constraints.minHeight, constraints.maxHeight),
        clampDouble(maxHeight, constraints.minHeight, constraints.maxHeight)
    );
}

BoxConstraints BoxConstraints::tighten(std::optional<double> width, std::optional<double> height) const {
    return BoxConstraints(
        width.has_value() ? clampDouble(width.value(), minWidth, maxWidth) : minWidth,
        width.has_value() ? clampDouble(width.value(), minWidth, maxWidth) : maxWidth,
        height.has_value() ? clampDouble(height.value(), minHeight, maxHeight) : minHeight,
        height.has_value() ? clampDouble(height.value(), minHeight, maxHeight) : maxHeight
    );
}

BoxConstraints BoxConstraints::flipped() const {
    return BoxConstraints(
        minHeight,
        maxHeight,
        minWidth,
        maxWidth
    );
}

BoxConstraints BoxConstraints::widthConstraints() const {
    return BoxConstraints(
        minWidth,
        maxWidth,
        0.0,
        std::numeric_limits<double>::infinity()
    );
}

BoxConstraints BoxConstraints::heightConstraints() const {
    return BoxConstraints(
        0.0,
        std::numeric_limits<double>::infinity(),
        minHeight,
        maxHeight
    );
}

double BoxConstraints::constrainWidth(double width) const {
    // assert(debugAssertIsValid());
    return clampDouble(width, minWidth, maxWidth);
}

double BoxConstraints::constrainHeight(double height) const {
    // assert(debugAssertIsValid());
    return clampDouble(height, minHeight, maxHeight);
}

Size BoxConstraints::constrainDimensions(double width, double height) const {
    return Size(constrainWidth(width), constrainHeight(height));
}

Size BoxConstraints::constrain(const Size& size) const {
    Size result = Size(constrainWidth(size.width()), constrainHeight(size.height()));
    // [TODO]
    // assert(() {
    //   result = _debugPropagateDebugSize(size, result);
    //   return true;
    // }());
    return result;
}

Size BoxConstraints::constrainSizeAndAttemptToPreserveAspectRatio(const Size& size) const {
    if (isTight()) {
        Size result = smallest();
        // [TODO]
        // assert(() {
        //    result = _debugPropagateDebugSize(size, result);
        //    return true;
        //}());
      return result;
    }

    double width = size.width();
    double height = size.height();
    assert(width > 0.0);
    assert(height > 0.0);
    double aspectRatio = width / height;

    if (width > maxWidth) {
        width = maxWidth;
        height = width / aspectRatio;
    }

    if (height > maxHeight) {
        height = maxHeight;
        width = height * aspectRatio;
    }

    if (width < minWidth) {
        width = minWidth;
        height = width / aspectRatio;
    }

    if (height < minHeight) {
        height = minHeight;
        width = height * aspectRatio;
    }

    Size result(constrainWidth(width), constrainHeight(height));
      // [TODO]
      // assert(() {
      //    result = _debugPropagateDebugSize(size, result);
      //    return true;
      //}());
    return result;
}

Size BoxConstraints::biggest() const {
    return Size(constrainWidth(), constrainHeight());
}

Size BoxConstraints::smallest() const {
    return Size(constrainWidth(0.0), constrainHeight(0.0));
}

bool BoxConstraints::hasTightWidth() const {
    return minWidth >= maxWidth;
}

bool BoxConstraints::hasTightHeight() const {
    return minHeight >= maxHeight;
}

bool BoxConstraints::isTight() const {
    return hasTightWidth() && hasTightHeight();
}

bool BoxConstraints::hasBoundedWidth() const {
    return maxWidth < std::numeric_limits<double>::infinity();
}

bool BoxConstraints::hasBoundedHeight() const {
    return maxHeight < std::numeric_limits<double>::infinity();
}

bool BoxConstraints::hasInfiniteWidth() const {
    return !std::isfinite(minWidth);
}

bool BoxConstraints::hasInfiniteHeight() const {
    return !std::isfinite(minHeight);
}

bool BoxConstraints::isSatisfiedBy(const Size& size) const {
    // assert(debugAssertIsValid());
    return (minWidth <= size.width()) && (size.width() <= maxWidth) &&
           (minHeight <= size.height()) && (size.height() <= maxHeight);
}

BoxConstraints BoxConstraints::operator*(double factor) const {
    return BoxConstraints(
        minWidth * factor,
        maxWidth * factor,
        minHeight * factor,
        maxHeight * factor
    );
}

BoxConstraints BoxConstraints::operator/(double factor) const {
    return BoxConstraints(
        minWidth / factor,
        maxWidth / factor,
        minHeight / factor,
        maxHeight / factor
    );
}

// [TODO] not correct
BoxConstraints BoxConstraints::integerDivide(double factor) const {
    return BoxConstraints(
        std::trunc(minWidth / factor),
        std::trunc(maxWidth / factor),
        std::trunc(minHeight / factor),
        std::trunc(maxHeight / factor)
    );
}

BoxConstraints BoxConstraints::operator%(double value) const {
    return BoxConstraints(
        std::fmod(minWidth, value),
        std::fmod(maxWidth, value),
        std::fmod(minHeight, value),
        std::fmod(maxHeight, value)
    );
}

std::shared_ptr<BoxConstraints> BoxConstraints::lerp(std::shared_ptr<BoxConstraints> a, std::shared_ptr<BoxConstraints> b, double t) {
    if (a == b) {
        return a;
    }
    if (a == nullptr) {
        BoxConstraints result = (*b) * t;
        return std::make_shared<BoxConstraints>(result);
    }
    if (b == nullptr) {
        BoxConstraints result = (*a) * (1.0 - t);
        return std::make_shared<BoxConstraints>(result);
    }
    // assert(a->debugAssertIsValid());
    // assert(b->debugAssertIsValid());
    return std::make_shared<BoxConstraints>(
        std::isfinite(a->minWidth) ? lerpDouble(a->minWidth, b->minWidth, t) : std::numeric_limits<double>::infinity(),
        std::isfinite(a->maxWidth) ? lerpDouble(a->maxWidth, b->maxWidth, t) : std::numeric_limits<double>::infinity(),
        std::isfinite(a->minHeight) ? lerpDouble(a->minHeight, b->minHeight, t) : std::numeric_limits<double>::infinity(),
        std::isfinite(a->maxHeight) ? lerpDouble(a->maxHeight, b->maxHeight, t) : std::numeric_limits<double>::infinity()
    );
}

bool BoxConstraints::isNormalized() const {
    return minWidth >= 0.0 &&
           minWidth <= maxWidth &&
           minHeight >= 0.0 &&
           minHeight <= maxHeight;
}

BoxConstraints BoxConstraints::normalize() const {
    if (isNormalized()) {
        return *this;
    }
    double normalizedMinWidth = std::max(0.0, minWidth);
    double normalizedMinHeight = std::max(0.0, minHeight);
    return BoxConstraints(
        normalizedMinWidth,
        std::max(normalizedMinWidth, maxWidth),
        normalizedMinHeight,
        std::max(normalizedMinHeight, maxHeight)
    );
}

bool BoxConstraints::operator==(const BoxConstraints& other) const {
    // assert(other.debugAssertIsValid());
    if (&other == this) {
      return true;
    }
    return minWidth == other.minWidth &&
           maxWidth == other.maxWidth &&
           minHeight == other.minHeight &&
           maxHeight == other.maxHeight;
}

bool BoxConstraints::operator!=(const BoxConstraints& other) const {
    return !(*this == other);
}

std::string BoxConstraints::toString() const {
    std::string annotation = isNormalized() ? "; NORMALIZED" : "; NOT NORMALIZED";
    if (!std::isfinite(minWidth) && !std::isfinite(minHeight)) {
        return "BoxConstraints(biggest" + annotation;
    }
    if (minWidth == 0 && !std::isfinite(maxWidth) &&
        minHeight == 0 && !std::isfinite(maxHeight)) {
        return "BoxConstraints(unconstrained" + annotation;
    }
    std::ostringstream oss;
    oss << "BoxConstraints(";
    oss << "minWidth=" << minWidth << ", ";
    oss << "maxWidth=" << maxWidth << ", ";
    oss << "minHeight=" << minHeight << ", ";
    oss << "maxHeight=" << maxHeight << ")";
    return oss.str();
}

int RenderBox::_debugIntrinsicsDepth = 0;
bool RenderBox::_debugDryLayoutCalculationValid = true;
bool RenderBox::_debugDoingBaseline = false;

RenderBox::RenderBox() :
    RenderObject(RenderObjectKind::BOX),
    _layoutCacheStorage(std::make_unique<_LayoutCacheStorage>()) {}


void RenderBox::setupParentData(const std::shared_ptr<RenderObject>& child) {
    assert(child);
    if (child->parentData && (child->parentData->getParengDataKind() == ParentDataKind::BOX)) {
        child->parentData = std::make_unique<BoxParentData>();
    }
}

double RenderBox::getMinIntrinsicWidth(double height) {
    // [TODO] Throw a exception when height<0.0
    //  @mustCallSuper should be implemented in subclass
    assert(height >= 0.0);
    _IntrinsicDimension input(_IntrinsicDimensionType::minWidth);
    return _computeIntrinsics<double, double>(
        input, height, [this](double h) { return computeMinIntrinsicWidth(h); });
}

double RenderBox::computeMinIntrinsicWidth(double) {
    return 0.00;
}

double RenderBox::getMaxIntrinsicWidth(double height) {
    // [TODO] Throw a exception when height<0.0
    assert(height >= 0.0);
    _IntrinsicDimension input(_IntrinsicDimensionType::maxWidth);
    return _computeIntrinsics<double, double>(
        input, height, [this](double h) { return computeMaxIntrinsicWidth(h); });
}

double RenderBox::computeMaxIntrinsicWidth(double) {
    return 0.00;
}

double RenderBox::getMinIntrinsicHeight(double width) {
    // [TODO] Throw a exception when width<0.0
    assert(width >= 0.0);
    _IntrinsicDimension input(_IntrinsicDimensionType::minHeight);
    return _computeIntrinsics<double, double>(
        input, width, [this](double w) { return computeMinIntrinsicHeight(w); });
}

double RenderBox::computeMinIntrinsicHeight(double) {
    return 0.00;
}

double RenderBox::getMaxIntrinsicHeight(double width) {
    // [TODO] Throw a exception when width<0.0
    assert(width >= 0.0);
    _IntrinsicDimension input(_IntrinsicDimensionType::maxHeight);
    return _computeIntrinsics<double, double>(
        input, width, [this](double w) { return computeMaxIntrinsicHeight(w); });
}

double RenderBox::computeMaxIntrinsicHeight(double) {
    return 0.00;
}

Size RenderBox::getDryLayout(const BoxConstraints& constraints) {
    return _computeIntrinsics<BoxConstraints, Size>
        (_DryLayout::dryLayout, constraints, [this](const BoxConstraints& c) { return _computeDryLayout(c); });
}

Size RenderBox::computeDryLayout(const Constraints& constraints) {
    // [TODO]: Only in debug mode
    // assert(debugCannotComputeDryLayout());
    return Size::zero;
}

Size RenderBox::_computeDryLayout(const BoxConstraints& constraints) {
    // [TODO]: Only in debug mode
    // assert(!_computingThisDryLayout);
    // _computingThisDryLayout = true;
    Size result = computeDryLayout(constraints);
    // [TODO]: Only in debug mode
    // assert(_computingThisDryLayout);
    // _computingThisDryLayout = false;
    return result;
}

std::optional<double> RenderBox::getDryBaseline(const BoxConstraints& constraints, TextBaseline baseline) {
    std::pair<BoxConstraints, TextBaseline> input = std::make_pair(constraints, baseline);
    auto baselineOffset = _computeIntrinsics<std::pair<BoxConstraints, TextBaseline>, BaselineOffset>
        (_Baseline::baseline, input,
            [this](const std::pair<BoxConstraints, TextBaseline>& p) { return _computeDryBaseline(p); });
    // This assert makes sure computeDryBaseline always gets called in debug mode,
    // in case the computeDryBaseline implementation invokes debugCannotComputeDryLayout.
    assert(baselineOffset.offset_ == computeDryBaseline(constraints, baseline));
    return baselineOffset.offset_;
}

BaselineOffset RenderBox::_computeDryBaseline(const std::pair<BoxConstraints, TextBaseline>& pair) {
    // [TODO]: Only in debug mode
    // assert(!_computingThisDryBaseline);
    // _computingThisDryBaseline = true;
    BaselineOffset result(computeDryBaseline(pair.first, pair.second));
    // [TODO]: Only in debug mode
    // assert(_computingThisDryBaseline);
    // _computingThisDryBaseline = false;
    return result;
}

std::optional<double> RenderBox::computeDryBaseline(const BoxConstraints& constraints, TextBaseline baseline) {
    // [TODO]: Only in debug mode
    // assert(!debugCannotComputeDryLayout());
    std::optional<double> result;
    return result;
}

bool RenderBox::hasSize() const {
    return _size.has_value();
}

Size RenderBox::getSize() const {
    // [TODO]: info print and throw exception
    assert(hasSize());
    return _size.value();
}

void RenderBox::setSize(const Size& value) {
    assert(!(getDebugDoingThisResize() && getDebugDoingThisLayout()));
    assert(sizedByParent() || !getDebugDoingThisResize());
    // [TODO]: info print and throw exception
    _size = value;
    assert([&]() {
        debugAssertDoesMeetConstraints();
        return true;
    }());
}

Rect RenderBox::getSemanticBounds() const {
    return Offset::zero & getSize();
}

void RenderBox::debugResetSize() {
    setSize(getSize());
}

bool RenderBox::_debugSetDoingBaseline(bool value) {
    _debugDoingBaseline = value;
    return true;
}

std::optional<double> RenderBox::getDistanceToBaseline(TextBaseline baseline, bool onlyReal) {
    assert(!_debugDoingBaseline);
    assert(!debugNeedsLayout() || RenderObject::debugCheckingIntrinsics);
    assert(_debugSetDoingBaseline(true));
    // [TODO]: exception info
    // try {
    auto result = getDistanceToActualBaseline(baseline);
    // } catch (...) {
    //     assert(_debugSetDoingBaseline(false));
    //     // throw;
    //     return;
    // }
    assert(_debugSetDoingBaseline(false));
    if (result == std::nullopt && !onlyReal) {
        return getSize().height();
    }
    return result;
}

std::optional<double> RenderBox::getDistanceToActualBaseline(TextBaseline baseline) {
    assert(_debugDoingBaseline);
    auto curConstraint = constraints();
    auto boxConstraint = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    std::pair<BoxConstraints, TextBaseline> input = std::make_pair(*boxConstraint, baseline);
    return _computeIntrinsics<std::pair<BoxConstraints, TextBaseline>, BaselineOffset>(_Baseline::baseline, input,
                              [this](const std::pair<BoxConstraints, TextBaseline>& p) { return BaselineOffset(computeDistanceToActualBaseline(p.second)); })
                                  .offset_;
}

std::shared_ptr<const Constraints> RenderBox::constraints() const {
    return RenderObject::constraints();
}

// [TODO]: 
void RenderBox::debugAssertDoesMeetConstraints() const {
//     assert([this]() {
//         if (!hasSize()) {
//             throw FlutterError("RenderBox did not set its size during layout.");
//         }
//         if (!getSize().isFinite()) {
//             throw FlutterError("RenderBox object was given an infinite size during layout.");
//         }
//         if (!constraints().isSatisfiedBy(getSize())) {
//             throw FlutterError("RenderBox does not meet its constraints.");
//         }
//         return true;
//     }());
}

void RenderBox::markNeedsLayout() {
    // If `_layoutCacheStorage.clear` returns true, then this [RenderBox]'s layout
    // is used by the parent's layout algorithm (it's possible that the parent
    // only used the intrinsics for paint, but there's no good way to detect that
    // so we conservatively assume it's a layout dependency).
    //
    // A render object's performLayout implementation may depend on the baseline
    // location or the intrinsic dimensions of a descendant, even when there are
    // relayout boundaries between them. The `_layoutCacheStorage` being non-empty
    // indicates that the parent depended on this RenderBox's baseline location,
    // or intrinsic sizes, and thus may need relayout, regardless of relayout
    // boundaries.
    //
    // Some calculations may fail (dry baseline, for example). The layout
    // dependency is still established, but only from the RenderBox that failed
    // to compute the dry baseline to the ancestor that queried the dry baseline.
    if (_layoutCacheStorage->clear() && getParent()) {
        markParentNeedsLayout();
        return;
    }
    RenderObject::markNeedsLayout();
}

void RenderBox::performResize() {
    // default behavior for subclasses that have sizedByParent = true
    setSize(computeDryLayout(*constraints()));
    assert(getSize().isFinite());
}

void RenderBox::performLayout() {
    // [TODO]: debug info and throw exception
    // assert(!sizedByParent);
    // throw FlutterError("RenderBox did not implement performLayout().");
}

bool RenderBox::hitTest(BoxHitTestResult& result, const Offset& position) {
    assert(hasSize());
    // [TODO]: debug info and throw exception
    if (getSize().contains(position)) {
        if (hitTestChildren(result, position) || hitTestSelf(position)) {
            // [FIXME]: HitTestEntry should be template class
            // BoxHitTestEntry entry = BoxHitTestEntry(std::make_shared<RenderBox>(*this), position);
            // result.add(entry);
            return true;
        }
    }
    return false;
}

bool RenderBox::hitTestSelf(const Offset& position) {
    return false;
}

bool RenderBox::hitTestChildren(BoxHitTestResult& result, const Offset& position) {
    return false;
}

void RenderBox::applyPaintTransform(RenderObject* child, Matrix4& transform) {
    assert(child);
    assert(child->getParent() == this);
    assert(child->parentData);
    assert(child->parentData->getParengDataKind() == ParentDataKind::BOX);
    BoxParentData* childParentData = static_cast<BoxParentData*>(child->parentData.get());
    assert(childParentData);
    transform.translate(childParentData->offset.dx(), childParentData->offset.dy());
}

Offset RenderBox::globalToLocal(const Offset& point, RenderObject* ancestor) {
    // We want to find point (p) that corresponds to a given point on the
    // screen (s), but that also physically resides on the local render plane,
    // so that it is useful for visually accurate gesture processing in the
    // local space. For that, we can't simply transform 2D screen point to
    // the 3D local space since the screen space lacks the depth component |z|,
    // and so there are many 3D points that correspond to the screen point.
    // We must first unproject the screen point onto the render plane to find
    // the true 3D point that corresponds to the screen point.
    // We do orthogonal unprojection after undoing perspective, in local space.
    // The render plane is specified by renderBox offset (o) and Z axis (n).
    // Unprojection is done by finding the intersection of the view vector (d)
    // with the local X-Y plane: (o-s).dot(n) == (p-s).dot(n), (p-s) == |z|*d.
    Matrix4 transform = getTransformTo(ancestor);
    double det = transform.invert();
    if (det == 0.0) {
        return Offset::zero;
    }
    Vector3 n(0.0, 0.0, 1.0);
    Vector3 i = transform.perspectiveTransform(Vector3(0.0, 0.0, 0.0));
    Vector3 d = transform.perspectiveTransform(Vector3(0.0, 0.0, 1.0)) - i;
    Vector3 s = transform.perspectiveTransform(Vector3(point.dx(), point.dy(), 0.0));
    Vector3 p = s - d * (n.dot(s) / n.dot(d));
    return Offset(p.x, p.y);
}

Offset RenderBox::localToGlobal(const Offset& point, RenderObject* ancestor) {
    return MatrixUtils::transformPoint(getTransformTo(ancestor), point);
}

Rect RenderBox::getPaintBounds() const {
    return Offset::zero & getSize();
}

void RenderBox::handleEvent(std::shared_ptr<PointerEvent> event, const HitTestEntry& entry) {
    RenderObject::handleEvent(event, entry);
}

bool RenderBox::debugHandleEvent(PointerEvent& event, HitTestEntry& entry) {
    // [TODO]: debug logic
    // assert([this, &event]() {
    //     if (debugPaintPointersEnabled) {
    //         if (event.type == PointerEventType::kPointerDown) {
    //             _debugActivePointers++;
    //         } else if (event.type == PointerEventType::kPointerUp || event.type == PointerEventType::kPointerCancel) {
    //             _debugActivePointers--;
    //         }
    //         markNeedsPaint();
    //     }
    //     return true;
    // }());
    return true;
}

void RenderBox::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
    // [TODO] debugFillProperties
    // RenderObject::debugFillProperties(properties);
    // properties.add(DiagnosticsProperty<Size>('size', _size, missingIfNull: true));
  }

bool BoxHitTestResult::addWithPaintTransform(
    const std::shared_ptr<Matrix4> transform,
    const Offset& position,
    const BoxHitTest& hitTest
) {
    std::shared_ptr<Matrix4> invertedTransform = nullptr;
    if (transform != nullptr) {
        // [TODO]: tryInvert
        // invertedTransform = Matrix4::tryInvert(PointerEvent::removePerspectiveTransform(transform));
        // if (invertedTransform == nullptr) {
        //     // Objects are not visible on screen and cannot be hit-tested.
        //     return false;
        // }
    }
    return addWithRawTransform(invertedTransform, position, hitTest);
}

bool BoxHitTestResult::addWithPaintOffset(
    const std::shared_ptr<Offset> offset,
    const Offset& position,
    const BoxHitTest& hitTest
) {
    const Offset transformedPosition = (offset == nullptr) ? position : Offset(position.dx() - offset->dx(), position.dy() - offset->dy());
    if (offset != nullptr) {
        Offset paintOffset(-offset->dx(), -offset->dy());
        pushOffset(paintOffset);
    }
    bool isHit = hitTest(*this, transformedPosition);
    if (offset != nullptr) {
        popTransform();
    }
    return isHit;
}

bool BoxHitTestResult::addWithRawTransform(
    const std::shared_ptr<Matrix4> transform,
    const Offset& position,
    const BoxHitTest& hitTest
) {
    const Offset transformedPosition = (transform == nullptr) ? position : MatrixUtils::transformPoint(*transform, position);
    if (transform != nullptr) {
        pushTransform(*transform);
    }
    bool isHit = hitTest(*this, transformedPosition);
    if (transform != nullptr) {
        popTransform();
    }
    return isHit;
}

bool BoxHitTestResult::addWithOutOfBandPosition(
    const std::shared_ptr<Offset> paintOffset,
    const std::shared_ptr<Matrix4> paintTransform,
    const std::shared_ptr<Matrix4> rawTransform,
    const BoxHitTestWithOutOfBandPosition& hitTest
) {
    assert(
        (paintOffset == nullptr && paintTransform == nullptr && rawTransform != nullptr) ||
        (paintOffset == nullptr && paintTransform != nullptr && rawTransform == nullptr) ||
        (paintOffset != nullptr && paintTransform == nullptr && rawTransform == nullptr)
    );
    if (paintOffset != nullptr) {
        pushOffset(*paintOffset);
    } else if (rawTransform != nullptr) {
        pushTransform(*rawTransform);
    } else {
        // [TODO]: tryInvert
        // assert(paintTransform != nullptr);
        // std::shared_ptr<Matrix4> invertedTransform = Matrix4::tryInvert(PointerEvent::removePerspectiveTransform(paintTransform));
        // assert(invertedTransform != nullptr, "paintTransform must be invertible.");
        // pushTransform(invertedTransform);
    }
    bool isHit = hitTest(*this);
    popTransform();
    return isHit;
}

std::string BoxHitTestEntry::toString() const {
    return localPosition->toString();
}

const BaselineOffset BaselineOffset::noBaseline = BaselineOffset(std::nullopt);

BaselineOffset BaselineOffset::operator+(double offset) const {
    if (!offset_.has_value()) {
        return *this;
    }
    return BaselineOffset(offset_.value() + offset);
}

BaselineOffset BaselineOffset::minOf(const BaselineOffset& other) const {
    if (!offset_.has_value()) {
        return other;
    }
    if (!other.offset_.has_value()) {
        return *this;
    }
    return offset_.value() >= other.offset_.value() ? other : *this;
}


Size _DryLayout::memoize(_LayoutCacheStorage& cacheStorage, const BoxConstraints& input, const std::function<Size(const BoxConstraints&)>& computer) {
    if (!cacheStorage._cachedDryLayoutSizes) {
        cacheStorage._cachedDryLayoutSizes = std::make_unique<std::map<BoxConstraints, Size>>();
    }
    auto& cache = *cacheStorage._cachedDryLayoutSizes;
    auto it = cache.find(input);
    if (it != cache.end()) {
        return it->second;
    }
    Size result = computer(input);
    cache[input] = result;
    return result;
}

std::map<std::string, std::string> _DryLayout::debugFillTimelineArguments(const std::map<std::string, std::string>& timelineArguments, const BoxConstraints& input) {
    std::map<std::string, std::string> result = timelineArguments;
    result["getDryLayout constraints"] = input.toString();
    return result;
}

// [TODO] runtimeType is not available
std::string _DryLayout::eventLabel(const RenderBox& renderBox) {
    // return std::string(renderBox->runtimeType()) + ".getDryLayout";
    return "";
}

BaselineOffset _Baseline::memoize(
    _LayoutCacheStorage& cacheStorage,
    const std::pair<BoxConstraints, TextBaseline>& input,
    const std::function<BaselineOffset(const std::pair<BoxConstraints, TextBaseline>&)>& computer) {

    std::map<BoxConstraints, BaselineOffset>* cache = nullptr;
    switch (input.second) {
        case TextBaseline::ALPHABETIC:
            if (!cacheStorage._cachedAlphabeticBaseline) {
                cacheStorage._cachedAlphabeticBaseline = std::make_unique<std::map<BoxConstraints, BaselineOffset>>();
            }
            cache = cacheStorage._cachedAlphabeticBaseline.get();
            break;
        case TextBaseline::IDEOGRAPHIC:
            if (!cacheStorage._cachedIdeoBaseline) {
                cacheStorage._cachedIdeoBaseline = std::make_unique<std::map<BoxConstraints, BaselineOffset>>();
            }
            cache = cacheStorage._cachedIdeoBaseline.get();
            break;
    }
    auto it = cache->find(input.first);
    if (it != cache->end()) {
        return it->second;
    }
    BaselineOffset result = computer(input);
    cache->emplace(std::make_pair(input.first, result));
    return result;
}

std::map<std::string, std::string> _Baseline::debugFillTimelineArguments(
    const std::map<std::string, std::string>& timelineArguments, 
    const std::pair<BoxConstraints, TextBaseline>& input) {

    std::map<std::string, std::string> result = timelineArguments;
    result["baseline type"] = std::to_string(static_cast<int>(input.second));
    result["constraints"] = input.first.toString();
    return result;
}

// [TODO] runtimeType is not available
std::string _Baseline::eventLabel(const RenderBox& renderBox) {
    // return std::string(renderBox->runtimeType()) + ".getDryBaseline";
    return "";
}

double _IntrinsicDimension::memoize(_LayoutCacheStorage& cacheStorage,
    const double& input, const std::function<double(const double&)>& computer) {

    if (!cacheStorage._cachedIntrinsicDimensions) {
        cacheStorage._cachedIntrinsicDimensions = std::make_unique<std::map<std::pair<_IntrinsicDimension, double>, double>>();
    }
    auto& cache = *cacheStorage._cachedIntrinsicDimensions;
    std::pair<_IntrinsicDimension, double> key = std::make_pair(_IntrinsicDimension(_dimension), input);
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    double result = computer(input);
    cache[key] = result;
    return result;
}

std::map<std::string, std::string> _IntrinsicDimension::debugFillTimelineArguments(
    const std::map<std::string, std::string>& timelineArguments,
    const double& input) {
    std::map<std::string, std::string> result = timelineArguments;
    result["intrinsics dimension"] = std::to_string(static_cast<int>(_dimension));
    result["intrinsics argument"] = std::to_string(input);
    return result;
}

// [TODO] runtimeType is not available
std::string _IntrinsicDimension::eventLabel(const RenderBox& renderBox) {
    // return std::string(renderBox->runtimeType()) + " intrinsics";
    return "";
}

bool _LayoutCacheStorage::clear() {
    bool hasCache = (_cachedDryLayoutSizes && !_cachedDryLayoutSizes->empty())
                 || (_cachedIntrinsicDimensions && !_cachedIntrinsicDimensions->empty())
                 || (_cachedAlphabeticBaseline && !_cachedAlphabeticBaseline->empty())
                 || (_cachedIdeoBaseline && !_cachedIdeoBaseline->empty());

    if (hasCache) {
        if (_cachedDryLayoutSizes) {
            _cachedDryLayoutSizes->clear();
        }
        if (_cachedIntrinsicDimensions) {
            _cachedIntrinsicDimensions->clear();
        }
        if (_cachedAlphabeticBaseline) {
            _cachedAlphabeticBaseline->clear();
        }
        if (_cachedIdeoBaseline) {
            _cachedIdeoBaseline->clear();
        }
    }

    return hasCache;
}

// Returns the baseline of the first child with a baseline.
//
// Useful when the children are displayed vertically in the same order they
// appear in the child list.
template <typename ChildType, typename ParentDataType>
std::optional<double> RenderBoxContainerDefaultsMixin<ChildType, ParentDataType>::defaultComputeDistanceToFirstActualBaseline(TextBaseline baseline) {
    assert(!this->debugNeedsLayout());
    auto child = this->firstChild();
    while (child) {
        auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData());
        auto result = child->getDistanceToActualBaseline(baseline);
        if (result.has_value()) {
            return result.value() + childParentData->offset.dy;
        }
        child = childParentData->nextSibling();
    }
    return std::nullopt;
}

// Returns the minimum baseline value among every child.
//
// Useful when the vertical position of the children isn't determined by the
// order in the child list.
template <typename ChildType, typename ParentDataType>
std::optional<double> RenderBoxContainerDefaultsMixin<ChildType, ParentDataType>::defaultComputeDistanceToHighestActualBaseline(TextBaseline baseline) {
    assert(!this->debugNeedsLayout());
    BaselineOffset minBaseline = BaselineOffset::noBaseline;
    auto child = this->firstChild();
    while (child) {
        auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData());
        BaselineOffset candidate = BaselineOffset(child->getDistanceToActualBaseline(baseline)) + childParentData->offset.dy;
        minBaseline = minBaseline.minOf(candidate);
        child = childParentData->nextSibling();
    }
    return minBaseline.offset_;
}

// Performs a hit test on each child by walking the child list backwards.
//
// Stops walking once after the first child reports that it contains the
// given point. Returns whether any children contain the given point.
//
// See also:
//
//  * [defaultPaint], which paints the children appropriate for this
//    hit-testing strategy.
template <typename ChildType, typename ParentDataType>
bool RenderBoxContainerDefaultsMixin<ChildType, ParentDataType>::defaultHitTestChildren(BoxHitTestResult& result, const Offset& position) {
    auto child = this->lastChild();
    while (child) {
        auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData());
        bool isHit = result.addWithPaintOffset(
            childParentData->offset,
            position,
            [&child, &position](BoxHitTestResult& result, const Offset& transformed) {
                assert(transformed == position - childParentData->offset);
                return child->hitTest(result, transformed);
            }
        );
        if (isHit) {
            return true;
        }
        child = childParentData->previousSibling();
    }
    return false;
}

// Paints each child by walking the child list forwards.
//
// See also:
//
//  * [defaultHitTestChildren], which implements hit-testing of the children
//    in a manner appropriate for this painting strategy.
template <typename ChildType, typename ParentDataType>
void RenderBoxContainerDefaultsMixin<ChildType, ParentDataType>::defaultPaint(PaintingContext& context, const Offset& offset) {
    auto child = this->firstChild();
    while (child) {
        auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData());
        context.paintChild(child, childParentData->offset + offset);
        child = childParentData->nextSibling();
    }
}

// Returns a list containing the children of this render object.
//
// This function is useful when you need random-access to the children of
// this render object. If you're accessing the children in order, consider
// walking the child list directly.
template <typename ChildType, typename ParentDataType>
std::vector<std::shared_ptr<ChildType>> RenderBoxContainerDefaultsMixin<ChildType, ParentDataType>::getChildrenAsList() {
    std::vector<std::shared_ptr<ChildType>> result;
    auto child = this->firstChild();
    while (child) {
        auto childParentData = std::static_pointer_cast<ParentDataType>(child->parentData());
        result.push_back(child);
        child = childParentData->nextSibling();
    }
    return result;
}
}
