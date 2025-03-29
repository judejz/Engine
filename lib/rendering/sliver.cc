#include <memory>
#include <map>
#include <algorithm>
#include "sliver.h"

namespace keels {

AxisDirection applyGrowthDirectionToAxisDirection(AxisDirection axisDirection, GrowthDirection growthDirection)
{
    switch (growthDirection) {
        case GrowthDirection::FORWARD:
            return axisDirection;
        case GrowthDirection::REVERSE:
            return flipAxisDirection(axisDirection);
        default:
            return axisDirection;
    }
}

ScrollDirection applyGrowthDirectionToScrollDirection(ScrollDirection scrollDirection, GrowthDirection growthDirection)
{
    switch (growthDirection) {
        case GrowthDirection::FORWARD:
            return scrollDirection;
        case GrowthDirection::REVERSE:
            return flipScrollDirection(scrollDirection);
        default:
            return scrollDirection;
    }
}

SliverConstraints::SliverConstraints(AxisDirection axisDirection,
                                     GrowthDirection growthDirection,
                                     ScrollDirection userScrollDirection,
                                     double scrollOffset,
                                     double precedingScrollExtent,
                                     double overlap,
                                     double remainingPaintExtent,
                                     double crossAxisExtent,
                                     AxisDirection crossAxisDirection,
                                     double viewportMainAxisExtent,
                                     double remainingCacheExtent,
                                     double cacheOrigin)
    : axisDirection(axisDirection),
      growthDirection(growthDirection),
      userScrollDirection(userScrollDirection),
      scrollOffset(scrollOffset),
      precedingScrollExtent(precedingScrollExtent),
      overlap(overlap),
      remainingPaintExtent(remainingPaintExtent),
      crossAxisExtent(crossAxisExtent),
      crossAxisDirection(crossAxisDirection),
      viewportMainAxisExtent(viewportMainAxisExtent),
      remainingCacheExtent(remainingCacheExtent),
      cacheOrigin(cacheOrigin)
{
}

SliverConstraints SliverConstraints::copyWith(std::optional<AxisDirection> &axisDirection,
                                              std::optional<GrowthDirection> &growthDirection,
                                              std::optional<ScrollDirection> &userScrollDirection,
                                              std::optional<double> &scrollOffset,
                                              std::optional<double> &precedingScrollExtent,
                                              std::optional<double> &overlap,
                                              std::optional<double> &remainingPaintExtent,
                                              std::optional<double> &crossAxisExtent,
                                              std::optional<AxisDirection> &crossAxisDirection,
                                              std::optional<double> &viewportMainAxisExtent,
                                              std::optional<double> &remainingCacheExtent,
                                              std::optional<double> &cacheOrigin) const
{
    return SliverConstraints(
        axisDirection.value_or(this->axisDirection), growthDirection.value_or(this->growthDirection),
        userScrollDirection.value_or(this->userScrollDirection), scrollOffset.value_or(this->scrollOffset),
        precedingScrollExtent.value_or(this->precedingScrollExtent), overlap.value_or(this->overlap),
        remainingPaintExtent.value_or(this->remainingPaintExtent), crossAxisExtent.value_or(this->crossAxisExtent),
        crossAxisDirection.value_or(this->crossAxisDirection),
        viewportMainAxisExtent.value_or(this->viewportMainAxisExtent),
        remainingCacheExtent.value_or(this->remainingCacheExtent), cacheOrigin.value_or(this->cacheOrigin));
}

Axis SliverConstraints::getAxis() const
{
    return axisDirectionToAxis(axisDirection);
}

GrowthDirection SliverConstraints::getNormalizedGrowthDirection() const
{
    if (axisDirectionIsReversed(axisDirection)) {
        switch (growthDirection) {
            case GrowthDirection::FORWARD:
                return GrowthDirection::REVERSE;
            case GrowthDirection::REVERSE:
                return GrowthDirection::FORWARD;
        }
    }
    return growthDirection;
}

bool SliverConstraints::isNormalized() const
{
    return scrollOffset >= 0.0 && crossAxisExtent >= 0.0 &&
           (axisDirectionToAxis(axisDirection) != axisDirectionToAxis(crossAxisDirection)) &&
           viewportMainAxisExtent >= 0.0 && remainingPaintExtent >= 0.0;
}

BoxConstraints SliverConstraints::asBoxConstraints(double minExtent,
                                                   double maxExtent,
                                                   std::optional<double> crossAxisExtent) const
{
    const double effectiveCrossExtent = crossAxisExtent.value_or(this->crossAxisExtent);

    switch (getAxis()) {
        case Axis::HORIZONTAL:
            return BoxConstraints(
                /*minWidth=*/minExtent,
                /*maxWidth=*/maxExtent,
                /*minHeight=*/effectiveCrossExtent,
                /*maxHeight=*/effectiveCrossExtent);
        case Axis::VERTICAL:
            return BoxConstraints(
                /*minWidth=*/effectiveCrossExtent,
                /*maxWidth=*/effectiveCrossExtent,
                /*minHeight=*/minExtent,
                /*maxHeight=*/maxExtent);
    }
}

bool SliverConstraints::operator==(const SliverConstraints &other) const
{
    if (this == &other) {
        return true;
    }

    // [TODO]: debug do not support now
    // assert(other.debugAssertIsValid());

    return other.axisDirection == axisDirection && other.growthDirection == growthDirection &&
           other.userScrollDirection == userScrollDirection && other.scrollOffset == scrollOffset &&
           other.precedingScrollExtent == precedingScrollExtent && other.overlap == overlap &&
           other.remainingPaintExtent == remainingPaintExtent && other.crossAxisExtent == crossAxisExtent &&
           other.crossAxisDirection == crossAxisDirection && other.viewportMainAxisExtent == viewportMainAxisExtent &&
           other.remainingCacheExtent == remainingCacheExtent && other.cacheOrigin == cacheOrigin;
}

bool SliverConstraints::operator!=(const SliverConstraints &other) const
{
    return !(*this == other);
}

std::string SliverConstraints::toString() const
{
    // [TODO]
    // std::vector<std::string> properties;
    // properties.reserve(12);
    // properties.push_back(std::to_string(axisDirection));
    // properties.push_back(std::to_string(growthDirection));
    // properties.push_back(std::to_string(userScrollDirection));
    // properties.push_back("scrollOffset: " + formatDouble(scrollOffset));
    // properties.push_back("precedingScrollExtent: " + formatDouble(precedingScrollExtent));
    // properties.push_back("remainingPaintExtent: " + formatDouble(remainingPaintExtent));
    // if (overlap != 0.0) {
    //     properties.push_back("overlap: " + formatDouble(overlap));
    // }
    // properties.push_back("crossAxisExtent: " + formatDouble(crossAxisExtent));
    // properties.push_back("crossAxisDirection: " + std::to_string(crossAxisDirection));
    // properties.push_back("viewportMainAxisExtent: " + formatDouble(viewportMainAxisExtent));
    // properties.push_back("remainingCacheExtent: " + formatDouble(remainingCacheExtent));
    // properties.push_back("cacheOrigin: " + formatDouble(cacheOrigin));
    // return "SliverConstraints(" +
    //     std::accumulate(properties.begin(), properties.end(), std::string(),
    //         [](const std::string& a, const std::string& b) {
    //             return a + (a.empty() ? "" : ", ") + b;
    //         }) + ")";

    return "SliverConstraints";
}

SliverGeometry::SliverGeometry(std::optional<double> layoutExtent,
                               std::optional<double> hitTestExtent,
                               std::optional<bool> visible,
                               std::optional<double> cacheExtent,
                               double scrollExtent,
                               double paintExtent,
                               double paintOrigin,
                               double maxPaintExtent,
                               double maxScrollObstructionExtent,
                               double crossAxisExtent,
                               bool hasVisualOverflow,
                               std::optional<double> scrollOffsetCorrection)
    : layoutExtent_(layoutExtent.value_or(paintExtent)),
      hitTestExtent_(hitTestExtent.value_or(paintExtent)),
      visible_(visible.value_or(paintExtent > 0.0)),
      cacheExtent_(cacheExtent.value_or(paintExtent)),
      scrollExtent_(scrollExtent),
      paintExtent_(paintExtent),
      paintOrigin_(paintOrigin),
      maxPaintExtent_(maxPaintExtent),
      maxScrollObstructionExtent_(maxScrollObstructionExtent),
      crossAxisExtent_(crossAxisExtent),
      hasVisualOverflow_(hasVisualOverflow),
      scrollOffsetCorrection_(scrollOffsetCorrection)
{
    assert(!scrollOffsetCorrection.has_value() || scrollOffsetCorrection.value() != 0.0);
}

SliverGeometry SliverGeometry::copyWith(std::optional<double> scrollExtent,
                                        std::optional<double> paintExtent,
                                        std::optional<double> paintOrigin,
                                        std::optional<double> layoutExtent,
                                        std::optional<double> maxPaintExtent,
                                        std::optional<double> maxScrollObstructionExtent,
                                        std::optional<double> crossAxisExtent,
                                        std::optional<double> hitTestExtent,
                                        std::optional<bool> visible,
                                        std::optional<bool> hasVisualOverflow,
                                        std::optional<double> cacheExtent) const
{
    return SliverGeometry(layoutExtent.has_value() ? layoutExtent : std::optional(layoutExtent_),
                          hitTestExtent.has_value() ? hitTestExtent : std::optional(hitTestExtent_),
                          visible.has_value() ? visible : std::optional(visible_),
                          cacheExtent.has_value() ? cacheExtent : std::optional(cacheExtent_),
                          scrollExtent.value_or(scrollExtent_), paintExtent.value_or(paintExtent_),
                          paintOrigin.value_or(paintOrigin_), maxPaintExtent.value_or(maxPaintExtent_),
                          maxScrollObstructionExtent.value_or(maxScrollObstructionExtent_),
                          crossAxisExtent.value_or(crossAxisExtent_), hasVisualOverflow.value_or(hasVisualOverflow_));
}

std::shared_ptr<SliverGeometry> SliverGeometry::zero = std::make_shared<SliverGeometry>();

bool SliverHitTestResult::addWithAxisOffset(std::shared_ptr<Offset> &paintOffset,
                                            double mainAxisOffset,
                                            double crossAxisOffset,
                                            double mainAxisPosition,
                                            double crossAxisPosition,
                                            SliverHitTest hitTest)
{

    if (paintOffset != nullptr) {
        pushOffset(Offset{-paintOffset->dx(), -paintOffset->dy()});
    }

    const double transformedMain = mainAxisPosition - mainAxisOffset;
    const double transformedCross = crossAxisPosition - crossAxisOffset;
    bool isHit = hitTest(*this, transformedMain, transformedCross);

    if (paintOffset != nullptr) {
        popTransform();
    }

    return isHit;
}

std::shared_ptr<const Constraints> RenderSliver::constraints() const
{
    return RenderObject::constraints();
}

bool RenderSliver::hitTest(SliverHitTestResult &result, double mainAxisPosition, double crossAxisPosition)
{
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraints());
    if (mainAxisPosition >= 0.0 && mainAxisPosition < getGeometry()->hitTestExtent() &&
        crossAxisPosition >= 0.0 && crossAxisPosition < sliverConstraints->crossAxisExtent) {
        if (hitTestChildren(result, mainAxisPosition, crossAxisPosition) ||
            hitTestSelf(mainAxisPosition, crossAxisPosition)) {
            auto sliverHitTestEntry = std::make_shared<SliverHitTestEntry>(
                std::enable_shared_from_this<RenderObject>::shared_from_this(),
                mainAxisPosition,
                crossAxisPosition);
            result.add(*sliverHitTestEntry);
            return true;
        }
    }
    return false;
}

