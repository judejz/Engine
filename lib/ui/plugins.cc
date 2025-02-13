#include "plugins.h"

namespace keels {
bool CallbackHandle::operator==(const CallbackHandle& other) const {
  return _handle == other._handle;
}

int CallbackHandle::hashCode() {
  return std::hash<int>()(_handle);
}

std::shared_ptr<CallbackHandle> PluginUtilities::getCallbackHandle(
    const std::function<void()>& callback) {
  auto it = _forwardCache.find(callback);
  if (it != _forwardCache.end()) {
    return it->second;
  }

  int handle = FunctionHash()(callback);
  auto newHandle = std::make_shared<CallbackHandle>(handle);
  _forwardCache[callback] = newHandle;
  return newHandle;
}

std::function<void()> PluginUtilities::getCallbackFromHandle(
    const CallbackHandle& handle) {
  auto it = _backwardCache.find(handle);
  if (it != _backwardCache.end()) {
    return it->second;
  }
  return nullptr;
}
}  // namespace keels
M
lib/ui/plugins.h
+57-0
已读
#ifndef KEELS_LIB_UI_PLUGINS_H_
#define KEELS_LIB_UI_PLUGINS_H_

#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>

namespace keels {

struct FunctionHash {
  template <typename R, typename... Args>
  size_t operator()(const std::function<R(Args...)>& func) const {
    return std::hash<void*>()(
        reinterpret_cast<void*>(func.target<void (*)()>()));
  }
};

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