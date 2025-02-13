#ifndef KEELS_LIB_UI_PLUGINS_H_
#define KEELS_LIB_UI_PLUGINS_H_

#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>

namespace keels {
class CallbackHandle {
 public:
  explicit CallbackHandle(int64_t handle) : _handle(handle) {}

  int64_t toRawHandle() const { return _handle; }
  bool operator==(const CallbackHandle& other) const;
  int64_t hashCode();

 private:
  int64_t _handle;
};

class PluginUtilities {
 public:
  // cache callbacks and handles
  static std::unordered_map<std::function<void()>,
                            std::shared_ptr<CallbackHandle>>
      _forwardCache;
  static std::unordered_map<CallbackHandle, std::function<void()>>
      _backwardCache;

  static std::shared_ptr<CallbackHandle> getCallbackHandle(
      const std::function<void()>& callback);
  static std::function<void()> getCallbackFromHandle(
      const CallbackHandle& handle);
};
}  // namespace keels
#endif