#ifndef FUTURE_H
#define FUTURE_H
#include <asio.hpp>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <variant>
#include <mutex>
#include <atomic>
#include <vector>
#include <condition_variable>

// IMPORTANT: Redefinition of asio::detail::throw_exception as requested by user.
// Be aware this might suppress exceptions from asio and is generally NOT recommended
// unless you have a specific reason to disable asio's exception handling.
#include "asio/detail/throw_exception.hpp"
template <typename Exception>
void asio::detail::throw_exception(
    const Exception &e ASIO_SOURCE_LOCATION_DEFAULTED_PARAM) {
    // Do something (currently empty as per user request)
}

// Custom error type
struct FutureError {
    std::string message;
};

template <typename T>
class Future;

// Helper class to store Future's state and result
template <typename T>
class FutureState {
public:
    using ResultType = T;
    using ResultOrError = std::variant<T, FutureError>;
    using Callback = std::function<void(const ResultOrError&)>;

    FutureState() : completed_(false) {}

    void setResult(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed_) return;
            completed_ = true;
            result_ = value;
        }
        executeCallbacks();
        promise_.set_value(); // Signal completion for get()
    }

    void setError(const FutureError& error) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed_) return;
            completed_ = true;
            result_ = error;
        }
        executeCallbacks();
        promise_.set_value(); // Signal completion for get()
    }

    void addCallback(Callback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        callbacks_.push_back(callback);

        if (completed_) {
            executeCallbacks();
        }
    }

    bool isCompleted() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return completed_;
    }

    // Get result for get()
    ResultOrError getResult() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return result_;
    }

    // Wait for completion, used by get()
    void wait()
    {
        std::unique_lock<std::mutex> lock(wait_mutex_);
        condition_.wait(lock, [this]{ return static_cast<bool>(this->completed_); });
    }

private:
    void executeCallbacks()
    {
        for (const auto& callback : callbacks_) {
            callback(result_);
        }
        callbacks_.clear();
        condition_.notify_all(); // Notify threads waiting in get()
    }

private:
    std::atomic<bool> completed_;
    ResultOrError result_;
    std::vector<Callback> callbacks_;
    mutable std::mutex mutex_;
    std::promise<void> promise_; // For signaling completion to get()
    std::mutex wait_mutex_; // Mutex for condition variable in get()
    std::condition_variable condition_; // Condition variable for get() to wait
};

// FutureState<void> specialization
template <>
class FutureState<void> {
public:
    using ResultType = void;
    using ResultOrError = std::variant<std::monostate, FutureError>;
    using Callback = std::function<void(const ResultOrError&)>;

    FutureState() : completed_(false) {}

    void setResult() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed_) return;
            completed_ = true;
            result_ = std::monostate{};
        }
        executeCallbacks();
        promise_.set_value(); // Signal completion for get()
    }

    void setError(const FutureError& error) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed_) return;
            completed_ = true;
            result_ = error;
        }
        executeCallbacks();
        promise_.set_value(); // Signal completion for get()
    }

    void addCallback(Callback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        callbacks_.push_back(callback);

        if (completed_) {
            executeCallbacks();
        }
    }

    bool isCompleted() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return completed_;
    }

    // Get result for get()
    ResultOrError getResult() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return result_;
    }

    // Wait for completion, used by get()
    void wait()
    {
        std::unique_lock<std::mutex> lock(wait_mutex_);
        condition_.wait(lock, [this]{ return static_cast<bool>(this->completed_); });
    }

private:
    void executeCallbacks()
    {
        for (const auto& callback : callbacks_) {
            callback(result_);
        }
        callbacks_.clear();
        condition_.notify_all(); // Notify threads waiting in get()
    }

private:
    std::atomic<bool> completed_;
    ResultOrError result_;
    std::vector<Callback> callbacks_;
    mutable std::mutex mutex_;
    std::promise<void> promise_; // For signaling completion to get()
    std::mutex wait_mutex_; // Mutex for condition variable in get()
    std::condition_variable condition_; // Condition variable for get() to wait
};

// Future class template
template <typename T>
class Future {
public:
    using ResultType = T;
    using ResultOrError = typename FutureState<T>::ResultOrError;

    // Default constructor (creates an incomplete Future)
    Future() : state_(std::make_shared<FutureState<T>>()) {}

    // Create Future using FutureState (internal use)
    explicit Future(std::shared_ptr<FutureState<T>> state) : state_(state) {}

    // Future.value (creates an immediately completed Future)
    static Future<T> value(const T& value) {
        auto state = std::make_shared<FutureState<T>>();
        state->setResult(value);
        return Future<T>(state);
    }

