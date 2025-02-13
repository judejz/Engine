#include "plugins.h"
#include "dart_runtime_hooks.h"

namespace keels {
bool CallbackHandle::operator==(const CallbackHandle& other) const {
  return _handle == other._handle;
}

int64_t CallbackHandle::hashCode() {
  return std::hash<int64_t>()(_handle);
}

struct FunctionHash {
  template <typename R, typename... Args>
  size_t operator()(const std::function<R(Args...)>& func) const {
    return std::hash<void*>()(
        reinterpret_cast<void*>(func.target<void (*)()>()));
  }
};

std::shared_ptr<CallbackHandle> PluginUtilities::getCallbackHandle(
    const std::function<void()>& func) {
  auto it = _forwardCache.find(func);
  if (it != _forwardCache.end()) {
    return it->second;
  }

  int64_t handle = flutter::DartRuntimeHooks::GetCallbackHandle();
  if(handle){
    return CallbackHandle(handle);
  }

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