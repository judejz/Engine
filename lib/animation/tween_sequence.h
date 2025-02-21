#ifndef FLUTTER_LIB_ANIMATION_TWEEN_SEQUENCE_H
#define FLUTTER_LIB_ANIMATION_TWEEN_SEQUENCE_H

#include <vector>
#include <stdexcept>
#include <memory>
#include <cassert>
#include "tween.h"

namespace keels {

template<typename T>
class TweenSequence;

/// A simple holder for one element of a [TweenSequence].
template<typename T>
class TweenSequenceItem {
public:
    TweenSequenceItem(std::shared_ptr<Animatable<T>> tween, double weight);

    std::shared_ptr<Animatable<T>> tween;
    double weight;
};

/// Enables creating an [Animation] whose value is defined by a sequence of [Tween]s.
///
/// Each [TweenSequenceItem] has a weight that defines its percentage of the
/// animation's duration. Each tween defines the animation's value during the
/// interval indicated by its weight.
template<typename T>
class TweenSequence : public Animatable<T> {
private:
    class Interval {
    public:
        Interval(double start, double end);

        bool contains(double t) const;
        double value(double t) const;

        double start;
        double end;
    };

public:
    /// Construct a TweenSequence.
    TweenSequence(const std::vector<TweenSequenceItem<T>>& items);

    T transform(double t) override;

private:
    T evaluateAt(double t, size_t index) const;

    std::vector<TweenSequenceItem<T>> _items;
    std::vector<Interval> _intervals;
};

/// Enables creating a flipped [Animation] whose value is defined by a sequence
/// of [Tween]s.
///
/// This creates a [TweenSequence] that evaluates to a result that flips the
/// tween both horizontally and vertically.
///
/// This tween sequence assumes that the evaluated result has to be a double
/// between 0.0 and 1.0.
class FlippedTweenSequence : public TweenSequence<double> {
public:
    /// Creates a flipped [TweenSequence].
    FlippedTweenSequence(const std::vector<TweenSequenceItem<double>>& items);

    double transform(double t) override;
};
}   // namespace keels
#endif  // TWEEN_SEQUENCE_H