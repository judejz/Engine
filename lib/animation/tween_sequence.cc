#include "tween_sequence.h"

namespace keels {

// TweenSequenceItem implementation
template<typename T>
TweenSequenceItem<T>::TweenSequenceItem(std::shared_ptr<Animatable<T>> tween, double weight)
    : tween(tween), weight(weight) {
    assert(weight > 0.0);
}

// Interval implementation
template<typename T>
TweenSequence<T>::Interval::Interval(double start, double end)
    : start(start), end(end) {
    assert(end > start);
}

template<typename T>
bool TweenSequence<T>::Interval::contains(double t) const {
    return t >= start && t < end;
}

template<typename T>
double TweenSequence<T>::Interval::value(double t) const {
    return (t - start) / (end - start);
}

// TweenSequence implementation
template<typename T>
TweenSequence<T>::TweenSequence(const std::vector<TweenSequenceItem<T>>& items) {
    assert(!items.empty());
    _items = items;

    double totalWeight = 0.0;
    for (const auto& item : _items) {
        totalWeight += item.weight;
    }
    assert(totalWeight > 0.0);

    double start = 0.0;
    for (size_t i = 0; i < _items.size(); ++i) {
        double end = (i == _items.size() - 1) 
                    ? 1.0 
                    : start + _items[i].weight / totalWeight;
        _intervals.emplace_back(start, end);
        start = end;
    }
}

template<typename T>
T TweenSequence<T>::transform(double t) {
    assert(t >= 0.0 && t <= 1.0);
    if (t == 1.0) {
        return evaluateAt(t, _items.size() - 1);
    }
    for (size_t i = 0; i < _items.size(); ++i) {
        if (_intervals[i].contains(t)) {
            return evaluateAt(t, i);
        }
    }

    return evaluateAt(t, 0);
    // TODO:
    //throw std::runtime_error("TweenSequence evaluation failed for value: " + std::to_string(t));
}

template<typename T>
T TweenSequence<T>::evaluateAt(double t, size_t index) const {
    const auto& element = _items[index];
    double tInterval = _intervals[index].value(t);
    return element.tween->transform(tInterval);
}

// FlippedTweenSequence implementation
FlippedTweenSequence::FlippedTweenSequence(const std::vector<TweenSequenceItem<double>>& items)
    : TweenSequence<double>(items) {}

double FlippedTweenSequence::transform(double t) {
    return 1.0 - TweenSequence<double>::transform(1.0 - t);
}

// Explicit instantiation for common types
template class TweenSequence<double>;
template class TweenSequence<float>;

} // namespace keels