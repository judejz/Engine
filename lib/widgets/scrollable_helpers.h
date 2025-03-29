#ifndef FLUTTER_LIB_WIDGETS_SCROLLABLE_HELPERS_H
#define FLUTTER_LIB_WIDGETS_SCROLLABLE_HELPERS_H

#include "flutter/lib/widgets/scroll_metrics.h"

namespace keels {
class ScrollIncrementDetails;
/// A typedef for a function that can calculate the offset for a type of scroll
/// increment given a [ScrollIncrementDetails].
///
/// This function is used as the type for [Scrollable.incrementCalculator],
/// which is called from a [ScrollAction].
using ScrollIncrementCalculator = std::function<double(ScrollIncrementDetails details)>;

/// Describes the type of scroll increment that will be performed by a
/// [ScrollAction] on a [Scrollable].
///
/// This is used to configure a [ScrollIncrementDetails] object to pass to a
/// [ScrollIncrementCalculator] function on a [Scrollable].
///
/// {@template flutter.widgets.ScrollIncrementType.intent}
/// This indicates the *intent* of the scroll, not necessarily the size. Not all
/// scrollable areas will have the concept of a "line" or "page", but they can
/// respond to the different standard key bindings that cause scrolling, which
/// are bound to keys that people use to indicate a "line" scroll (e.g.
/// control-arrowDown keys) or a "page" scroll (e.g. pageDown key). It is
/// recommended that at least the relative magnitudes of the scrolls match
/// expectations.
/// {@endtemplate}
enum class ScrollIncrementType {
    /// Indicates that the [ScrollIncrementCalculator] should return the scroll
    /// distance it should move when the user requests to scroll by a "line".
    ///
    /// The distance a "line" scrolls refers to what should happen when the key
    /// binding for "scroll down/up by a line" is triggered. It's up to the
    /// [ScrollIncrementCalculator] function to decide what that means for a
    /// particular scrollable.
    LINE,
  
    /// Indicates that the [ScrollIncrementCalculator] should return the scroll
    /// distance it should move when the user requests to scroll by a "page".
    ///
    /// The distance a "page" scrolls refers to what should happen when the key
    /// binding for "scroll down/up by a page" is triggered. It's up to the
    /// [ScrollIncrementCalculator] function to decide what that means for a
    /// particular scrollable.
    PAGE,
};

/// A details object that describes the type of scroll increment being requested
/// of a [ScrollIncrementCalculator] function, as well as the current metrics
/// for the scrollable.
class ScrollIncrementDetails {
public:
    /// A const constructor for a [ScrollIncrementDetails].
    ScrollIncrementDetails(
        ScrollIncrementType type,
        const std::shared_ptr<ScrollMetrics>& metrics
    ): type(type), metrics(metrics) {}
  
    /// The type of scroll this is (e.g. line, page, etc.).
    ///
    /// {@macro flutter.widgets.ScrollIncrementType.intent}
    ScrollIncrementType type;
  
    /// The current metrics of the scrollable that is being scrolled.
    std::shared_ptr<ScrollMetrics> metrics;
};
} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLLABLE_HELPERS_H