    // Future.error (creates an immediately failed Future)
    static Future<T> error(const FutureError& error) {
        auto state = std::make_shared<FutureState<T>>();
        state->setError(error);
        return Future<T>(state);
    }

    // Future.delayed (creates a delayed Future)
    template <typename Func>
    static Future<T> delayed(asio::steady_timer::duration duration, Func func) {
        auto state = std::make_shared<FutureState<T>>();
        auto timer = std::make_shared<asio::steady_timer>(get_executor(), duration);

        timer->async_wait([state, func, timer](const asio::error_code& ec) {
            if (!ec) {
                state->setResult(func());
            } else if (ec != asio::error::operation_aborted) {
                state->setError({ec.message()});
            }
        });

        return Future<T>(state);
    }

    template <typename U, typename OnValueFunc>
    Future<U> then(OnValueFunc onValue) const {
        auto newState = std::make_shared<FutureState<U>>();
        state_->addCallback([newState, onValue](const typename FutureState<T>::ResultOrError& result) {
            if (std::holds_alternative<T>(result)) {
                newState->setResult(onValue(std::get<T>(result)));
            } else {
                newState->setError(std::get<FutureError>(result));
            }
        });
        return Future<U>(newState);
    }

    Future<T> catchError(std::function<void(const FutureError&)> onError) const {
        auto newFuture = Future<T>(state_);
        state_->addCallback([onError](const typename FutureState<T>::ResultOrError& result) {
            if (std::holds_alternative<FutureError>(result)) {
                onError(std::get<FutureError>(result));
            }
        });
        return newFuture;
    }

    Future<T> whenComplete(std::function<void()> onComplete) const {
        auto newFuture = Future<T>(state_);
        state_->addCallback([onComplete](const typename FutureState<T>::ResultOrError& result) {
            onComplete();
        });
        return newFuture;
    }

    // Timeout, onTimeout is optional
    template <typename TimeoutFunc>
    Future<T> timeout(asio::steady_timer::duration duration, std::optional<TimeoutFunc> onTimeout = std::nullopt) const {
        auto newState = std::make_shared<FutureState<T>>();
        auto timer = std::make_shared<asio::steady_timer>(get_executor(), duration);

        // Register callback for the original Future
        state_->addCallback([newState](const typename FutureState<T>::ResultOrError& result) {
            if (std::holds_alternative<T>(result)) {
                newState->setResult(std::get<T>(result));
            } else {
                newState->setError(std::get<FutureError>(result));
            }
        });

        // Start the timer
        timer->async_wait([newState, onTimeout, timer](const asio::error_code& ec) {
            if (!ec) {
                // Timeout
                if (onTimeout.has_value()) {
                    newState->setResult(onTimeout.value()());
                } else {
                    newState->setError({"Future timed out"});
                }
            }
        });

        return Future<T>(newState);
    }

    // Get the result of the Future (blocks until Future is completed)
    ResultOrError get() const {
        if (!state_->isCompleted()) {
            state_->wait(); // Wait using condition variable
        }
        return state_->getResult();
    }

    bool isCompleted() const {
        return state_->isCompleted();
    }

    // Get the executor associated with the Future
    static asio::io_context& get_executor() {
        static asio::io_context executor;
        static asio::executor_work_guard<asio::io_context::executor_type> work_guard(executor.get_executor());
        static std::once_flag once;
        std::call_once(once, []() {
            std::thread t([]() {
                executor.run();
            });
            t.detach();
        });
        return executor;
    }

    // Future.wait for multiple Futures
    template <typename U>
    static Future<std::vector<typename Future<U>::ResultOrError>> wait(const std::vector<Future<U>>& futures) {
        auto waitState = std::make_shared<FutureState<std::vector<typename Future<U>::ResultOrError>>>();
        std::vector<typename Future<U>::ResultOrError> results(futures.size());
        std::atomic<size_t> completedCount = 0;
        bool hasError = false;

        if (futures.empty()) {
            waitState->setResult({});
            return Future<std::vector<typename Future<U>::ResultOrError>>(waitState);
        }

        for (size_t i = 0; i < futures.size(); ++i) {
            futures[i].whenComplete([&, i]() {
                results[i] = futures[i].get();
                if (std::holds_alternative<FutureError>(results[i])) {
                    hasError = true;
                }
                if (++completedCount == futures.size()) {
                    waitState->setResult(results);
                }
            });
        }
        return Future<std::vector<typename Future<U>::ResultOrError>>(waitState);
    }

private:
    std::shared_ptr<FutureState<T>> state_;
};

// Future<void> specialization
template <>
class Future<void> {
public:
    using ResultType = void;
    using ResultOrError = typename FutureState<void>::ResultOrError;

    // Default constructor
    Future() : state_(std::make_shared<FutureState<void>>()) {}

