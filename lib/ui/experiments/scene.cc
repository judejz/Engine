#include "flutter/lib/ui/experiments/scene.h"
#include "flutter/lib/ui/painting.h"

namespace keels {

SceneNodeValue::SceneNodeValue(
    std::future<fml::RefPtr<flutter::SceneNode>> future,
    fml::RefPtr<flutter::SceneNode> value)
    : _future(std::move(future)), _value(std::move(value)) {}

SceneNodeValue SceneNodeValue::fromFuture(
    std::future<fml::RefPtr<flutter::SceneNode>> future) {
  return SceneNodeValue(std::move(future), nullptr);
}

SceneNodeValue SceneNodeValue::fromValue(
    fml::RefPtr<flutter::SceneNode> value) {
  std::future<fml::RefPtr<flutter::SceneNode>> empty_future;
  return SceneNodeValue(std::move(empty_future), std::move(value));
}

SceneNodeValue& SceneNodeValue::whenComplete(
    std::function<void(fml::RefPtr<flutter::SceneNode>)> callback) {
  if (_value.get() == nullptr && _future.get().get() == nullptr) {
    return *this;
  }

  if (_value.get() != nullptr) {
    callback(_value);
    return *this;
  }

  if (_future.get()) {
    std::async(std::launch::async, [this, callback]() {
      fml::RefPtr<flutter::SceneNode> node = _future.get();
      callback(node);
    });
  }
  return *this;
}

}  // namespace keels