void RenderSliver::setGeometry(std::shared_ptr<SliverGeometry> &value)
{
    assert(!(getDebugDoingThisResize() && getDebugDoingThisLayout()));
    assert(sizedByParent() || !getDebugDoingThisResize());

    assert([&]() {
        if ((sizedByParent() && getDebugDoingThisResize()) || (!sizedByParent() && getDebugDoingThisLayout())) {
            return true;
        }
        // [TODO]
        return true;
        // [TODO]
        // assert(!getDebugDoingThisResize());
        // DiagnosticsNode? contract, violation, hint;
        // if (debugDoingThisLayout) {
        //     assert(sizedByParent);
        //     violation = ErrorDescription('It appears that the geometry setter was called from performLayout().');
        // } else {
        //     violation = ErrorDescription('The geometry setter was called from outside layout (neither performResize()
        //     nor performLayout() were being run for this object).'); if (owner != null && owner!.debugDoingLayout) {
        //     hint = ErrorDescription('Only the object itself can set its geometry. It is a contract violation for
        //     other objects to set it.');
        //     }
        // }
        // if (sizedByParent) {
        //     contract = ErrorDescription('Because this RenderSliver has sizedByParent set to true, it must set its
        //     geometry in performResize().');
        // } else {
        //     contract = ErrorDescription('Because this RenderSliver has sizedByParent set to false, it must set its
        //     geometry in performLayout().');
        // }

        // final List<DiagnosticsNode> information = <DiagnosticsNode>[
        //     ErrorSummary('RenderSliver geometry setter called incorrectly.'),
        //     violation,
        //     if (hint != null) hint,
        //     contract,
        //     describeForError('The RenderSliver in question is'),
        // ];
        // throw FlutterError.fromParts(information);
    }());

    geometry_ = value;
}

