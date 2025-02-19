#include "flutter/lib/ui/window.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window/platform_configuration.h"
#include <sstream>

namespace keels{

Display::Display(int64_t id, double devicePixelRatio, Size size, double refreshRate)
    :id(id),devicePixelRatio(devicePixelRatio),size(size),refreshRate(refreshRate)
{}

std::string Display::toString() const {
    std::stringstream ss;
    ss << "Display(id: " << id
       << ", size: " << size.toString()
       << ", devicePixelRatio: " << devicePixelRatio
       << ", refreshRate: " << refreshRate;
       return ss.str();
}

FlutterView::FlutterView(int64_t viewId,
                         PlatformDispatcher& platformDispatcher,
                         const std::shared_ptr<_ViewConfiguration> &_viewConfiguration)
    :viewId(viewId), platformDispatcher(platformDispatcher),__viewConfiguration(_viewConfiguration)
{}

std::shared_ptr<_ViewConfiguration> FlutterView::_viewConfiguration() const {
    return __viewConfiguration;
}

Display& FlutterView::display() {
    auto it = platformDispatcher.displays().find(viewId);
    assert(it!=platformDispatcher.displays().end());
    return it->second;
}

double FlutterView::devicePixelRatio() const {
    return __viewConfiguration->devicePixelRatio;
}

Size FlutterView::physicalSize() const {
    return __viewConfiguration->size;
}

ViewConstraints FlutterView::physicalConstraints() const {
    return ViewConstraints::tight(physicalSize());
}

ViewPadding FlutterView::viewInsets() const {
    return __viewConfiguration->viewInsets;
}

ViewPadding FlutterView::viewPadding() const {
    return __viewConfiguration->viewPadding;
}

ViewPadding FlutterView::systemGestureInsets() const {
    return __viewConfiguration->systemGestureInsets;
}

ViewPadding FlutterView::padding() const {
    return __viewConfiguration->padding;
}

GestureSettings FlutterView::gestureSettings() const {
    return __viewConfiguration->gestureSettings;
}

const std::vector<DisplayFeature>& FlutterView::displayFeatures() const {
    return __viewConfiguration->displayFeatures;
}

void FlutterView::render(flutter::Scene *scene, const std::optional<Size> &size) {
    //TODO, remove UIDartState;
    flutter::PlatformConfigurationNativeApi::Render(
        viewId,
        scene,
        size.has_value() ? size.value().width() : physicalSize().width(),
        size.has_value() ? size.value().height() : physicalSize().height());
}

void FlutterView::updateSemantics(flutter::SemanticsUpdate* update) {
    //TODO, remove UIDartState;
    flutter::PlatformConfigurationNativeApi::UpdateSemantics(update);
}


std::string FlutterView::toString() const {
    std::stringstream ss;
    ss << "FlutterView(id: " << viewId << ")";
    return ss.str();
}

std::string AccessibilityFeatures::toString() const {
    std::stringstream ss;
    bool flag = false;
    ss << "AccessibilityFeatures[";
    if (accessibleNavigation()) {
        ss << "accessibleNavigation";
        flag = true;
    }

    if (invertColors()) {
        if(flag) ss << ",";
        ss << "invertColors";
        flag = true;
    }

    if (disableAnimations()) {
        if(flag) ss << ",";
        ss << "disableAnimations";
        flag = true;
    }

    if (boldText()) {
        if(flag) ss << ",";
        ss << "boldText";
        flag = true;
    }

    if (reduceMotion()) {
        if(flag) ss << ",";
        ss << "reduceMotion";
        flag = true;
    }

    if (highContrast()) {
        if(flag) ss << ",";
        ss << "highContrast";
        flag = true;
    }

    if (onOffSwitchLabels()) {
        if(flag) ss << ",";
        ss << "onOffSwitchLabels";
        flag = true;
    }
    ss << "]";
    return ss.str();
}


GestureSettings::GestureSettings(const std::optional<double> &physicalTouchSlop,
                                 const std::optional<double> &physicalDoubleTapSlop):
    physicalTouchSlop(physicalTouchSlop),physicalDoubleTapSlop(physicalDoubleTapSlop) {}

GestureSettings GestureSettings::copyWith(const std::optional<double> &physicalTouchSlop,
                                          const std::optional<double> &physicalDoubleTapSlop) {
    return GestureSettings(
        physicalTouchSlop.has_value() ? physicalTouchSlop : this->physicalTouchSlop,
        physicalDoubleTapSlop.has_value() ? physicalDoubleTapSlop : this->physicalDoubleTapSlop
    );

}

bool GestureSettings::operator ==(const GestureSettings &other) const {
    return other.physicalTouchSlop == physicalTouchSlop &&
           other.physicalDoubleTapSlop == physicalDoubleTapSlop;
}

size_t GestureSettings::hashCode() const {
    size_t h=0;
    if(physicalTouchSlop.has_value()) {
        h = std::hash<double>()(physicalTouchSlop.value());
    }
    if(physicalDoubleTapSlop.has_value()) {
        h ^= std::hash<double>()(physicalDoubleTapSlop.value());
    }
    return h;
}

std::string GestureSettings::toString() const {
    std::stringstream ss;
    ss << "GestureSettings(physicalTouchSlop: ";
    if(physicalTouchSlop.has_value()) {
        ss << physicalTouchSlop.value();
    } else {
        ss << "<none>";
    }
    ss << ", physicalDoubleTapSlop: ";
    if(physicalDoubleTapSlop.has_value()) {
        ss << physicalDoubleTapSlop.value();
    } else {
        ss << "<none>";
    }
    return ss.str();
}

}