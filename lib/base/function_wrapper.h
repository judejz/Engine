#ifndef FUNCTION_WRAPPER_H
#define FUNCTION_WRAPPER_H

#include <functional>
#include <atomic>
#include <type_traits>
#include <memory>
#include <utility>
#include <cassert>

using FunctionId = unsigned long long;

// -----------------------------------------------------------------------------
// 以下辅助模板用于从可调用对象（如 lambda）中提取函数签名，解决不支持传递 lambda 的问题
// -----------------------------------------------------------------------------

// primary template: 针对 functor 类型，利用其 operator() 提取签名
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

// -----------------------------------------------------------------------------
// FunctionWrapper 类模板定义
// -----------------------------------------------------------------------------

// 主模板 (for non-void return types)
template <typename Signature>
class FunctionWrapper;

template <typename R, typename... Args>
class FunctionWrapper<R(Args...)> {
public:
  using Callback = std::function<R(Args...)>;

  // 默认构造函数
  FunctionWrapper() : callback_(), id_(nextId_++) {}

  FunctionWrapper(Callback callback) : callback_(std::move(callback)), id_(nextId_++) {}

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, R (Class::*mem_fn)(Args...))
      : id_(nextId_++),
        callback_([obj = std::forward<T>(obj), mem_fn](Args... args) -> R {
          return std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        })
  {
      static_assert(!std::is_const_v<std::remove_reference_t<T>>, "Object cannot be const for non-const member functions");
  }

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, R (Class::*mem_fn)(Args...) const)
      : id_(nextId_++),
        callback_([obj = std::forward<T>(obj), mem_fn](Args... args) -> R {
          return std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        })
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

// 偏特化 (for void return type)
template <typename... Args>
class FunctionWrapper<void(Args...)> {
public:
  using Callback = std::function<void(Args...)>;

  // 默认构造函数
  FunctionWrapper() : callback_(), id_(nextId_++) {}

  FunctionWrapper(Callback callback) : callback_(std::move(callback)), id_(nextId_++) {}

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, void (Class::*mem_fn)(Args...))
      : id_(nextId_++),
        callback_([obj = std::forward<T>(obj), mem_fn](Args... args) {
          std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        })
  {
     static_assert(!std::is_const_v<std::remove_reference_t<T>>, "Object cannot be const for non-const member functions");
  }

  template <typename T, typename Class>
  FunctionWrapper(T&& obj, void (Class::*mem_fn)(Args...) const)
      : id_(nextId_++),
        callback_([obj = std::forward<T>(obj), mem_fn](Args... args) {
            std::invoke(mem_fn, obj, std::forward<Args>(args)...);
        })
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

// -----------------------------------------------------------------------------
// make_wrapper 工厂函数：支持 lambda 和其他可调用对象
// -----------------------------------------------------------------------------

// 修改前的 make_wrapper 对 lambda 的支持存在问题，现使用 function_traits 提取 lambda 的函数签名
template <typename F>
auto make_wrapper(F&& f) -> FunctionWrapper<typename function_traits<std::decay_t<F>>::type>
{
    using FuncType = typename function_traits<std::decay_t<F>>::type;
    return FunctionWrapper<FuncType>(std::forward<F>(f));
}

// 针对成员函数指针的 make_wrapper 重载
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