Rect RenderSliver::getSemanticBounds() const
{
    return getPaintBounds();
}

Rect RenderSliver::getPaintBounds() const
{
    assert(geometry_ && "Geometry must be set before accessing paintBounds");

    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraints());
    switch (sliverConstraints->getAxis()) {
        case Axis::HORIZONTAL:
            return Rect::fromLTWH(0.0, 0.0, geometry_->paintExtent(), sliverConstraints->crossAxisExtent);
        case Axis::VERTICAL:
            return Rect::fromLTWH(0.0, 0.0, sliverConstraints->crossAxisExtent, geometry_->paintExtent());
    }
}

double RenderSliver::calculatePaintOffset(const SliverConstraints &constraints, double from, double to)
{
    assert(from <= to);
    const double a = constraints.scrollOffset;
    const double b = constraints.scrollOffset + constraints.remainingPaintExtent;
    return clampDouble(clampDouble(to, a, b) - clampDouble(from, a, b), 0.0, constraints.remainingPaintExtent);
}

double RenderSliver::calculateCacheOffset(const SliverConstraints &constraints, double from, double to)
{
    assert(from <= to);
    const double a = constraints.scrollOffset + constraints.cacheOrigin;
    const double b = constraints.scrollOffset + constraints.remainingCacheExtent;
    return clampDouble(clampDouble(to, a, b) - clampDouble(from, a, b), 0.0, constraints.remainingCacheExtent);
}

