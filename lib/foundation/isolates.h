#ifndef FLUTTER_LIB_FOUNDATION_ISOLATES_H_
#define FLUTTER_LIB_FOUNDATION_ISOLATES_H_

#include <optional>
#include <functional>
#include <future>
#include <string>
#include <variant>
#include <sstream>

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


    template <typename M, typename R>
    std::string toString(const ComputeCallback<M, R>& callback) {
        std::ostringstream oss;
        oss << "Function: (" << TypeName<M>::get() << ") => std::variant<"
            << TypeName<R>::get() << ", std::future<" << TypeName<R>::get() << ">>";
        return  oss.str();
    }

    // TODO this is a simplified implemention of run() in lib/isolate/isolate.dart
    template <typename R>
    std::future<R> run(const std::variant<R, std::future<R>>& computation, const std::optional<std::string> debugName) {
        std::optional<std::future<R>> result;

        std::thread([computation, result]() mutable {
            std::variant<R, std::future<R>> value = computation();
            if (std::holds_alternative<std::future<R>>(value)) {
                result = std::get<std::future<R>>(value);
            } else {
                std::promise<R> promise;
                std::future<R> future = promise.get_future();
                promise.set_value(std::get<R>(value));
                result = future;
            }
        }).detach();

        return result.value();
    }


    template <typename M, typename R>
    std::future<R> compute(
        const ComputeCallback<M, R>& callback, 
        const M& message, 
        const std::optional<std::string>& debugLabel = std::nullopt
    ) {
        if (!debugLabel.has_value()) {
            debugLabel = kReleaseMode ? "compute" : callback.toString();
        }
    
        return run<R>([&](){ return callback(message);}, debugLabel);
    }
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_ISOLATES_H_