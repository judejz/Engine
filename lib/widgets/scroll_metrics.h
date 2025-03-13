#ifndef FLUTTER_LIB_WIDGETS_SCROLL_METRICS_H
#define FLUTTER_LIB_WIDGETS_SCROLL_METRICS_H

#include <cstdint>
#include <memory>
#include <vector>
#include "flutter/lib/painting/basic_types.h"

namespace keels {
class FixedScrollMetrics;
/// A description of a [Scrollable]'s contents, useful for modeling the state
/// of its viewport.
///
/// This class defines a current position, [pixels], and a range of values
/// considered "in bounds" for that position. The range has a minimum value at
/// [minScrollExtent] and a maximum value at [maxScrollExtent] (inclusive). The
/// viewport scrolls in the direction and axis described by [axisDirection]
/// and [axis].
///
/// The [outOfRange] getter will return true if [pixels] is outside this defined
/// range. The [atEdge] getter will return true if the [pixels] position equals
/// either the [minScrollExtent] or the [maxScrollExtent].
///
/// The dimensions of the viewport in the given [axis] are described by
/// [viewportDimension].
///
/// The above values are also exposed in terms of [extentBefore],
/// [extentInside], and [extentAfter], which may be more useful for use cases
/// such as scroll bars; for example, see [Scrollbar].
class ScrollMetrics {
public:
    virtual ~ScrollMetrics() = default;

    /// Creates a [ScrollMetrics] that has the same properties as this object.
    ///
    /// This is useful if this object is mutable, but you want to get a snapshot
    /// of the current state.
    ///
    /// The named arguments allow the values to be adjusted in the process. This
    /// is useful to examine hypothetical situations, for example "would applying
    /// this delta unmodified take the position [outOfRange]?".
    std::shared_ptr<FixedScrollMetrics> copyWith(
        const std::optional<double>& minScrollExtent = std::nullopt,
        const std::optional<double>& maxScrollExtent = std::nullopt,
        const double pixels = -1,
        const double viewportDimension = -1,
        const std::optional<AxisDirection>& axisDirection = std::nullopt,
        const std::optional<double>& devicePixelRatio = std::nullopt
    );

    /// The minimum in-range value for [pixels].
    virtual double getMinScrollExtent() const = 0;

    /// The maximum in-range value for [pixels].
    virtual double getMaxScrollExtent() const = 0;

    /// Whether the [minScrollExtent] and the [maxScrollExtent] properties are available.
    virtual bool hasContentDimensions() const = 0;

    /// The current scroll position, in logical pixels along the [axisDirection].
    virtual double getPixels() const = 0;

    /// Whether the [pixels] property is available.
    virtual bool hasPixels() const = 0;

    /// The extent of the viewport along the [axisDirection].
    virtual double getViewportDimension() const = 0;

    /// Whether the [viewportDimension] property is available.
    virtual bool hasViewportDimension() const = 0;

    /// The direction in which the scroll view scrolls.
    virtual AxisDirection getAxisDirection() const = 0;

    /// The axis in which the scroll view scrolls.
    Axis getAxis() const;

    /// Whether the [pixels] value is outside the [minScrollExtent] and
    /// [maxScrollExtent].
    bool getOutOfRange() const;

    /// Whether the [pixels] value is exactly at the [minScrollExtent] or the
    /// [maxScrollExtent].
    bool getAtEdge() const;

    /// The quantity of content conceptually "above" the viewport in the scrollable.
    /// This is the content above the content described by [extentInside].
    double getExtentBefore() const;

    /// The quantity of content conceptually "inside" the viewport in the
    /// scrollable (including empty space if the total amount of content is less
    /// than the [viewportDimension]).
    ///
    /// The value is typically the extent of the viewport ([viewportDimension])
    /// when [outOfRange] is false. It can be less when overscrolling.
    ///
    /// The value is always non-negative, and less than or equal to [viewportDimension].
    double getExtentInside() const;

    /// The quantity of content conceptually "below" the viewport in the scrollable.
    /// This is the content below the content described by [extentInside].
    double getExtentAfter() const;

    /// The total quantity of content available.
    ///
    /// This is the sum of [extentBefore], [extentInside], and [extentAfter], modulo
    /// any rounding errors.
    double getExtentTotal() const;

    /// The [FlutterView.devicePixelRatio] of the view that the [Scrollable]
    /// associated with this metrics object is drawn into.
    virtual double getDevicePixelRatio() const = 0;
};

/// An immutable snapshot of values associated with a [Scrollable] viewport.
///
/// For details, see [ScrollMetrics], which defines this object's interfaces.
class FixedScrollMetrics : public ScrollMetrics {
public:
    FixedScrollMetrics(
        const std::optional<double>& minScrollExtent,
        const std::optional<double>& maxScrollExtent,
        const double pixels,
        const double viewportDimension,
        AxisDirection axisDirection,
        double devicePixelRatio
    );

    double getMinScrollExtent() const override;
    double getMaxScrollExtent() const override;
    bool hasContentDimensions() const override;
    double getPixels() const override;
    bool hasPixels() const override;
    double getViewportDimension() const override;
    bool hasViewportDimension() const override;
    AxisDirection getAxisDirection() const override;
    double getDevicePixelRatio() const override;

    std::string toString() const;

private:
    std::optional<double> _minScrollExtent;
    std::optional<double> _maxScrollExtent;
    double _pixels = -1;
    double _viewportDimension = -1;
    AxisDirection _axisDirection;
    double _devicePixelRatio;
};

} // namespace keels
#endif // FLUTTER_LIB_WIDGETS_SCROLL_METRICS_H