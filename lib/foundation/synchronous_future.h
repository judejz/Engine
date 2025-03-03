#ifndef SYNCHRONOUS_FUTURE_H
#define SYNCHRONOUS_FUTURE_H

#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/future.h"

#include <future>
#include <variant>

namespace keels {
    // A [Future] whose [then] implementation calls the callback immediately.
    template <typename T>
    class SynchronousFuture : public Future<T> {
    public:
        SynchronousFuture(const T& value) : value_(value) {}

        std::shared_ptr<FutureState<void>> getState() {
            return this->state_;
        }

        Future<T> catchError(
            const std::function<void(const FutureError&)>& onError,
            const std::optional<std::function<bool(const FutureError& error)>>& test = std::nullopt
        ) {
            auto newFuture = Future<T>(this->state_);
            this->state_->addCallback([onError, test](const typename FutureState<T>::ResultOrError& result) {
                if (std::holds_alternative<FutureError>(result)) {
                    auto error = std::get<FutureError>(result);
                    if (!test.has_value() || test.value()(error)) {
                        onError(std::get<FutureError>(result));
                    }
                }
            });
            return newFuture;
        }

        template <typename U, typename OnValueFunc>
        Future<U> then(
            const OnValueFunc& onValue,
            const std::optional<std::function<void(const FutureError&)>>& onError = std::nullopt
        ) {
            auto newState = std::make_shared<FutureState<U>>();
            this->state_->addCallback([newState, onValue, onError, this](const FutureState<void>::ResultOrError& result) {
                if (std::holds_alternative<std::monostate>(result)) {
                    newState->setResult(onValue(value_));
                } else if (!onError.has_value()) {      
                    newState->setError(std::get<FutureError>(result));
                } else {
                    auto error = std::get<FutureError>(result);
                    newState->setResult(onError.value()(error));
                }
            });
            return Future<U>(newState);
        }

        template <typename TimeoutFunc>
        Future<T> timeout(
            asio::steady_timer::duration duration, 
            std::optional<TimeoutFunc> onTimeout = std::nullopt
        ) {
            // this is an immediately completed Future
            return Future<T>::value(value_);
        }

        Future<T> whenComplete(const std::function<void()>& onComplete) {
            auto newFuture = Future<T>(this->state_);
            this->state_->addCallback([onComplete](const typename FutureState<T>::ResultOrError& result) {
                onComplete();
            });
            return newFuture;
        }

    private:
        T value_;
    };
} // namespace keels
#endif // SYNCHRONOUS_FUTURE_H