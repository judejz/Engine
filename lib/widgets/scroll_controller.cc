#include "flutter/lib/widgets/scroll_controller.h"

namespace keels {
/// The initial value to use for [offset].
double ScrollController::getInitialScrollOffset() const {
    return initialScrollOffset_;
}

bool ScrollController::getKeepScrollOffset() const {
    return keepScrollOffset_;
}

/// The currently attached positions.
///
/// This should not be mutated directly. [ScrollPosition] objects can be added
/// and removed using [attach] and [detach].
const std::vector<std::shared_ptr<ScrollPosition>>& ScrollController::getPositions() const {
    return positions_;
}

/// Whether any [ScrollPosition] objects have attached themselves to the
/// [ScrollController] using the [attach] method.
///
/// If this is false, then members that interact with the [ScrollPosition],
/// such as [position], [offset], [animateTo], and [jumpTo], must not be called.
bool ScrollController::hasClients() const {
    return !positions_.empty();
}

/// Returns the attached [ScrollPosition], from which the actual scroll offset
/// of the [ScrollView] can be obtained.
///
/// Calling this is only valid when only a single position is attached.
const std::shared_ptr<ScrollPosition>& ScrollController::getPosition() const {
    assert((positions_.size() == 1) && "ScrollController attached to multiple scroll views.");
    return positions_.front();
}

/// The current scroll offset of the scrollable widget.
///
/// Requires the controller to be controlling exactly one scrollable widget.
double ScrollController::getOffset() const {
    return getPosition()->getPixels();
}

/// Animates the position from its current value to the given value.
std::future<void> ScrollController::animateTo(double offset, const Duration& duration, const Curve& curve) {
    assert(!positions_.empty() && "ScrollController not attached to any scroll views.");

    std::vector<std::future<void>> futures;
    for (auto& position : positions_) {
        futures.push_back(position->animateTo(offset, duration, curve));
    }
    return std::async(std::launch::async, [futures = std::move(futures)]() {
        for (auto& future : futures) {
            future.wait(); // Wait for all animations to complete
        }
    });
}

/// Jumps the scroll position from its current value to the given value,
/// without animation, and without checking if the new value is in range.
void ScrollController::jumpTo(double value) {
    assert(!positions_.empty() && "ScrollController not attached to any scroll views.");

    for (auto& position : positions_) {
        position->jumpTo(value);
    }
}

/// Register the given position with this controller.
void ScrollController::attach(const std::shared_ptr<ScrollPosition>& position) {
    assert(!isContainsPosition(position) && "Position already attached.");
    positions_.push_back(position);
    // [TODO]
    // position.addListener([this]() { notifyListeners(); });
}

/// Unregister the given position with this controller.
void ScrollController::detach(const std::shared_ptr<ScrollPosition>& position) {
    assert(isContainsPosition(position) && "Position not attached.");
    // [TODO]
    // position.removeListener([this]() { notifyListeners(); });
    positions_.erase(std::remove(positions_.begin(), positions_.end(), position), positions_.end());
}

void ScrollController::dispose() {
    for (auto& position : positions_) {
    // [TODO]
    // position.removeListener([this]() { notifyListeners(); });
    }
    ChangeNotifier::dispose();
}

// Creates a [ScrollPosition] for use by a [Scrollable] widget.
std::shared_ptr<ScrollPosition> ScrollController::createScrollPosition(
    const std::shared_ptr<ScrollPhysics>& physics,
    const std::shared_ptr<ScrollContext>& context,
    const std::shared_ptr<ScrollPosition>& oldPosition) {
    return std::make_shared<ScrollPositionWithSingleContext>(
        physics,
        context,
        initialScrollOffset_,
        keepScrollOffset_,
        oldPosition,
        debugLabel_
    );
}

std::string ScrollController::toString() const {
    std::vector<std::string> description;
    debugFillDescription(description);
    // return '${describeIdentity(this)}(${description.join(", ")})';
    std::string result = "ScrollController:: (";
    for (size_t i = 0; i < description.size(); ++i) {
        result += description[i];
        if (i < description.size() - 1) {
            result += ", ";
        }
    }
    result += ")";
    return result;
}

void ScrollController::debugFillDescription(std::vector<std::string>& description) const {
    if (debugLabel_ != " ") {
       description.push_back(debugLabel_);
    }
    if (initialScrollOffset_ != 0.0) {
        // 'initialScrollOffset: ${initialScrollOffset.toStringAsFixed(1)}, '
        std::string str = "initialScrollOffset: " + toStringAsFixed(initialScrollOffset_, 1);
        description.push_back(str);
    }
    if (positions_.empty()) {
       description.push_back("no clients");
    } else if (positions_.size() == 1) {
        // Don't actually list the client itself, since its toString may refer to us.
        std::string str = "one client, offset " + toStringAsFixed(getOffset(), 1);
        description.push_back(str);
    } else {
        description.push_back(std::to_string(positions_.size()) + " clients");
    }
}

// Check if a certain position already exists in positions_
bool ScrollController::isContainsPosition(const std::shared_ptr<ScrollPosition>& position) const {
    if (!position) {
        return false;
    }
    auto it = std::find(positions_.begin(), positions_.end(), position);
    return it != positions_.end();
}

std::string ScrollController::toStringAsFixed(double number, int fractionDigits) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(fractionDigits) << number;
    return oss.str();
}

} // namespace keels