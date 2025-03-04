#ifndef KEELS_LIB_UI_PLUGINS_H_
#define KEELS_LIB_UI_PLUGINS_H_

#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <unordered_map>

namespace keels {
using CallbackPtr = shared_ptr<std::function<void()>>; 

struct CallbackHasher {
  size_t operator()(const std::function<void()>& callback) const {
    return std::hash<void*>()(callback);
  }
};

struct CallbackEqual {
  bool operator()(const CallbackPtr& lhs, const CallbackPtr& rhs) const {
    return lhs == rhs;
  }
};

class CallbackHandle {
 public:
  explicit CallbackHandle(int handle) : _handle(handle) {}

  static CallbackHandle fromRawHandle(int handle);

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
  // TODO: dart.Function can't realize in C++
  static std::unordered_map<CallbackPtr,
                            std::shared_ptr<::keels::CallbackHandle>,
                            CallbackHasher,
                            CallbackEqual>
      _forwardCache;
  static std::unordered_map<CallbackHandle,
                            std::shared_ptr<CallbackPtr>,
                            CallbackHandle::Hash>
      _backwardCache;

  static std::shared_ptr<CallbackHandle> getCallbackHandle(
      const CallbackPtr& callback);

  static std::shared_ptr<CallbackPtr> getCallbackFromHandle(
      const CallbackHandle& handle);
};
}  // namespace keels
#endif