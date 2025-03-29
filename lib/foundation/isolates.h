#ifndef FLUTTER_LIB_FOUNDATION_ISOLATES_H_
#define FLUTTER_LIB_FOUNDATION_ISOLATES_H_

#include <optional>
#include <functional>
#include <future>
#include <string>
#include <variant>
#include <sstream>
#include <iostream>

#include "constants.h"


namespace keels {
    template <typename M, typename R>
    using ComputeCallback = std::function<std::variant<R, std::future<R>>(const M&)>;

    template <typename M, typename R>
    using ComputeImpl = std::function<std::future<R>(const ComputeCallback<M,R>&, const M&, std::optional<std::string>&)>;
     
    template <typename T>
    struct TypeName {
        static const std::string get() {
            return "Unknown";
        }
    };

    template <>
    struct TypeName<int> {
        static const std::string get() {
            return "int";
        }
    };

    template <>
    struct TypeName<int64_t> {
        static const std::string get() {
            return "int64_t";
        }
    };

    template <typename M, typename R>
    std::string toString(const ComputeCallback<M, R>& callback) {
        std::ostringstream oss;
        oss << "Function: (" << TypeName<M>::get() << ") => std::variant<"
            << TypeName<R>::get() << ", std::future<" << TypeName<R>::get() << ">>";
        return  oss.str();
    }

    // TODO this is a simplified implemention of run() in lib/isolate/isolate.dart
    template <typename R>
    std::future<R> run(const std::function<std::variant<R, std::future<R>>()>& computation, const std::optional<std::string>& debugLabel) {  
        auto result = std::async(std::launch::async, computation).get();
        if (std::holds_alternative<std::future<R>>(result)) {
            return std::move(std::get<std::future<R>>(result));
        } else {
            std::promise<R> promise;
            std::future<R> future = promise.get_future();
            promise.set_value(std::get<R>(result));
            return std::move(future);
        }
    }


    template <typename M, typename R>
    std::future<R> compute(
        const ComputeCallback<M, R>& callback, 
        const M& message, 
        const std::optional<std::string>& debugLabel = std::nullopt
    ) {
        auto debugName = debugLabel; 
        if (!debugLabel.has_value()) {
            debugName = kReleaseMode ? "compute" : toString(callback);
        }
    
        return std::move(run<R>([&](){ return callback(message);}, debugName));
    }
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_ISOLATES_H_ 