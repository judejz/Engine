#include "binding.h"

namespace keels {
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
    void SemanticsBinding::handleSemanticsActionEvent(const SemanticsActionEvent& action) {}

    // Perform Semantics Action (must be implemented in subclass)
    void SemanticsBinding::performSemanticsAction(const SemanticsActionEvent& action) {}

    // Get accessibility features
    const AccessibilityFeatures& SemanticsBinding::getAccessibilityFeatures() const {
        return accessibilityFeatures_;
    }

    void SemanticsBinding::handleAccessibilityFeaturesChanged() {
        // TODO 待适配 platformDispatcher.accessibilityFeatures
        accessibilityFeatures_ = AccessibilityFeatures();
    }

    bool SemanticsBinding::semanticsEnabled() const {
        if (semanticsEnabledFlag_ != (outstandingHandles_ > 0)) {
            std::cerr << "Assertion failed: semanticsEnabled inconsistency" << std::endl;
        }
        return semanticsEnabledFlag_;
    }

    void SemanticsBinding::addSemanticsEnabledListener(std::function<void()> listener) {
        semanticsEnabledListeners_.push_back(listener);
    }

    void SemanticsBinding::setSemanticsEnabled(bool enabled) {
        semanticsEnabledFlag_ = enabled;
        for (auto& listener : semanticsEnabledListeners_) {
            listener();
        }
    }

    int SemanticsBinding::outstandingHandles() const {
        return outstandingHandles_;
    }

    SemanticsBinding::SemanticsHandle::SemanticsHandle(std::function<void()> onDispose)
        : onDispose_(onDispose) {}

    void SemanticsBinding::SemanticsHandle::dispose() {
        if (onDispose_) {
            onDispose_();
        }
    }
}