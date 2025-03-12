#include "flutter/lib/foundation/service_extensions.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/painting/binding.h"
#include "flutter/lib/rendering/binding.h"
#include "flutter/lib/rendering/rendering_tester.h"
#include "flutter/shell/common/shell_test.h"
#include "flutter/shell/common/thread_host.h"
#include "flutter/testing/testing.h"

#include <gtest/gtest.h>
#include <any>
#include <future>
#include <map>
#include <memory>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

namespace keels {
class TestServiceExtensionsBinding : public TestDefaultBinaryMessengerBinding,
                                     public PaintingBinding,
                                     public RendererBinding {
 public:
  static TestServiceExtensionsBinding& getInstance() {
    static std::unique_ptr<TestServiceExtensionsBinding> instance;
    if (!instance) {
      instance = std::make_unique<TestServiceExtensionsBinding>();
      instance->initInstances();
      instance->initServiceExtensions();
    }
    return *instance;
  }

  void initInstances() override { BindingBase::initInstances(); }

  void initServiceExtensions() override {
    BindingBase::initServiceExtensions();
    // TODO Refactor the Binding class.
    // SchedulerBinding::initServiceExtensions();
    // ServicesBinding::initServiceExtensions();
    // RendererBinding::initServiceExtensions();
  }

  void registerServiceExtension(
      const std::string& name,
      const ServiceExtensionCallback& callback) override {
    EXPECT_EQ(extensions.count(name), static_cast<size_t>(0));
    extensions[name] = callback;
  }

  void postEvent(const std::string& eventKind,
                 const std::map<std::string, std::string>& eventData) override {
    getEventsDispatched(eventKind).push_back(eventData);
  }

  std::future<void> performReassemble() override {
    reassembled += 1;
    pendingReassemble = true;
    return BindingBase::performReassemble();
  }

  void scheduleFrame() {
    ensureFrameCallbacksRegistered();
    frameScheduled = true;
  }

  void scheduleForcedFrame() { EXPECT_FALSE(true); }

  void scheduleWarmUpFrame() {
    EXPECT_TRUE(pendingReassemble);
    pendingReassemble = false;
  }

  std::vector<std::map<std::string, std::string>> getEventsDispatched(
      const std::string& eventKind) {
    if (eventsDispatched.count(eventKind) == 0) {
      eventsDispatched[eventKind] =
          std::vector<std::map<std::string, std::string>>{};
    }
    return eventsDispatched[eventKind];
  }

  std::vector<std::map<std::string, std::string>>
  getServiceExtensionStateChangedEvents(const std::string& extensionName) {
    auto events = getEventsDispatched("Flutter.ServiceExtensionStateChanged");
    std::vector<std::map<std::string, std::string>> result;
    std::copy_if(events.begin(), events.end(), std::back_inserter(result),
                 [&](const auto& event) {
                   return event.count("extension") > 0 &&
                          event.at("extension") == extensionName;
                 });
    return result;
  }

  std::future<std::map<std::string, std::string>> testExtension(
      const std::string& name,
      const std::map<std::string, std::string>& arguments) {
    EXPECT_TRUE(extensions.count(name) > 0);
    if (extensions.count(name) > 0) {
      auto callback = extensions.at(name);
      EXPECT_TRUE(callback);
      if (callback) {
        return callback(arguments);
      }
    }
    return std::async(std::launch::async,
                      []() { return std::map<std::string, std::string>(); });
  }

  std::future<void> doFrame() {
    return std::async(std::launch::async, [this]() -> void {
      frameScheduled = false;
      auto beginFrameCallback = this->getPlatformDispatcher().onBeginFrame();
      if (beginFrameCallback) {
        beginFrameCallback(Duration::Zero());
      }

      flushMicrotasks().wait();

      auto drawFrameCallback = this->getPlatformDispatcher().onDrawFrame();
      if (drawFrameCallback) {
        drawFrameCallback();
      }

      auto timingsFrameCallback =
          this->getPlatformDispatcher().onReportTimings();
      if (timingsFrameCallback) {
        timingsFrameCallback(std::vector<FrameTiming>{});
      }
    });
  }

  std::future<void> flushMicrotasks() {
    std::promise<void> promise;
    promise.set_value();
    // std::thread([&promise] { promise.set_value(); }).detach();
    return promise.get_future();
  }

  std::map<std::string, ServiceExtensionCallback> extensions = {};

  std::map<std::string, std::vector<std::map<std::string, std::string>>>
      eventsDispatched = {};

  int64_t reassembled = 0;

  bool pendingReassemble = false;

  bool frameScheduled = false;
};

}  // namespace keels

