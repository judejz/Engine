#include "plugins.h"

namespace keels {

std::unordered_map<CallbackPtr,
                   std::shared_ptr<::keels::CallbackHandle>,
                   CallbackHasher,
                   CallbackEqual>
    PluginUtilities::_forwardCache = {};
std::unordered_map<CallbackHandle,
                   std::shared_ptr<CallbackPtr>,
                   CallbackHandle::Hash>
    PluginUtilities::_backwardCache = {};

bool CallbackHandle::operator==(const CallbackHandle& other) const {
  return _handle == other._handle;
}

CallbackHandle CallbackHandle::fromRawHandle(int handle) {
  return CallbackHandle(handle);
}

int CallbackHandle::hashCode() {
  return std::hash<int>()(_handle);
}

std::shared_ptr<CallbackHandle> PluginUtilities::getCallbackHandle(
    const CallbackPtr& callback) {
  auto it = _forwardCache.find(callback);
  if (it != _forwardCache.end()) {
    return it->second;
  }
  _forwardCache[callback] = nullptr;
  return nullptr;
}

std::shared_ptr<CallbackPtr> PluginUtilities::getCallbackFromHandle(
    const CallbackHandle& handle) {
  auto it = _backwardCache.find(handle);
  if (it != _backwardCache.end()) {
    return it->second;
  }
  _backwardCache[handle] = nullptr;
  return nullptr;
}
}  // namespace keels