
#ifndef KEELS_LIB_UI_SCENE_H_
#define KEELS_LIB_UI_SCENE_H_

#include "flutter/lib/ui/painting/scene/scene_node.h"
#include "flutter/lib/ui/painting/scene/scene_shader.h"

namespace keels {

class SceneNodeValue {
 public:
  SceneNodeValue(std::future<fml::RefPtr<flutter::SceneNode>> sceneNodeFuture,
                 fml::RefPtr<flutter::SceneNode> value);

  static SceneNodeValue fromFuture(
      std::future<fml::RefPtr<flutter::SceneNode>> future);

  static SceneNodeValue fromValue(fml::RefPtr<flutter::SceneNode> value);

  std::future<fml::RefPtr<flutter::SceneNode>> _future;
  fml::RefPtr<flutter::SceneNode> _value;

  bool isComplete() { return _value.get() != nullptr; }

  SceneNodeValue& whenComplete(
      std::function<void(flutter::SceneNode*)> callback);
};

using SceneNode = ::flutter::SceneNode;
using SceneShader = ::flutter::SceneShader;

}  // namespace keels

#endif