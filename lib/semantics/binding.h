#ifndef FLUTTER_LIB_SEMANTICE_BINDING_H
#define FLUTTER_LIB_SEMANTICE_BINDING_H

#include <functional>
#include <memory>
#include <iostream>
#include <any>
#include <optional>
#include "flutter/lib/foundation/binding.h"
#include "flutter/lib/ui/window.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "debug.h"

namespace keels {

class SemanticsHandle {
public:
    explicit SemanticsHandle(std::function<void()> onDispose);
    void dispose();

    bool operator==(const SemanticsHandle& other) const;

private:
    std::function<void()> onDispose_;
};

class SemanticsBinding : public virtual BindingBase {
public:
    // Singleton instance
    static SemanticsBinding& getInstance();
    
    SemanticsBinding();

    // Initializes instances and sets up platform dispatcher
    void initInstances() override;

    // Perform Semantics Action
    void performSemanticsAction(const SemanticsActionEvent& action);

    // Get accessibility features
    const AccessibilityFeatures& getAccessibilityFeatures() const;

    // Handle accessibility features change
    void handleAccessibilityFeaturesChanged();

    // The platform is requesting that animations be disabled or simplified.
    bool getDisableAnimations();

    // TODO
    // Getter for semanticsEnabled
    bool semanticsEnabled() const;

    // Add a listener (callback) for when semanticsEnabled changes
    void addSemanticsEnabledListener(std::function<void()> listener);

    void removeSemanticsEnabledListener(std::function<void()> listener);

    // Set semanticsEnabled
    void setSemanticsEnabled(bool enabled);

    // Get outstanding handles count
    int outstandingHandles() const;

protected:
    void handleSemanticsEnabledChanged();

    void handleSemanticsActionEvent(const SemanticsActionEvent& action);

    AccessibilityFeatures accessibilityFeatures_;
    std::function<void()> semanticsEnabledListener_;
    int outstandingHandles_;

    // State variables
    bool semanticsEnabledFlag_;       // The current state of semanticsEnabled
    std::vector<std::function<void()>> semanticsEnabledListeners_; // List of listeners


    std::unique_ptr<SemanticsHandle> semanticsHandle_;
};


}

namespace std {
    template <>
    struct hash<keels::SemanticsHandle> {
        std::size_t operator()(const keels::SemanticsHandle& obj) const {
            return std::hash<const void*>()(&obj);
        }
    };
} // namespace std
#endif // FLUTTER_LIB_SEMANTICS_BINDING_H
