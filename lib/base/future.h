#ifndef FUTURE_H
#define FUTURE_H

#include <functional>
#include <memory>
#include <variant>
#include <system_error>
#include <thread>
#include <vector>
#include <future>
#include <optional>
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <atomic>

struct FutureError {
    enum Code {
        NoError,
        Timeout,
        NetworkError,
        UnknownError
    };

    Code code;
    std::string message;
};

template <typename T> class Future;

template <typename T>
class FutureState {
public:
    using ResultType = T;
    using ThenCallback = std::function<void(T)>;
    using ErrorCallback = std::function<void(const FutureError&)>;
    using FinallyCallback = std::function<void()>;
    using ResultOrError = std::variant<T, FutureError>;

    FutureState() : hasResult(false), hasError(false), result(FutureError{FutureError::Code::NoError, ""}) {}

    void setResult(T resultValue) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (hasResult || hasError) return;
            hasResult = true;
            result = resultValue;
        }
        cv_.notify_all(); // 通知等待的线程
        executeCallbacks();
    }

    void setError(FutureError errorValue) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (hasResult || hasError) return;
            hasError = true;
            result = errorValue;
        }
        cv_.notify_all();
        executeCallbacks();
    }

   void addThen(ThenCallback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        thenCallbacks.push_back(callback);
    }

    void addCatchError(ErrorCallback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        errorCallbacks.push_back(callback);
    }

    void addWhenComplete(FinallyCallback callback) {
         {
            std::lock_guard<std::mutex> lock(mutex_);
            finallyCallback = callback;
        }
    }
    void executeCallbacks() {
      std::vector<ThenCallback> thenCbs;
      std::vector<ErrorCallback> errorCbs;
      FinallyCallback finallyCb;
      {
          std::lock_guard<std::mutex> lock(mutex_);
          thenCbs = thenCallbacks;
          errorCbs = errorCallbacks;
          finallyCb = finallyCallback;
      }
        if (hasError) {
            bool handled = false;
             if (auto* error = std::get_if<FutureError>(&result)) {
                for (auto& callback : errorCbs) {
                    callback(*error);
                    handled = true;
                }
            }
            if (!handled) {
                std::cerr << "Unhandled error in Future" << std::endl;
                std::terminate();
            }
        } else if (hasResult) {
            if (auto* res = std::get_if<T>(&result)) {
                for (auto& callback : thenCbs) {
                    callback(*res);
                }
            }
        }

        if (finallyCb) {
            finallyCb();
        }
    }

    std::atomic<bool> hasResult;
    std::atomic<bool> hasError;
    ResultOrError result;

    std::vector<ThenCallback> thenCallbacks;
    std::vector<ErrorCallback> errorCallbacks;
    FinallyCallback finallyCallback;

    std::mutex mutex_;
    std::condition_variable cv_;
};

template <>
class FutureState<void> {
public:
    using ResultType = void;
    using ThenCallback = std::function<void()>;
    using ErrorCallback = std::function<void(const FutureError&)>;
    using FinallyCallback = std::function<void()>;
    using ResultOrError = FutureError;

    FutureState() : completed(false), hasError(false), error(FutureError{FutureError::Code::NoError, ""}) {}

      void setResult() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed || hasError) return;
            completed = true;
        }
        cv_.notify_all();
        executeCallbacks();
    }

    void setError(FutureError errorValue) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (completed || hasError) return;
            hasError = true;
            error = errorValue;
        }
        cv_.notify_all();
        executeCallbacks();
    }
    void addThen(ThenCallback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        thenCallbacks.push_back(callback);
    }

    void addCatchError(ErrorCallback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        errorCallbacks.push_back(callback);
    }

    void addWhenComplete(FinallyCallback callback) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            finallyCallback = callback;
        }
    }

    void executeCallbacks() {
       std::vector<ThenCallback> thenCbs;
        std::vector<ErrorCallback> errorCbs;
        FinallyCallback finallyCb;
         {
            std::lock_guard<std::mutex> lock(mutex_);
            thenCbs = thenCallbacks;
            errorCbs = errorCallbacks;
            finallyCb = finallyCallback;
        }
        if (hasError) {
            bool handled = false;

            for (auto& callback : errorCbs) {
                callback(error);
                handled = true;
            }

            if (!handled) {
                std::cerr << "Unhandled error in Future<void>" << std::endl;
                std::terminate();
            }
        } else if (completed) {
             for (auto& callback : thenCbs) {
                callback();
            }
        }

        if (finallyCb) {
            finallyCb();
        }
    }

    std::atomic<bool> completed;
    std::atomic<bool> hasError;
    FutureError error;

    std::vector<ThenCallback> thenCallbacks;
    std::vector<ErrorCallback> errorCallbacks;
    FinallyCallback finallyCallback;
    std::mutex mutex_;
    std::condition_variable cv_;
};

template <typename T>
class Future {
public:
    using ResultType = T;

private:
    std::shared_ptr<FutureState<T>> state;

public:
    Future(std::shared_ptr<FutureState<T>> state) : state(state) {}
    Future() = default;

    std::optional<T> await() {
      std::unique_lock<std::mutex> lock(state->mutex_);
      state->cv_.wait(lock, [this] { return state->hasResult || state->hasError; });

      if (state->hasResult) {
        return std::get<T>(state->result);
      } else {
        return std::nullopt;
      }
    }

    template <typename U>
    Future<U> then(std::function<U(T)> callback) {
        auto newState = std::make_shared<FutureState<U>>();

        state->addThen([newState, callback](T value) {
            U result = callback(value);
            newState->setResult(result);
        });

        state->addCatchError([newState](const FutureError& error) {
            newState->setError(error);
        });

        return Future<U>(newState);
    }

    Future<T>& catchError(typename FutureState<T>::ErrorCallback callback) {
        state->addCatchError(callback);
        return *this;
    }

    Future<T>& whenComplete(typename FutureState<T>::FinallyCallback callback) {
        state->addWhenComplete(callback);
        return *this;
    }
};

template <typename T>
Future<T> async(std::function<T()> func) {
    auto state = std::make_shared<FutureState<T>>();
    std::thread([func, state]() {
        T result = func();
        state->setResult(result);
    }).detach();
    return Future<T>(state);
}

template <>
class Future<void> {
public:
    using ResultType = void;

private:
    std::shared_ptr<FutureState<void>> state;

public:
    Future(std::shared_ptr<FutureState<void>> state) : state(state) {}
    Future() = default;

   void await() {
        std::unique_lock<std::mutex> lock(state->mutex_);
        state->cv_.wait(lock, [this] { return state->completed || state->hasError; });
    }
    template <typename U>
    Future<U> then(std::function<U()> callback) {
        auto newState = std::make_shared<FutureState<U>>();
        state->addThen([newState, callback]() {
            U result = callback();
            newState->setResult(result);
        });

        state->addCatchError([newState](const FutureError& error) {
            newState->setError(error);
        });

        return Future<U>(newState);
    }

    Future<void>& catchError(typename FutureState<void>::ErrorCallback callback) {
        state->addCatchError(callback);
        return *this;
    }

    Future<void>& whenComplete(typename FutureState<void>::FinallyCallback callback) {
        state->addWhenComplete(callback);
        return *this;
    }
};

template <>
Future<void> async(std::function<void()> func) {
    auto state = std::make_shared<FutureState<void>>();
    std::thread([func, state]() {
        func();
        state->setResult();
    }).detach();
    return Future<void>(state);
}

#endif // FUTURE_H