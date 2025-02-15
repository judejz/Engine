#ifndef FUNCTION_WRAPPER_H
#define FUNCTION_WRAPPER_H

#include <functional>
#include <atomic>
#include <type_traits>
#include <memory>
#include <utility>
#include <cassert>

using FunctionId = unsigned long long;

template <typename T>
struct function_traits : public function_traits<decltype(&T::operator())> {};

// specialization for function pointer
template <typename R, typename... Args>
struct function_traits<R(*)(Args...)> {
    using type = R(Args...);
};

// specialization for member function pointer (const)
template <typename C, typename R, typename... Args>
struct function_traits<R(C::*)(Args...) const> {
    using type = R(Args...);
};

// specialization for member function pointer (non-const)
template <typename C, typename R, typename... Args>
struct function_traits<R(C::*)(Args...)> {
    using type = R(Args...);
};

template <typename Signature>
class FunctionWrapper;

template <typename R, typename... Args>
class FunctionWrapper<R(Args...)> {
public:
  using Callback = std::function<R(Args...)>;

  FunctionWrapper() : callback_(), id_(nextId_++) {}

  FunctionWrapper(Callback callback) : callback_(std::move(callback)), id_(nextId_++) {}

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, R (Class::*mem_fn)(Args...))
      :  callback_([obj = std::forward<T>(obj), mem_fn](Args... args) -> R {
          return std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        }), id_(nextId_++) // 调整顺序
  {
      static_assert(!std::is_const_v<std::remove_reference_t<T>>, "Object cannot be const for non-const member functions");
  }

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, R (Class::*mem_fn)(Args...) const)
      : callback_([obj = std::forward<T>(obj), mem_fn](Args... args) -> R {
          return std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        }), id_(nextId_++) // 调整顺序
  {}

  R operator()(Args... args) const {
    if (!callback_) {
      assert(false && "Callback is null"); // Assertion in debug builds
      return R{}; // Return default-constructed value
    }
    return callback_(std::forward<Args>(args)...);
  }

  FunctionId id() const { return id_; }

  bool operator==(const FunctionWrapper& other) const {
      return id_ == other.id_;
  }

  bool operator!=(const FunctionWrapper& other) const {
      return !(*this == other);
  }

  explicit operator bool() const {
    return static_cast<bool>(callback_);
  }

  auto getCallback() const {
    return callback_;
  }

private:
  Callback callback_;
  FunctionId id_;
  static inline std::atomic<FunctionId> nextId_{0};
};

template <typename... Args>
class FunctionWrapper<void(Args...)> {
public:
  using Callback = std::function<void(Args...)>;

  FunctionWrapper() : callback_(), id_(nextId_++) {}

  FunctionWrapper(Callback callback) : callback_(std::move(callback)), id_(nextId_++) {}

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, void (Class::*mem_fn)(Args...))
      : callback_([obj = std::forward<T>(obj), mem_fn](Args... args) {
          std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        }), id_(nextId_++)
  {
     static_assert(!std::is_const_v<std::remove_reference_t<T>>, "Object cannot be const for non-const member functions");
  }

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, void (Class::*mem_fn)(Args...) const)
      :  callback_([obj = std::forward<T>(obj), mem_fn](Args... args) {
            std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        }),id_(nextId_++)
  {}

  void operator()(Args... args) const {
    if (!callback_) {
      assert(false && "Callback is null"); // Assertion in debug builds
      return; // Simply return
    }
    callback_(std::forward<Args>(args)...);
  }

  FunctionId id() const { return id_; }

  bool operator==(const FunctionWrapper& other) const {
      return id_ == other.id_;
  }

  bool operator!=(const FunctionWrapper& other) const {
      return !(*this == other);
  }

  explicit operator bool() const {
    return static_cast<bool>(callback_);
  }

  auto getCallback() const {
    return callback_;
  }

private:
  Callback callback_;
  FunctionId id_;
  static inline std::atomic<FunctionId> nextId_{0};
};

template <typename F>
auto make_wrapper(F&& f) -> FunctionWrapper<typename function_traits<std::decay_t<F>>::type>
{
    using FuncType = typename function_traits<std::decay_t<F>>::type;
    return FunctionWrapper<FuncType>(std::forward<F>(f));
}

template <typename T, typename Class, typename R, typename... Args>
auto make_wrapper(T&& obj, R (Class::*mem_fn)(Args...))
-> FunctionWrapper<R(Args...)> {
    return FunctionWrapper<R(Args...)>(std::forward<T>(obj), mem_fn);
}

template <typename T, typename Class, typename R, typename... Args>
auto make_wrapper(T&& obj, R (Class::*mem_fn)(Args...) const)
-> FunctionWrapper<R(Args...)> {
    return FunctionWrapper<R(Args...)>(std::forward<T>(obj), mem_fn);
}
#endif // FUNCTION_WRAPPER_H