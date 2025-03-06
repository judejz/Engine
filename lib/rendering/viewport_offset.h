#ifndef VIEWPORT_OFFSET_H
#define VIEWPORT_OFFSET_H

#include <string>
#include <functional>
#include <cassert>
#include <cmath>
#include <type_traits>
#include <memory>
#include <stack>
#include <stdexcept>
#include "box.h"
#include "object.h"

namespace keels {

/// The direction of a scroll, relative to the positive scroll offset axis given
/// by an [AxisDirection] and a [GrowthDirection].
///
/// This is similar to [GrowthDirection], but contrasts in that it has a third
/// value, [idle], for the case where no scroll is occurring.
///
/// This is used by [RenderSliverFloatingPersistentHeader] to only expand when
/// the user is scrolling in the same direction as the detected scroll offset
/// change.
///
/// {@template flutter.rendering.ScrollDirection.sample}
/// {@tool dartpad}
/// This sample shows a [CustomScrollView], with [Radio] buttons in the
/// [AppBar.bottom] that change the [AxisDirection] to illustrate different
/// configurations. With a [NotificationListener] to listen to
/// [UserScrollNotification]s, which occur when the [ScrollDirection] changes
/// or stops.
///
/// ** See code in examples/api/lib/rendering/scroll_direction/scroll_direction.0.dart **
/// {@end-tool}
/// {@endtemplate}
///
/// See also:
///
///  * [AxisDirection], which is a directional version of this enum (with values
///    like left and right, rather than just horizontal).
///  * [GrowthDirection], the direction in which slivers and their content are
///    ordered, relative to the scroll offset axis as specified by
///    [AxisDirection].
///  * [UserScrollNotification], which will notify listeners when the
///    [ScrollDirection] changes.
enum class ScrollDirection {
    /// No scrolling is underway.
    IDLE,

    /// Scrolling is happening in the negative scroll offset direction.
    ///
    /// For example, for the [GrowthDirection.forward] part of a vertical
    /// [AxisDirection.down] list, which is the default directional configuration
    /// of all scroll views, this means the content is going down, exposing
    /// earlier content as it approaches the zero position.
    ///
    /// An anecdote for this most common case is 'forward is toward' the zero
    /// position.
    FORWARD,

    /// Scrolling is happening in the positive scroll offset direction.
    ///
    /// For example, for the [GrowthDirection.forward] part of a vertical
    /// [AxisDirection.down] list, which is the default directional configuration
    /// of all scroll views, this means the content is moving up, exposing
    /// lower content.
    ///
    /// An anecdote for this most common case is reversing, or backing away, from
    /// the zero position.
    REVERSE,
};

} // namespace keels
#endif // VIEWPORT_OFFSET_H