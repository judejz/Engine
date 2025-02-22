#ifndef BASIC_TYPES_H
#define BASIC_TYPES_H

#include <vector>
#include <functional>
#include <future>

namespace keels {
    template <typename T>
    using ValueChanged = std::function<void(T&)>;

    template <typename T>
    using ValueSetter = std::function<void(T&)>;

    template <typename T>
    using ValueGetter = std::function<T()>;

    template <typename T>
    using IterableFilter = std::function<std::vector<T>(const std::vector<T>&)>;

    using AsyncCallback = std::function<std::future<void>()>;

    template <typename T>
    using AsyncValueGetter = std::function<std::future<T>()>;

    template <typename T>
    using AsyncValueSetter = std::function<std::future<void>(T)>;

    class Iterator {};

    template <typename E>
    class CachingIterable {
    public:
        CachingIterable(std::vector<E>& data);

        Iterator begin();

    };
}


#endif // BASIC_TYPES_H