Size RenderSliver::getAbsoluteSizeRelativeToOrigin() const
{
    assert(getGeometry() != nullptr);
    assert(!debugNeedsLayout());
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraints());
    const AxisDirection dir =
        applyGrowthDirectionToAxisDirection(sliverConstraints->axisDirection, sliverConstraints->growthDirection);

    switch (dir) {
        case AxisDirection::UP:
            return Size{sliverConstraints->crossAxisExtent, -getGeometry()->paintExtent()};
        case AxisDirection::DOWN:
            return Size{sliverConstraints->crossAxisExtent, getGeometry()->paintExtent()};
        case AxisDirection::LEFT:
            return Size{-getGeometry()->paintExtent(), sliverConstraints->crossAxisExtent};
        case AxisDirection::RIGHT:
            return Size{getGeometry()->paintExtent(), sliverConstraints->crossAxisExtent};
    }
}

Size RenderSliver::getAbsoluteSize() const
{
    assert(getGeometry() != nullptr);
    assert(!debugNeedsLayout());
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraints());
    switch (sliverConstraints->axisDirection) {
        case AxisDirection::UP:
        case AxisDirection::DOWN:
            return Size{sliverConstraints->crossAxisExtent, getGeometry()->paintExtent()};
        case AxisDirection::LEFT:
        case AxisDirection::RIGHT:
            return Size{getGeometry()->paintExtent(), sliverConstraints->crossAxisExtent};
    }
}

RenderSliverSingleBoxAdapter::RenderSliverSingleBoxAdapter(std::shared_ptr<RenderBox>& child) {
    this->setChild(child);
}

void RenderSliverSingleBoxAdapter::setupParentData(RenderObject& child) {
    if (!child.parentData || (child.parentData->getParentDataKind() != ParentDataKind::SLIVER_PHYSICAL)) {
        child.parentData = std::make_shared<SliverPhysicalParentData>();
    }
}

