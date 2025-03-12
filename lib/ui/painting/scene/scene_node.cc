// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/scene/scene_node.h"

#include <memory>
#include <sstream>

#include "flutter/assets/asset_manager.h"
#include "flutter/fml/make_copyable.h"
#include "flutter/fml/trace_event.h"
#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/dart_wrapper.h"
#include "flutter/lib/ui/experiments/scene.h"
#include "flutter/lib/ui/painting.h"
#include "flutter/lib/ui/painting/scene/scene_shader.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/ui_dart_state.h"
#include "flutter/lib/ui/window/platform_configuration.h"
#include "impeller/geometry/matrix.h"
#include "impeller/scene/animation/property_resolver.h"

#include "third_party/tonic/converter/dart_converter.h"
#include "third_party/tonic/dart_args.h"
#include "third_party/tonic/dart_binding_macros.h"
#include "third_party/tonic/dart_library_natives.h"
#include "third_party/tonic/typed_data/typed_list.h"

namespace flutter {

IMPLEMENT_WRAPPERTYPEINFO(ui, SceneNode);

fml::RefPtr<SceneNode> SceneNode::Create() {
  return fml::MakeRefCounted<SceneNode>();
}

std::string SceneNode::initFromAsset(
    const std::string& asset_name,
    std::function<void()> completion_callback_handle) {
  FML_TRACE_EVENT("flutter", "SceneNode::initFromAsset", "asset", asset_name);

  auto& instance = ::keels::PlatformDispatcher::instance();
  auto context = instance.context();
  if (!::keels::_impellerEnabled) {
    return "3D scenes require the Impeller rendering backend to be enabled.";
  }

  std::shared_ptr<AssetManager> asset_manager =
      instance.platformConfiguration()->client()->GetAssetManager();
  std::unique_ptr<fml::Mapping> data = asset_manager->GetAsMapping(asset_name);
  if (data == nullptr) {
    return std::string("Asset '") + asset_name + std::string("' not found.");
  }

  auto& task_runners = context->task_runners;

  std::promise<std::shared_ptr<impeller::Context>> context_promise;
  auto impeller_context_promise = context_promise.get_future();
  task_runners.GetIOTaskRunner()->PostTask(
      fml::MakeCopyable([promise = std::move(context_promise),
                         io_manager = context->io_manager]() mutable {
        promise.set_value(io_manager ? io_manager->GetImpellerContext()
                                     : nullptr);
      }));

  auto ui_task = fml::MakeCopyable(
      [this, callback = std::move(completion_callback_handle)](
          std::shared_ptr<impeller::scene::Node> node) mutable {
        node_ = std::move(node);
      });

  task_runners.GetRasterTaskRunner()->PostTask(
      fml::MakeCopyable([ui_task = std::move(ui_task), task_runners,
                         impeller_context = impeller_context_promise.get(),
                         data = std::move(data)]() {
        auto node = impeller::scene::Node::MakeFromFlatbuffer(
            *data, *impeller_context->GetResourceAllocator());

        task_runners.GetUITaskRunner()->PostTask(
            [ui_task, node = std::move(node)]() { ui_task(node); });
      }));

  return "";
}

static impeller::Matrix ToMatrix(const std::vector<double>& matrix4) {
  return impeller::Matrix(static_cast<impeller::Scalar>(matrix4[0]),
                          static_cast<impeller::Scalar>(matrix4[1]),
                          static_cast<impeller::Scalar>(matrix4[2]),
                          static_cast<impeller::Scalar>(matrix4[3]),
                          static_cast<impeller::Scalar>(matrix4[4]),
                          static_cast<impeller::Scalar>(matrix4[5]),
                          static_cast<impeller::Scalar>(matrix4[6]),
                          static_cast<impeller::Scalar>(matrix4[7]),
                          static_cast<impeller::Scalar>(matrix4[8]),
                          static_cast<impeller::Scalar>(matrix4[9]),
                          static_cast<impeller::Scalar>(matrix4[10]),
                          static_cast<impeller::Scalar>(matrix4[11]),
                          static_cast<impeller::Scalar>(matrix4[12]),
                          static_cast<impeller::Scalar>(matrix4[13]),
                          static_cast<impeller::Scalar>(matrix4[14]),
                          static_cast<impeller::Scalar>(matrix4[15]));
}

void SceneNode::initFromTransform(const std::vector<double>& matrix4) {
  node_ = std::make_shared<impeller::scene::Node>();
  node_->SetLocalTransform(ToMatrix(matrix4));
}

void SceneNode::AddChild(fml::RefPtr<SceneNode> sceneNode) {
  if (!node_) {
    return;
  }
  node_->AddChild(sceneNode->node_);
  children_.push_back(sceneNode);
}

void SceneNode::SetTransform(const std::vector<double>& matrix4) {
  impeller::scene::Node::MutationLog::SetTransformEntry entry = {
      ToMatrix(matrix4)};
  node_->AddMutation(entry);
}

void SceneNode::SetAnimationState(const std::string& animation_name,
                                  bool playing,
                                  bool loop,
                                  double weight,
                                  double time_scale) {
  impeller::scene::Node::MutationLog::SetAnimationStateEntry entry = {
      .animation_name = animation_name,
      .playing = playing,
      .loop = loop,
      .weight = static_cast<float>(weight),
      .time_scale = static_cast<float>(time_scale),
  };
  node_->AddMutation(entry);
}

void SceneNode::SeekAnimation(const std::string& animation_name, double time) {
  impeller::scene::Node::MutationLog::SeekAnimationEntry entry = {
      .animation_name = animation_name,
      .time = static_cast<float>(time),
  };
  node_->AddMutation(entry);
}

SceneNode::SceneNode() = default;

SceneNode::~SceneNode() = default;

std::unordered_map<std::string, std::weak_ptr<::keels::SceneNodeValue>>
    SceneNode::_ipsceneRegistry = {};

std::shared_ptr<::keels::SceneNodeValue> SceneNode::fromAsset(
    const std::string& assetKey) {
  std::string encodedKey = ::keels::ImmutableBuffer::urlEncode(assetKey);

  auto it = _ipsceneRegistry.find(encodedKey);
  if (it != _ipsceneRegistry.end()) {
    if (auto existingValue = it->second.lock()) {
      return existingValue;
    }
  }

  auto sceneNode = SceneNode::Create();
  std::promise<fml::RefPtr<SceneNode>> promise;
  std::future<fml::RefPtr<SceneNode>> future = promise.get_future();
  std::thread([&sceneNode, assetKey, &promise]() {
    std::string error = sceneNode->initFromAsset(assetKey, []() {});
    if (error.empty()) {
      promise.set_value(sceneNode);
    } else {
      promise.set_value(nullptr);
    }
  }).detach();

  auto result = std::make_shared<::keels::SceneNodeValue>(
      ::keels::SceneNodeValue::fromFuture(std::move(future)));
  _ipsceneRegistry[encodedKey] = result;
  return result;
}

::keels::SceneNodeValue SceneNode::fromTransform(
    const std::vector<double> matrix4) {
  auto sceneNode = SceneNode::Create();
  sceneNode->initFromTransform(matrix4);
  return ::keels::SceneNodeValue::fromValue(sceneNode);
}

std::future<void> SceneNode::_reinitializeScene(const std::string& assetKey) {
  auto sceneRef = _ipsceneRegistry.find(assetKey);
  if (sceneRef == _ipsceneRegistry.end()) {
    return ::keels::CapsuleFuture::PostTask([]() {});
  }

  auto sceneNodeValue = sceneRef->second.lock();
  if (!sceneNodeValue) {
    return ::keels::CapsuleFuture::PostTask([]() {});
  }

  auto sceneNode = sceneNodeValue->_future.get();
  auto fn = [&sceneNode, &assetKey]() {
    std::promise<void> promise;
    std::future<void> future = promise.get_future();
    std::string error = sceneNode->initFromAsset(
        assetKey, [&promise]() { promise.set_value(); });
    if (!error.empty()) {
      promise.set_exception(std::make_exception_ptr(std::runtime_error(error)));
    }
    return future.get();
  };
  return ::keels::CapsuleFuture::PostTask(fn);
}

}  // namespace flutter
