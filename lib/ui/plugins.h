#ifndef KEELS_LIB_UI_PLUGINS_H_
#define KEELS_LIB_UI_PLUGINS_H_

#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>

namespace keels {

// [TODO] "func.target<void (*)()>())" error
// struct FunctionHash {
//   template <typename R, typename... Args>
//   size_t operator()(const std::function<R(Args...)>& func) const {
//     return std::hash<void*>()(
//         reinterpret_cast<void*>(func.target<void (*)()>()));
//   }
// };

class CallbackHandle {
 public:
  explicit CallbackHandle(int handle) : _handle(handle) {}

  int toRawHandle() const { return _handle; }

  bool operator==(const CallbackHandle& other) const;

  struct Hash {
    std::size_t operator()(const CallbackHandle& handle) const {
      return std::hash<int>{}(handle._handle);
    }
  };

  int hashCode();

 private:
  int _handle;
};

class PluginUtilities {
 public:
  // cache callbacks and handles
  static std::unordered_map<std::function<void()>,
                            std::shared_ptr<CallbackHandle>>
      _forwardCache;
  static std::
      unordered_map<CallbackHandle, std::function<void()>, CallbackHandle::Hash>
          _backwardCache;

  static std::shared_ptr<CallbackHandle> getCallbackHandle(
      const std::function<void()>& callback);

  static std::function<void()> getCallbackFromHandle(
      const CallbackHandle& handle);
};
}  // namespace keels
#endif