using namespace keels;

class ServiceExtensionsTest : public ::flutter::testing::ShellTest {};

std::unordered_set<std::string> testedExtensions = {};
std::vector<std::optional<std::string>> console = {};
PipelineOwner owner;

TestServiceExtensionsBinding& binding =
    TestServiceExtensionsBinding::getInstance();

std::future<std::map<std::string, std::string>> hasReassemble(
    std::future<std::map<std::string, std::string>> pendingResult) {
  bool completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });

  EXPECT_FALSE(binding.frameScheduled);
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);
  binding.flushMicrotasks().wait();
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  return pendingResult;
}

TEST_F(ServiceExtensionsTest, DebugDumpRenderTree) {
  binding.doFrame().wait();
  auto future = binding.testExtension("debugDumpRenderTree",
                                      std::map<std::string, std::string>{});
  auto result = future.get();

  std::regex pattern(
      R"(^RenderView#[0-9a-f]{5}\n)"
      R"(   debug mode enabled - [a-zA-Z]+\n)"
      R"(   view size: Size\(2400.0, 1800.0\) \(in physical pixels\)\n)"
      R"(   device pixel ratio: 3.0 \(physical pixels per logical pixel\)\n)"
      R"(   configuration: BoxConstraints\(w=800.0, h=600.0\) at 3.0x \(in\n)"
      R"(     logical pixels\)\n$)");

  auto it = result.find("data");
  if (it != result.end()) {
    EXPECT_TRUE(std::regex_search(it->second, pattern));
  } else {
    EXPECT_TRUE(it != result.end());
  }

  testedExtensions.insert("debugDumpRenderTree");
  EXPECT_TRUE(true);
}

TEST_F(ServiceExtensionsTest, DebugDumpLayerTree) {
  binding.doFrame().wait();
  auto future = binding.testExtension("debugDumpLayerTree",
                                      std::map<std::string, std::string>{});
  auto result = future.get();
  std::regex pattern(
      R"(^TransformLayer#[0-9a-f]{5}\n)"
      R"(   owner: RenderView#[0-9a-f]{5}\n)"
      R"(   creator: RenderView\n)"
      R"(   engine layer: (TransformEngineLayer|PersistedTransform)#[0-9a-f]{5}\n)"
      R"(   handles: 1\n)"
      R"(   offset: Offset\(0.0, 0.0\)\n)"
      R"(   transform:\n)"
      R"(     [0] 3.0,0.0,0.0,0.0\n)"
      R"(     [1] 0.0,3.0,0.0,0.0\n)"
      R"(     [2] 0.0,0.0,1.0,0.0\n)"
      R"(     [3] 0.0,0.0,0.0,1.0\n)"
      R"(     [3] 0.0,0.0,0.0,1.0\n$)");
  auto it = result.find("data");
  if (it != result.end()) {
    EXPECT_TRUE(std::regex_search(it->second, pattern));
  } else {
    EXPECT_TRUE(it != result.end());
  }

  testedExtensions.insert("debugDumpLayerTree");
}

TEST_F(ServiceExtensionsTest, DebugDumpSemanticsTreeInTraversalOrder) {
  binding.doFrame().wait();
  auto future = binding.testExtension("debugDumpSemanticsTreeInTraversalOrder",
                                      std::map<std::string, std::string>{});
  auto result = future.get();
  std::regex pattern(
      R"(Semantics not generated for RenderView#[0-9a-f]{5}.\n)"
      R"(For performance reasons, the framework only generates semantics when asked to do so by the platform.\n)"
      R"(Usually, platforms only ask for semantics when assistive technologies \(like screen readers\) are running.\n)"
      R"(To generate semantics, try turning on an assistive technology \(like VoiceOver or TalkBack\) on your device.)");
  auto it = result.find("data");
  if (it != result.end()) {
    EXPECT_TRUE(std::regex_search(it->second, pattern));
  } else {
    EXPECT_TRUE(it != result.end());
  }

  testedExtensions.insert("debugDumpSemanticsTreeInTraversalOrder");
}