void RenderSliverSingleBoxAdapter::setChildParentData(RenderObject& child, 
                                                      const SliverConstraints& constraints,
                                                      const SliverGeometry& geometry) {
    auto childParentData = std::static_pointer_cast<SliverPhysicalParentData>(child.parentData);
    
    const AxisDirection resolvedDirection = applyGrowthDirectionToAxisDirection(
        constraints.axisDirection, constraints.growthDirection);
    
    switch (resolvedDirection) {
        case AxisDirection::UP:
            childParentData->paintOffset = Offset(
                0.0,
                geometry.paintExtent() + constraints.scrollOffset - geometry.scrollExtent());
            break;
        case AxisDirection::LEFT:
            childParentData->paintOffset = Offset(
                geometry.paintExtent() + constraints.scrollOffset - geometry.scrollExtent(),
                0.0);
            break;
        case AxisDirection::RIGHT:
            childParentData->paintOffset = Offset(
                -constraints.scrollOffset,
                0.0);
            break;
        case AxisDirection::DOWN:
            childParentData->paintOffset = Offset(
                0.0,
                -constraints.scrollOffset);
            break;
    }
}

bool RenderSliverSingleBoxAdapter::hitTestChildren(SliverHitTestResult& result, double mainAxisPosition, double crossAxisPosition) {
    assert(getGeometry() != nullptr && getGeometry()->hitTestExtent() > 0.0);
    if (getChild() != nullptr) {
        auto wrapResult = BoxHitTestResult::wrap(result);
        return this->hitTestBoxChild(wrapResult, *getChild(), mainAxisPosition, crossAxisPosition);
    }
    return false;
}

double RenderSliverSingleBoxAdapter::childMainAxisPosition(const std::shared_ptr<RenderObject>& child) {
    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraints());
    return -sliverConstraints->scrollOffset;
}

void RenderSliverSingleBoxAdapter::applyPaintTransform(const RenderObject& child, Matrix4& transform) {
    assert(child == *(this->getChild()));
    auto childParentData = std::static_pointer_cast<SliverPhysicalParentData>(child.parentData);
    childParentData->applyPaintTransform(transform);
}

void RenderSliverSingleBoxAdapter::paint(PaintingContext& context, const Offset& offset) {
    if (getChild() != nullptr && getGeometry() != nullptr && getGeometry()->visible()) {
        auto childParentData = std::static_pointer_cast<SliverPhysicalParentData>(getChild()->parentData);
        context.paintChild(*getChild(), offset + childParentData->paintOffset);
    }
}

RenderSliverToBoxAdapter::RenderSliverToBoxAdapter(std::shared_ptr<RenderBox>& child)
    : RenderSliverSingleBoxAdapter(child) {}

void RenderSliverToBoxAdapter::performLayout() {
    if (!getChild()) {
        setGeometry(SliverGeometry::zero);
        return;
    }

    auto constraintsPtr = this->constraints();

    std::shared_ptr<const SliverConstraints> sliverConstraints =
        std::static_pointer_cast<const SliverConstraints>(constraintsPtr);

    auto boxConstraints = std::make_shared<const BoxConstraints>(sliverConstraints->asBoxConstraints());
    getChild()->layout(boxConstraints, true);

    const double childExtent = (sliverConstraints->getAxis() == Axis::HORIZONTAL) ?
        getChild()->getSize().width() : getChild()->getSize().height();

    const double paintedChildSize = calculatePaintOffset(*sliverConstraints, 0.0, childExtent);
    const double cacheExtent = calculateCacheOffset(*sliverConstraints, 0.0, childExtent);

    assert(std::isfinite(paintedChildSize));
    assert(paintedChildSize >= 0.0);

    SliverGeometry geometry(
        std::nullopt,
        paintedChildSize,
        std::nullopt,
        cacheExtent,
        childExtent,
        paintedChildSize,
        childExtent,
        0.0,
        0.0,
        childExtent > sliverConstraints->remainingPaintExtent || sliverConstraints->scrollOffset > 0.0);
    
    auto geometryPtr = std::make_shared<SliverGeometry>(geometry);
    setGeometry(geometryPtr);
    setChildParentData(*getChild(), *sliverConstraints, geometry);
}

std::string SliverLogicalParentData::toString() const {
    std::string str = "layoutOffset=";
    if (!layoutOffset.has_value()) {
        str += "None";
    } else {
        str += std::to_string(layoutOffset.value());
    }
    return str;
}

std::string SliverPhysicalParentData::toString() const {
    std::string str = "paintOffset=" + std::to_string(paintOffset.dx()) + ", " + std::to_string(paintOffset.dy());
    return str;
}

} // namespace keels