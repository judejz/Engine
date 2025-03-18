#include "flutter/lib/widgets/scroll_configuration.h"

namespace keels {
// [TODO] : depend on class BouncingScrollPhysics and class RangeMaintainingScrollPhysics
// const std::shared_ptr<ScrollPhysics> ScrollBehavior::_bouncingPhysics = std::make_shared<BouncingScrollPhysics>(
//     std::make_shared<RangeMaintainingScrollPhysics>()
// );

// [TODO] : depend on class BouncingScrollPhysics and class RangeMaintainingScrollPhysics and ScrollDecelerationRate
// const std::shared_ptr<ScrollPhysics> ScrollBehavior::_bouncingDesktopPhysics = std::make_shared<BouncingScrollPhysics>(
//     ScrollDecelerationRate::Fast,
//     std::make_shared<RangeMaintainingScrollPhysics>()
// );

// [TODO] : depend on class ClampingScrollPhysics and class RangeMaintainingScrollPhysics
// const std::shared_ptr<ScrollPhysics> ScrollBehavior::_clampingPhysics = std::make_shared<ClampingScrollPhysics>(
//     std::make_shared<RangeMaintainingScrollPhysics>()
// );

ScrollBehavior::ScrollBehavior() {}

std::shared_ptr<ScrollBehavior> ScrollBehavior::copyWith(
    const std::optional<bool> scrollbars,
    const std::optional<bool> overscroll,
    const std::set<PointerDeviceKind>& dragDevices,
    const std::optional<MultitouchDragStrategy>& multitouchDragStrategy,
    const std::set<LogicalKeyboardKey>& pointerAxisModifiers,
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::optional<TargetPlatform>& platform
) {
    return std::static_pointer_cast<ScrollBehavior>(std::make_shared<_WrappedScrollBehavior>(
        shared_from_this(),
        scrollbars.has_value() ? scrollbars.value() : true,
        overscroll.has_value() ? overscroll.value() : true,
        dragDevices,
        multitouchDragStrategy,
        pointerAxisModifiers,
        physics,
        platform
    ));
}

// [TODO] : depend on class BuildContext
// TargetPlatform ScrollBehavior::getPlatform(const BuildContext& context) {
//     return TargetPlatform::Unknown; // Placeholder for actual platform detection.
// }

const std::set<PointerDeviceKind>& ScrollBehavior::getDragDevices() {
    return _kTouchLikeDeviceTypes;
}

// [TODO] : depend on class BuildContext
// MultitouchDragStrategy ScrollBehavior::getMultitouchDragStrategy(const BuildContext& context) {
//     switch (getPlatform(context)) {
//         case TargetPlatform::MacOS:
//         case TargetPlatform::IOS:
//             return MultitouchDragStrategy::averageBoundaryPointers;
//         default:
//             return MultitouchDragStrategy::latestPointer;
//     }
// }

// [TODO] : depend on class LogicalKeyboardKey::shiftLeft LogicalKeyboardKey::shiftRight
std::set<LogicalKeyboardKey> ScrollBehavior::getPointerAxisModifiers() {
    // return { LogicalKeyboardKey::ShiftLeft, LogicalKeyboardKey::ShiftRight };
    return {};
}

// [TODO] : depend on class BuildContext
// std::shared_ptr<Widget> ScrollBehavior::buildScrollbar(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) {
//     switch (getPlatform(context)) {
//         case TargetPlatform::Linux:
//         case TargetPlatform::MacOS:
//         case TargetPlatform::Windows:
//             assert(details.controller != null);
//             return std::make_shared<RawScrollbar>(details.controller, child);
//         default:
//             return child;
//     }
// }

// [TODO] : depend on class BuildContext
// std::shared_ptr<Widget> ScrollBehavior::buildOverscrollIndicator(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) {
//     switch (getPlatform(context)) {
//         case TargetPlatform::Android:
//         case TargetPlatform::Fuchsia:
//             return std::make_shared<GlowingOverscrollIndicator>(details.direction, child);
//         default:
//             return child;
//     }
// }

// [TODO] : depend on class BuildContext
// GestureVelocityTrackerBuilder ScrollBehavior::velocityTrackerBuilder(const BuildContext& context) {
//     switch (getPlatform(context)) {
//         case TargetPlatform::IOS:
//             return [](PointerEvent event) { return std::make_shared<IOSScrollViewFlingVelocityTracker>(event.kind); };
//         case TargetPlatform::MacOS:
//             return [](PointerEvent event) { return std::make_shared<MacOSScrollViewFlingVelocityTracker>(event.kind); };
//         default:
//             return [](PointerEvent event) { return std::make_shared<VelocityTracker>(event.kind); };
//     }
// }

// [TODO] : depend on class BuildContext
// std::shared_ptr<ScrollPhysics> ScrollBehavior::getScrollPhysics(const BuildContext& context) {
//     switch (getPlatform(context)) {
//         case TargetPlatform::IOS:
//             return _bouncingPhysics;
//         case TargetPlatform::MacOS:
//             return _bouncingDesktopPhysics;
//         default:
//             return _clampingPhysics;
//     }
// }

bool ScrollBehavior::shouldNotify(const std::shared_ptr<ScrollBehavior>& oldDelegate) {
    return false;
}

std::string ScrollBehavior::toString() const {
    return "ScrollBehavior";
}

std::string ScrollBehavior::getType() {
    return "ScrollBehavior";
}

_WrappedScrollBehavior::_WrappedScrollBehavior(
    const std::shared_ptr<ScrollBehavior>& delegate,
    bool scrollbars,
    bool overscroll,
    const std::set<PointerDeviceKind>& dragDevices,
    const std::optional<MultitouchDragStrategy>& multitouchDragStrategy,
    const std::set<LogicalKeyboardKey>& pointerAxisModifiers,
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::optional<TargetPlatform>& platform
) : delegate(std::move(delegate)),
    scrollbars(scrollbars),
    overscroll(overscroll),
    physics(std::move(physics)),
    platform(platform),
    multitouchDragStrategy(multitouchDragStrategy)
{
    _dragDevices = dragDevices;
    _pointerAxisModifiers = pointerAxisModifiers;
}

const std::set<PointerDeviceKind>& _WrappedScrollBehavior::getDragDevices() {
    return _dragDevices.empty() ? delegate->getDragDevices() : _dragDevices;
}

std::set<LogicalKeyboardKey> _WrappedScrollBehavior::getPointerAxisModifiers() {
    return _pointerAxisModifiers.empty() ? delegate->getPointerAxisModifiers() : _pointerAxisModifiers;
}

// [TODO] : depend on class BuildContext
// MultitouchDragStrategy _WrappedScrollBehavior::getMultitouchDragStrategy(const BuildContext& context) {
//     return multitouchDragStrategy == MultitouchDragStrategy::LatestPointer
//         ? delegate->getMultitouchDragStrategy(context)
//         : multitouchDragStrategy;
// }

// [TODO] : depend on class BuildContext
// std::shared_ptr<Widget> _WrappedScrollBehavior::buildOverscrollIndicator(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) {
//     return overscroll ? delegate->buildOverscrollIndicator(context, child, details) : child;
// }

// [TODO] : depend on class BuildContext
// std::shared_ptr<Widget> _WrappedScrollBehavior::buildScrollbar(const BuildContext& context, std::shared_ptr<Widget> child, const ScrollableDetails& details) {
//     return scrollbars ? delegate->buildScrollbar(context, child, details) : child;
// }

std::shared_ptr<ScrollBehavior> _WrappedScrollBehavior::copyWith(
    const std::optional<bool> scrollbars,
    const std::optional<bool> overscroll,
    const std::set<PointerDeviceKind>& dragDevices,
    const std::optional<MultitouchDragStrategy>& multitouchDragStrategy,
    const std::set<LogicalKeyboardKey>& pointerAxisModifiers,
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::optional<TargetPlatform>& platform
) {
    return delegate->copyWith(
        scrollbars.value_or(this->scrollbars),
        overscroll.value_or(this->overscroll),
        dragDevices.empty() ? this->getDragDevices() : dragDevices,
        multitouchDragStrategy.has_value() ? multitouchDragStrategy : this->multitouchDragStrategy,
        pointerAxisModifiers.empty() ? this->getPointerAxisModifiers() : pointerAxisModifiers,
        physics ? physics : this->physics,
        platform.has_value() ? platform : this->platform
    );
}

// [TODO] : depend on class BuildContext
// TargetPlatform _WrappedScrollBehavior::getPlatform(const BuildContext& context) {
//     return platform == TargetPlatform::Unknown ? delegate->getPlatform(context) : platform;
// }

// [TODO] : depend on class BuildContext
// std::shared_ptr<ScrollPhysics> _WrappedScrollBehavior::getScrollPhysics(const BuildContext& context) {
//     return physics ? physics : delegate->getScrollPhysics(context);
// }

bool _WrappedScrollBehavior::shouldNotify(const std::shared_ptr<ScrollBehavior>& oldDelegate) {
    auto oldDelegateWSB = std::static_pointer_cast<_WrappedScrollBehavior>(oldDelegate);
    return oldDelegateWSB->delegate->getType() != delegate->getType()
        || oldDelegateWSB->scrollbars != scrollbars
        || oldDelegateWSB->overscroll != overscroll
        || oldDelegateWSB->getDragDevices() != getDragDevices()
        || oldDelegateWSB->multitouchDragStrategy != multitouchDragStrategy
        || oldDelegateWSB->getPointerAxisModifiers() != getPointerAxisModifiers()
        || oldDelegateWSB->physics != physics
        || oldDelegateWSB->platform != platform
        || delegate->shouldNotify(oldDelegateWSB->delegate);
}

// [TODO] : depend on class BuildContext
// GestureVelocityTrackerBuilder _WrappedScrollBehavior::velocityTrackerBuilder(const BuildContext& context) {
//     return delegate->velocityTrackerBuilder(context);
// }

std::string _WrappedScrollBehavior::toString() const{
    return "_WrappedScrollBehavior";
}

std::string _WrappedScrollBehavior::getType() {
    return "_WrappedScrollBehavior";
}
} // namespace keels