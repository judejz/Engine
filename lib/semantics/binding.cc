#include "binding.h"

namespace keels {
    // Constructor
    SemanticsBinding::SemanticsBinding()
        : accessibilityFeatures_(0), // TODO not correct，默认构造 AccessibilityFeatures 对象, from BindingBase
          outstandingHandles_(0),
          semanticsEnabledFlag_(false) {}

    // Singleton instance getter
    SemanticsBinding& SemanticsBinding::getInstance() {
        static std::unique_ptr<SemanticsBinding> instance;
        if (instance == nullptr) {
            instance = std::make_unique<SemanticsBinding>();
            instance->initInstances();
            instance->initServiceExtensions();
            *BindingBase::checkInstance(instance);
        }
        return *instance;
    }

    // Initialize instances and set up platform dispatcher
    void SemanticsBinding::initInstances() {
        // TODO platformDispatcher相关的配置怎么适配
        BindingBase::initInstances();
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
        // TODO not correct: platformDispatcher.accessibilityFeatures, from BindingBase
        accessibilityFeatures_ = AccessibilityFeatures(0);
    }

    bool SemanticsBinding::getDisableAnimations() {
        bool value = getAccessibilityFeatures().disableAnimations();
        if (debugSemanticsDisableAnimations.has_value()) {
            value = debugSemanticsDisableAnimations.value();
        }
        return value;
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

    void SemanticsBinding::removeSemanticsEnabledListener(std::function<void()> listener) {}

    void SemanticsBinding::setSemanticsEnabled(bool enabled) {
        semanticsEnabledFlag_ = enabled;
        for (auto& listener : semanticsEnabledListeners_) {
            listener();
        }
    }

    int SemanticsBinding::outstandingHandles() const {
        return outstandingHandles_;
    }

    SemanticsHandle::SemanticsHandle(std::function<void()> onDispose)
        : onDispose_(onDispose) {}

    void SemanticsHandle::dispose() {
        if (onDispose_) {
            onDispose_();
        }
    }

    bool SemanticsHandle::operator==(const SemanticsHandle& other) const {
        return this == &other;
    }
}