TEST_F(ServiceExtensionsTest, DebugDumpSemanticsTreeInInverseHitTestOrder) {
  binding.doFrame().wait();
  auto future =
      binding.testExtension("debugDumpSemanticsTreeInInverseHitTestOrder",
                            std::map<std::string, std::string>{});
  auto result = future.get();
  std::regex pattern(
      R"(Semantics not generated for RenderView#[0-9a-f]{5}.\n)"
      R"(For performance reasons, the framework only generates semantics when asked to do so by the platform.\n)"
      R"(Usually, platforms only ask for semantics when assistive technologies \(like screen readers\) are running.\n)"
      R"(To generate semantics, try turning on an assistive technology \(like VoiceOver or TalkBack\) on your device.)");
  auto it = result.find("data");
  if (it != result.end()) {
    EXPECT_TRUE(std::regex_search(it->second, pattern));
  } else {
    EXPECT_TRUE(it != result.end());
  }

  testedExtensions.insert("debugDumpSemanticsTreeInInverseHitTestOrder");
}

TEST_F(ServiceExtensionsTest, DebugPaint) {
  std::vector<std::map<std::string, std::string>> extensionChangedEvents =
      binding.getServiceExtensionStateChangedEvents("ext.flutter.debugPaint");
  std::map<std::string, std::string> extensionChangedEvent;
  std::map<std::string, std::string> result;
  std::future<std::map<std::string, std::string>> pendingResult;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  auto future =
      binding.testExtension("debugPaint", std::map<std::string, std::string>{});
  result = future.get();
  auto it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "false");
  } else {
    EXPECT_TRUE(it != result.end());
  }

  EXPECT_TRUE(extensionChangedEvents.empty());
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugPaint", std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;

  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });

  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);

  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);

  result = pendingResult.get();
  it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "true");
  } else {
    EXPECT_TRUE(it != result.end());
  }

  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(1));
  extensionChangedEvent = extensionChangedEvents.back();

  it = extensionChangedEvent.find("extension");
  if (it != extensionChangedEvent.end()) {
    EXPECT_EQ(it->second, "ext.flutter.debugPaint");
  } else {
    EXPECT_TRUE(it != extensionChangedEvent.end());
  }

  it = extensionChangedEvent.find("value");
  if (it != extensionChangedEvent.end()) {
    EXPECT_EQ(it->second, "true");
  } else {
    EXPECT_TRUE(it != extensionChangedEvent.end());
  }

  result =
      binding.testExtension("debugPaint", std::map<std::string, std::string>{})
          .get();
  it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "true");
  } else {
    EXPECT_TRUE(it != result.end());
  }

  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(1));
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugPaint", std::map<std::string, std::string>{{"enabled", "true"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);

  result = pendingResult.get();
  it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "false");
  } else {
    EXPECT_TRUE(it != result.end());
  }
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(2));
  extensionChangedEvent = extensionChangedEvents.back();

  it = extensionChangedEvent.find("extension");
  if (it != extensionChangedEvent.end()) {
    EXPECT_EQ(it->second, "ext.flutter.debugPaint");
  } else {
    EXPECT_TRUE(it != extensionChangedEvent.end());
  }

  it = extensionChangedEvent.find("value");
  if (it != extensionChangedEvent.end()) {
    EXPECT_EQ(it->second, "false");
  } else {
    EXPECT_TRUE(it != extensionChangedEvent.end());
  }

  result =
      binding.testExtension("debugPaint", std::map<std::string, std::string>{})
          .get();
  it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "false");
  } else {
    EXPECT_TRUE(it != result.end());
  }

  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(2));
  EXPECT_FALSE(binding.frameScheduled);
  testedExtensions.insert("debugPaint");
}

