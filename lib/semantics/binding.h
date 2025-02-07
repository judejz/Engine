#ifndef BINDING_H
#define BINDING_H

#include <functional>
#include <memory>
#include <iostream>
#include <any>
#include <optional>
#include "bind_base.h"


namespace keels {
// TODO ui下面的，临时定义
class SemanticsActionEvent {
public:
    std::optional<std::any> arguments;

    // Simulate a copy function for SemanticsActionEvent (not fully implemented)
    SemanticsActionEvent copyWith(std::optional<std::any> arguments = nullptr) const;
private:

};

// TODO ui\windows.dart 暂时定义一个空的类
class AccessibilityFeatures {
public:
    // 默认构造函数
    AccessibilityFeatures() = default;

    // 默认析构函数
    ~AccessibilityFeatures() = default;
};

// BindingBase 在 foundation\binding.dart中
class SemanticsBinding : public BindingBase {
public:
    // Singleton instance
    static SemanticsBinding& instance();

    // Initializes instances and sets up platform dispatcher
    void initInstances() override;

    // Handle Semantics Action Event
    void handleSemanticsActionEvent(const SemanticsActionEvent& action);

    // Perform Semantics Action
    void performSemanticsAction(const SemanticsActionEvent& action);

    // Get accessibility features
    const AccessibilityFeatures& getAccessibilityFeatures() const;

    // Handle accessibility features change
    void handleAccessibilityFeaturesChanged();

    // TODO
    // Getter for semanticsEnabled
    bool semanticsEnabled() const;

    // Add a listener (callback) for when semanticsEnabled changes
    void addSemanticsEnabledListener(std::function<void()> listener);

    // Set semanticsEnabled
    void setSemanticsEnabled(bool enabled);

    // Get outstanding handles count
    int outstandingHandles() const;

private:
    SemanticsBinding();
    static SemanticsBinding* instance_;

    void handleSemanticsEnabledChanged();

    // 对应class定义
    AccessibilityFeatures accessibilityFeatures_;
    std::function<void()> semanticsEnabledListener_;
    int outstandingHandles_;

    // State variables
    bool semanticsEnabledFlag_;       // The current state of semanticsEnabled
    std::vector<std::function<void()>> semanticsEnabledListeners_; // List of listeners

    class SemanticsHandle {
    public:
        explicit SemanticsHandle(std::function<void()> onDispose);

        void dispose();
    private:
        std::function<void()> onDispose_;
    };

    std::unique_ptr<SemanticsHandle> semanticsHandle_;
};
}

#endif // BINDING_H
