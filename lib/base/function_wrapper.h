#ifndef FUNCTION_WRAPPER_H_
#define FUNCTION_WRAPPER_H_
#include <utility>
#include <atomic>
namespace keels {

class IDGenerator {
public:
    static size_t nextId() {
    static std::atomic<size_t> id{0}; // Static within the function for thread-safety
    return id++;                      // Post-increment: returns the current value *before* incrementing
    }
};

template <typename ReturnType, typename... Args>
class FunctionWrapper {
public:
  // Store the function using type erasure via a virtual base class
  class BaseFunc {
  public:
      virtual ~BaseFunc() = default;
      virtual ReturnType invoke(Args&&... args) = 0;
  };

  template<typename F>
  class DerivedFunc : public BaseFunc
  {
  public:
    DerivedFunc(F&& f): f_(std::forward<F>(f))
    {}

    ReturnType invoke(Args&&... args) override
    {
        return f_(std::forward<Args>(args)...);
    }
  private:
    F f_;
  };

  template <typename F>
  FunctionWrapper(F&& f, size_t id) : func_(std::make_unique<DerivedFunc<F>>(std::forward<F>(f))), id_(id) {}

  ReturnType operator()(Args... args) {
    return func_->invoke(std::forward<Args>(args)...);
  }

  size_t getId() const { return id_; }

private:
    std::unique_ptr<BaseFunc> func_;
    size_t id_;
};

// Helper function (deduces template parameters)
template <typename F>
auto make_function_wrapper(F&& f) {
  return FunctionWrapper<decltype(f(std::declval<Args>()...)), Args...>(std::forward<F>(f), IDGenerator::nextId());
}
} // namespace keels
#endif // FUNCTION_WRAPPER_H_