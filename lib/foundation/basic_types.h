#ifndef FLUTTER_LIB_FOUNDATION_BASIC_TYPES_H_
#define FLUTTER_LIB_FOUNDATION_BASIC_TYPES_H_

#include "flutter/lib/base/duration.h"

#include <vector>
#include <functional>
#include <future>
#include <cmath>

namespace keels {
    // Signature for callbacks that report that an underlying value has changed.
    template <typename T>
    using ValueChanged = std::function<void(T&)>;

    // Signature for callbacks that report that a value has been set.
    template <typename T>
    using ValueSetter = std::function<void(T&)>;

    // Signature for callbacks that are to report a value on demand.
    template <typename T>
    using ValueGetter = std::function<T()>;

    // Signature for callbacks that filter an iterable.
    template <typename T>
    using IterableFilter = std::function<std::vector<T>(const std::vector<T>&)>;

    // Signature of callbacks that have no arguments and return no data, but that return a [Future] to indicate when their work is complete.
    using AsyncCallback = std::function<std::future<void>()>;

    // Signature for callbacks that are to asynchronously report a value on demand.
    template <typename T>
    using AsyncValueGetter = std::function<std::future<T>()>;

    // Signature for callbacks that report that a value has been set and return a [Future] that completes when the value has been saved.
    template <typename T>
    using AsyncValueSetter = std::function<std::future<void>(T&)>;

    class Iterator {};

    template <typename E>
    class CachingIterable {
    public:
        CachingIterable(std::vector<E>& data);

        Iterator begin();

    };

    Duration lerpDuration(const Duration& a, const Duration& b, const double t);
}


#endif // FLUTTER_LIB_FOUNDATION_BASIC_TYPES_H_