TEST_F(ServiceExtensionsTest, DebugPaintBaselinesEnabled) {
  std::map<std::string, std::string> result;
  std::future<std::map<std::string, std::string>> pendingResult;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);
  pendingResult = binding.testExtension("debugPaintBaselinesEnabled",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();

  auto it = result.find("enabled");
  if (it != result.end()) {
    EXPECT_EQ(it->second, "false");
  } else {
    EXPECT_TRUE(it != result.end());
  }
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugPaintBaselinesEnabled",
      std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });

  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);

  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);

  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("debugPaintBaselinesEnabled",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugPaintBaselinesEnabled",
      std::map<std::string, std::string>{{"enabled", "false"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);

  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("debugPaintBaselinesEnabled",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("debugPaintBaselinesEnabled");
}

TEST_F(ServiceExtensionsTest, InvertOversizedImages) {
  std::map<std::string, std::string> result;
  std::future<std::map<std::string, std::string>> pendingResult;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("invertOversizedImages",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "invertOversizedImages",
      std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });

  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);

  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);

  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("invertOversizedImages",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "invertOversizedImages",
      std::map<std::string, std::string>{{"enabled", "false"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("invertOversizedImages",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("invertOversizedImages");
}

TEST_F(ServiceExtensionsTest, ProfileRenderObjectPaints) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("profileRenderObjectPaints",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension(
      "profileRenderObjectPaints",
      std::map<std::string, std::string>{{"enabled", "true"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("profileRenderObjectPaints",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension(
      "profileRenderObjectPaints",
      std::map<std::string, std::string>{{"enabled", "false"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("profileRenderObjectPaints",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("profileRenderObjectPaints");
}

TEST_F(ServiceExtensionsTest, ProfileRenderObjectLayouts) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("profileRenderObjectLayouts",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension(
      "profileRenderObjectLayouts",
      std::map<std::string, std::string>{{"enabled", "true"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("profileRenderObjectLayouts",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension(
      "profileRenderObjectLayouts",
      std::map<std::string, std::string>{{"enabled", "false"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("profileRenderObjectLayouts",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("profileRenderObjectLayouts");
}

TEST_F(ServiceExtensionsTest, ProfilePlatformChannels) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  pendingResult = binding.testExtension("profilePlatformChannels",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension(
      "profilePlatformChannels",
      std::map<std::string, std::string>{{"enabled", "true"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("profilePlatformChannels",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension(
      "profilePlatformChannels",
      std::map<std::string, std::string>{{"enabled", "false"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("profilePlatformChannels",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  testedExtensions.insert("profilePlatformChannels");
}

TEST_F(ServiceExtensionsTest, Exit) {
  EXPECT_EQ(binding.extensions.count("exit"), true);
  testedExtensions.insert("exit");
}

TEST_F(ServiceExtensionsTest, PlatformOverride) {
  std::vector<std::map<std::string, std::string>> extensionChangedEvents =
      binding.getServiceExtensionStateChangedEvents(
          "ext.flutter.platformOverride");
  std::map<std::string, std::string> extensionChangedEvent;
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  EXPECT_EQ(binding.reassembled, 0);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Android);

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride", std::map<std::string, std::string>{}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "android");
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Android);
  EXPECT_TRUE(extensionChangedEvents.empty());

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "iOS"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "iOS");
  EXPECT_EQ(binding.reassembled, 1);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::IOS);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(1));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "iOS");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "macOS"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "macOS");
  EXPECT_EQ(binding.reassembled, 2);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::MacOS);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(2));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "macOS");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "android"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "android");
  EXPECT_EQ(binding.reassembled, 3);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Android);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(3));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "android");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "fuchsia"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "fuchsia");
  EXPECT_EQ(binding.reassembled, 4);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Fuchsia);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(4));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "fuchsia");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "default"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "android");
  EXPECT_EQ(binding.reassembled, 5);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Android);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(5));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "android");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "iOS"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "iOS");
  EXPECT_EQ(binding.reassembled, 6);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::IOS);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(6));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "iOS");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "linux"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "linux");
  EXPECT_EQ(binding.reassembled, 7);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Linux);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(7));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "linux");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "windows"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "windows");
  EXPECT_EQ(binding.reassembled, 8);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Windows);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(8));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "windows");

  pendingResult = hasReassemble(binding.testExtension(
      "platformOverride",
      std::map<std::string, std::string>{{"value", "bogus"}}));
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "android");
  EXPECT_EQ(binding.reassembled, 9);
  EXPECT_EQ(getDefaultTargetPlatform(), TargetPlatform::Android);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(9));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(extensionChangedEvent.count("extension") > 0 &&
              extensionChangedEvent.at("extension") ==
                  "ext.flutter.platformOverride");
  EXPECT_TRUE(extensionChangedEvent.count("value") > 0 &&
              extensionChangedEvent.at("value") == "android");

  binding.reassembled = 0;

  testedExtensions.insert("platformOverride");
}

