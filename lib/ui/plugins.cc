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