    // Create Future using FutureState
    explicit Future(std::shared_ptr<FutureState<void>> state) : state_(state) {}

    // Future.value
    static Future<void> value() {
        auto state = std::make_shared<FutureState<void>>();
        state->setResult();
        return Future<void>(state);
    }

    // Future.error
    static Future<void> error(const FutureError& error) {
        auto state = std::make_shared<FutureState<void>>();
        state->setError(error);
        return Future<void>(state);
    }

    // Future.delayed
    template <typename Func>
    static Future<void> delayed(asio::steady_timer::duration duration, Func func) {
        auto state = std::make_shared<FutureState<void>>();
        auto timer = std::make_shared<asio::steady_timer>(get_executor(), duration);

        timer->async_wait([state, func, timer](const asio::error_code& ec) {
            if (!ec) {
                if (func) {
                    func();
                }
                state->setResult();
            } else if (ec != asio::error::operation_aborted) {
                state->setError({ec.message()});
            }
        });

        return Future<void>(state);
    }

    template <typename U, typename OnValueFunc>
    Future<U> then(OnValueFunc onValue) const {
        auto newState = std::make_shared<FutureState<U>>();
        state_->addCallback([newState, onValue](const FutureState<void>::ResultOrError& result) {
            if (std::holds_alternative<std::monostate>(result)) {
                newState->setResult(onValue());
            } else {
                newState->setError(std::get<FutureError>(result));
            }
        });
        return Future<U>(newState);
    }

    Future<void> catchError(std::function<void(const FutureError&)> onError) const {
        auto newFuture = Future<void>(state_);
        state_->addCallback([onError](const FutureState<void>::ResultOrError& result) {
            if (std::holds_alternative<FutureError>(result)) {
                onError(std::get<FutureError>(result));
            }
        });
        return newFuture;
    }

    Future<void> whenComplete(std::function<void()> onComplete) const {
        auto newFuture = Future<void>(state_);
        state_->addCallback([onComplete](const FutureState<void>::ResultOrError& result) {
            onComplete();
        });
        return newFuture;
    }

    // Timeout
    template <typename TimeoutFunc>
    Future<void> timeout(asio::steady_timer::duration duration, std::optional<TimeoutFunc> onTimeout = std::nullopt) const {
        auto newState = std::make_shared<FutureState<void>>();
        auto timer = std::make_shared<asio::steady_timer>(get_executor(), duration);

        // Register callback for the original Future
        state_->addCallback([newState](const FutureState<void>::ResultOrError& result) {
            if (std::holds_alternative<std::monostate>(result)) {
                newState->setResult();
            } else {
                newState->setError(std::get<FutureError>(result));
            }
        });

        // Start the timer
        timer->async_wait([newState, onTimeout, timer](const asio::error_code& ec) {
            if (!ec) {
                // Timeout
                if (onTimeout.has_value()) {
                    onTimeout.value()();
                }
                newState->setResult();
            }
        });

        return Future<void>(newState);
    }

    // Get the result of the Future (blocks until Future is completed)
    ResultOrError get() const {
        if (!state_->isCompleted()) {
            state_->wait(); // Wait using condition variable
        }
        return state_->getResult();
    }

    bool isCompleted() const {
        return state_->isCompleted();
    }

    static asio::io_context& get_executor() {
        static asio::io_context executor;
        static asio::executor_work_guard<asio::io_context::executor_type> work_guard(executor.get_executor());
        static std::once_flag once;
        std::call_once(once, []() {
            std::thread t([]() {
                executor.run();
            });
            t.detach();
        });
        return executor;
    }

    // Future.wait for multiple Futures (void specialization - returns Future<std::vector<ResultOrError>>)
    static Future<std::vector<typename Future<void>::ResultOrError>> wait(const std::vector<Future<void>>& futures) {
        auto waitState = std::make_shared<FutureState<std::vector<typename Future<void>::ResultOrError>>>();
        std::vector<typename Future<void>::ResultOrError> results(futures.size());
        std::atomic<size_t> completedCount = 0;
        bool hasError = false;

        if (futures.empty()) {
            waitState->setResult({});
            return Future<std::vector<typename Future<void>::ResultOrError>>(waitState);
        }

        for (size_t i = 0; i < futures.size(); ++i) {
            futures[i].whenComplete([&, i]() {
                results[i] = futures[i].get();
                if (std::holds_alternative<FutureError>(results[i])) {
                    hasError = true;
                }
                if (++completedCount == futures.size()) {
                    waitState->setResult(results);
                }
            });
        }
        return Future<std::vector<typename Future<void>::ResultOrError>>(waitState);
    }

private:
    std::shared_ptr<FutureState<void>> state_;
};

#endif // FUTURE_H