TEST_F(ServiceExtensionsTest, RepaintRainbow) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("repaintRainbow",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("repaintRainbow",
                                        std::map<std::string, std::string>{});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("repaintRainbow",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "repaintRainbow",
      std::map<std::string, std::string>{{"enabled", "false"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_FALSE(completed);
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("repaintRainbow",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("repaintRainbow");
}

TEST_F(ServiceExtensionsTest, DebugDisableClipLayers) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("debugDisableClipLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisableClipLayers",
      std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("debugDisableClipLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisableClipLayers",
      std::map<std::string, std::string>{{"enabled", "false"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("debugDisableClipLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("debugDisableClipLayers");
}

TEST_F(ServiceExtensionsTest, DebugDisablePhysicalShapeLayers) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("debugDisablePhysicalShapeLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisablePhysicalShapeLayers",
      std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("debugDisablePhysicalShapeLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("debugDisablePhysicalShapeLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisablePhysicalShapeLayers",
      std::map<std::string, std::string>{{"enabled", "false"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("debugDisablePhysicalShapeLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("debugDisablePhysicalShapeLayers");
}

TEST_F(ServiceExtensionsTest, DebugDisableOpacityLayers) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  bool completed;

  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension("debugDisableOpacityLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisableOpacityLayers",
      std::map<std::string, std::string>{{"enabled", "true"}});
  completed = false;
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");

  pendingResult = binding.testExtension("debugDisableOpacityLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "true");
  EXPECT_FALSE(binding.frameScheduled);

  pendingResult = binding.testExtension(
      "debugDisableOpacityLayers",
      std::map<std::string, std::string>{{"enabled", "false"}});
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  binding.doFrame().wait();
  EXPECT_FALSE(binding.frameScheduled);
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");

  pendingResult = binding.testExtension("debugDisableOpacityLayers",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("enabled") > 0 && result.at("enabled") == "false");
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("debugDisableOpacityLayers");
}

TEST_F(ServiceExtensionsTest, Reassemble) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  bool completed;

  completed = false;

  EXPECT_EQ(binding.reassembled, 0);

  pendingResult =
      binding.testExtension("reassemble", std::map<std::string, std::string>{});
  std::async(std::launch::async, [&]() {
    pendingResult.wait();
    completed = true;
  });
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(binding.frameScheduled);
  EXPECT_FALSE(completed);
  binding.flushMicrotasks().wait();
  binding.doFrame().wait();
  binding.flushMicrotasks().wait();
  EXPECT_TRUE(completed);
  EXPECT_FALSE(binding.frameScheduled);

  result = pendingResult.get();
  EXPECT_EQ(result.empty(), true);
  EXPECT_EQ(binding.reassembled, 1);
  binding.reassembled = 0;

  testedExtensions.insert("reassemble");
}

TEST_F(ServiceExtensionsTest, TimeDilation) {
  std::vector<std::map<std::string, std::string>> extensionChangedEvents =
      binding.getServiceExtensionStateChangedEvents("ext.flutter.timeDilation");
  std::map<std::string, std::string> extensionChangedEvent;
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;
  EXPECT_FALSE(binding.frameScheduled);
  EXPECT_EQ(getTimeDilation(), 1.0);

  pendingResult = binding.testExtension("timeDilation",
                                        std::map<std::string,
                                        std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("timeDilation") > 0 &&
              result.at("timeDilation") == "1.0");
  EXPECT_EQ(getTimeDilation(), 1.0);
  EXPECT_TRUE(extensionChangedEvents.empty());

  pendingResult = binding.testExtension(
      "timeDilation",
      std::map<std::string, std::string>{{"timeDilation", "100.0"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("timeDilation") > 0 &&
              result.at("timeDilation") == "100.0");
  EXPECT_EQ(getTimeDilation(), 100.0);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(1));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(result.count("extension") > 0 &&
              result.at("extension") == "ext.flutter.timeDilation");
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "100.0");

  pendingResult = binding.testExtension("timeDilation",
                                        std::map<std::string,
                                        std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("timeDilation") > 0 &&
              result.at("timeDilation") == "100.0");
  EXPECT_EQ(getTimeDilation(), 100.0);
  EXPECT_EQ(result.size(), static_cast<size_t>(1));

  pendingResult = binding.testExtension(
      "timeDilation",
      std::map<std::string, std::string>{{"timeDilation", "1.0"}});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("timeDilation") > 0 &&
              result.at("timeDilation") == "1.0");
  EXPECT_EQ(getTimeDilation(), 1.0);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(2));
  extensionChangedEvent = extensionChangedEvents.back();
  EXPECT_TRUE(result.count("extension") > 0 &&
              result.at("extension") == "ext.flutter.timeDilation");
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "1.0");

  pendingResult = binding.testExtension("timeDilation",
                                        std::map<std::string,
                                        std::string>{});
  result = pendingResult.get();
  EXPECT_EQ(result.size(), static_cast<size_t>(1));
  EXPECT_TRUE(result.count("timeDilation") > 0 &&
              result.at("timeDilation") == "1.0");
  EXPECT_EQ(getTimeDilation(), 1.0);
  EXPECT_EQ(extensionChangedEvents.size(), static_cast<size_t>(2));
  EXPECT_FALSE(binding.frameScheduled);

  testedExtensions.insert("timeDilation");
}

TEST_F(ServiceExtensionsTest, BrightnessOverride) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  pendingResult = binding.testExtension("brightnessOverride",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 &&
              result.at("value") == "Brightness.light");

  testedExtensions.insert("brightnessOverride");
}

TEST_F(ServiceExtensionsTest, ActiveDevToolsServerAddress) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  pendingResult = binding.testExtension("activeDevToolsServerAddress",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "");

  pendingResult = binding.testExtension(
      "activeDevToolsServerAddress",
      std::map<std::string, std::string>{{"value", "http://127.0.0.1:9101"}});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 &&
              result.at("value") == "http://127.0.0.1:9101");

  pendingResult = binding.testExtension(
      "activeDevToolsServerAddress",
      std::map<std::string, std::string>{{"value", "http://127.0.0.1:9102"}});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 &&
              result.at("value") == "http://127.0.0.1:9102");

  testedExtensions.insert("activeDevToolsServerAddress");
}

TEST_F(ServiceExtensionsTest, ConnectedVmServiceUri) {
  std::future<std::map<std::string, std::string>> pendingResult;
  std::map<std::string, std::string> result;

  pendingResult = binding.testExtension("connectedVmServiceUri",
                                        std::map<std::string, std::string>{});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 && result.at("value") == "");

  pendingResult = binding.testExtension(
      "connectedVmServiceUri",
      std::map<std::string, std::string>{
          {"value", "http://127.0.0.1:54669/kMUMseKAnog=/"}});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 &&
              result.at("value") == "http://127.0.0.1:54669/kMUMseKAnog=/");

  pendingResult = binding.testExtension(
      "connectedVmServiceUri",
      std::map<std::string, std::string>{
          {"value", "http://127.0.0.1:54000/kMUMseKAnog=/"}});
  result = pendingResult.get();
  EXPECT_TRUE(result.count("value") > 0 &&
              result.at("value") == "http://127.0.0.1:54000/kMUMseKAnog=/");

  testedExtensions.insert("connectedVmServiceUri");
}