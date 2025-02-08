#ifndef BASIC_TYPES_H
#define BASIC_TYPES_H

#include <vector>
#include <functional>
#include <future>

namespace keels {
    template <typename T>
    using IterableFilter = std::function<std::vector<T>(const std::vector<T>&)>;

    using AsyncCallback = std::function<std::future<void>()>;

    template <typename T>
    using AsyncValueGetter = std::function<std::future<T>()>;

    template <typename T>
    using AsyncValueSetter = std::function<std::future<void>(T&)>;

}


#endif // BASIC_TYPES_H