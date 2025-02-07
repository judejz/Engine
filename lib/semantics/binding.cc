#include "binding.h"

namespace keels {
    // copyWith 方法
    SemanticsActionEvent SemanticsActionEvent::copyWith(std::optional<std::any> arguments) const {
        SemanticsActionEvent newEvent;
        newEvent.arguments = arguments ? arguments : this->arguments;
        return newEvent;
    }

    // Static member initialization
    SemanticsBinding*   SemanticsBinding::instance_ = nullptr;

    // Constructor
    SemanticsBinding::SemanticsBinding()
        : accessibilityFeatures_(), // TODO 待适配，默认构造 AccessibilityFeatures 对象
          outstandingHandles_(0),
          semanticsEnabledFlag_(false) {}

    // Singleton instance getter
    SemanticsBinding& SemanticsBinding::instance() {
        // TODO 待适配源码： BindingBase.checkInstance(_instance)，foundation\binding.dart
        if (instance_ == nullptr) {
            instance_ = new SemanticsBinding();
        }
        return *instance_;
    }

    // Initialize instances and set up platform dispatcher
    void SemanticsBinding::initInstances() {
        // TODO platformDispatcher相关的配置怎么适配
        semanticsEnabledFlag_ = false;
        handleSemanticsEnabledChanged();
    }

    void SemanticsBinding::handleSemanticsEnabledChanged() {

    }

    // Handle Semantics Action Event
    void SemanticsBinding::handleSemanticsActionEvent(const SemanticsActionEvent& action) {
         // TODO 暂未cover
    //    auto arguments = action.arguments;
    //    if (auto byteData = std::dynamic_pointer_cast<std::vector<char>>(arguments)) {
    //        // TODO services/message_codecs.dart的decodeMessage
    //        auto decodedArguments = decodeMessage(*byteData);
    //        SemanticsActionEvent decodedAction = action.copyWith(decodedArguments);
    //        performSemanticsAction(decodedAction);
    //    } else {
    //        // 如果 arguments 不是 ByteData 类型，直接使用原始 action
    //        performSemanticsAction(action);
    //    }
    }

    // Perform Semantics Action (must be implemented in subclass)
    void SemanticsBinding::performSemanticsAction(const SemanticsActionEvent& action) {}

    // Get accessibility features
    const AccessibilityFeatures& SemanticsBinding::getAccessibilityFeatures() const {
        return accessibilityFeatures_;
    }

    // Handle accessibility features changed
    void SemanticsBinding::handleAccessibilityFeaturesChanged() {
        // TODO 待适配 platformDispatcher.accessibilityFeatures
        accessibilityFeatures_ = AccessibilityFeatures();
    }

    // Semantics Enabled
    bool SemanticsBinding::semanticsEnabled() const {
        // Assert-like check for consistency (not strictly necessary in C++)
        if (semanticsEnabledFlag_ != (outstandingHandles_ > 0)) {
            std::cerr << "Assertion failed: semanticsEnabled inconsistency" << std::endl;
        }
        return semanticsEnabledFlag_;
    }

    // Add listener to semanticsEnabled changes
    void SemanticsBinding::addSemanticsEnabledListener(std::function<void()> listener) {
        semanticsEnabledListeners_.push_back(listener);
    }

    // Set semanticsEnabled and notify listeners
    void SemanticsBinding::setSemanticsEnabled(bool enabled) {
        semanticsEnabledFlag_ = enabled;
        for (auto& listener : semanticsEnabledListeners_) {
            listener();  // Call each listener
        }
    }

    // Get outstanding handles count
    int SemanticsBinding::outstandingHandles() const {
        return outstandingHandles_;
    }

    // Semantics Handle Implementation
    SemanticsBinding::SemanticsHandle::SemanticsHandle(std::function<void()> onDispose)
        : onDispose_(onDispose) {}

    void SemanticsBinding::SemanticsHandle::dispose() {
        if (onDispose_) {
            onDispose_();
        }
    }

    // Cleanup the static instance on shutdown
    //SemanticsBinding::~SemanticsBinding() {
    //    delete instance_;
    //}

}