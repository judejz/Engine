#ifndef  FLUTTER_LIB_UI_WINDOW_H_
#define  FLUTTER_LIB_UI_WINDOW_H_

#include <optional>
#include <string>
#include <algorithm>
#include <memory>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/compositing/scene.h"
#include "flutter/lib/ui/semantics/semantics_update.h"
#include "flutter/lib/ui/natives.h"


namespace keels{

class PlatformDispatcher;
struct _ViewConfiguration;
struct ViewConstraints;
struct ViewPadding;
struct GestureSettings;
struct DisplayFeature;

using VoidCallback = std::function<void()>;

struct Display {
    Display(int64_t id,
            double devicePixelRatio,
            Size size,
            double refreshRate);

    int64_t id;
    double devicePixelRatio;
    Size size;
    double refreshRate;
    std::string toString() const;
};

class FlutterView {
public:
    FlutterView(int64_t viewId,
                PlatformDispatcher& platformDispatcher,
                const std::shared_ptr<_ViewConfiguration>& _viewConfiguration);
    FlutterView(const FlutterView&view);
    virtual ~FlutterView() = default;
    int64_t viewId;
    PlatformDispatcher& platformDispatcher;
    virtual std::shared_ptr<_ViewConfiguration> _viewConfiguration() const;
    void setViewConfiguration(const std::shared_ptr<_ViewConfiguration>&ptr) {__viewConfiguration=ptr;}
    Display& display();
    double devicePixelRatio() const;
    Size physicalSize() const;
    ViewConstraints physicalConstraints() const;
    ViewPadding viewInsets() const;
    ViewPadding viewPadding() const;
    ViewPadding systemGestureInsets() const;
    ViewPadding padding() const;
    GestureSettings gestureSettings() const;
    const std::vector<DisplayFeature>& displayFeatures() const;
    void render(flutter::Scene *scene, const std::optional<Size> &size=std::nullopt);
    void updateSemantics(flutter::SemanticsUpdate* update);
    std::string toString() const;
protected:
    std::shared_ptr<_ViewConfiguration> __viewConfiguration;
};  

class AccessibilityFeatures {
public:
    static constexpr int64_t _kAccessibleNavigationIndex = 1LL << 0;
    static constexpr int64_t _kInvertColorsIndex = 1LL << 1;
    static constexpr int64_t _kDisableAnimationsIndex = 1LL << 2;
    static constexpr int64_t _kBoldTextIndex = 1LL << 3;
    static constexpr int64_t _kReduceMotionIndex = 1LL << 4;
    static constexpr int64_t _kHighContrastIndex = 1LL << 5;
    static constexpr int64_t _kOnOffSwitchLabelsIndex = 1LL << 6;

    AccessibilityFeatures(int64_t index) : _index(index){}
      
    bool accessibleNavigation() const {return (_kAccessibleNavigationIndex & _index) != 0;}
    bool invertColors() const {return (_kInvertColorsIndex & _index) != 0;}
    bool disableAnimations() const {return (_kDisableAnimationsIndex & _index) != 0;}
    bool boldText() const {return (_kBoldTextIndex & _index) != 0;}
    bool reduceMotion() const {return (_kReduceMotionIndex & _index) != 0;}
    bool highContrast() const {return (_kHighContrastIndex & _index) != 0;}
    bool onOffSwitchLabels() const {return (_kOnOffSwitchLabelsIndex & _index) != 0;}
      
    std::string toString() const;
    bool operator ==(const AccessibilityFeatures &other) const {return other._index == _index;}
    size_t hashCode() const {return std::hash<int64_t>()(_index);}

private:
    int64_t _index;
};

enum class Brightness {
    dark,
    light
};

struct FrameData {
    FrameData(int64_t frameNumber = -1):frameNumber(frameNumber){}
    int64_t frameNumber;
};

struct GestureSettings {
    GestureSettings(const std::optional<double> &physicalTouchSlop=std::nullopt,
                    const std::optional<double> &physicalDoubleTapSlop=std::nullopt);
    
    GestureSettings copyWith(const std::optional<double> &physicalTouchSlop,
                             const std::optional<double> &physicalDoubleTapSlop);
    
    bool operator ==(const GestureSettings &other) const;
    size_t hashCode() const;
    std::string toString() const;

    std::optional<double> physicalTouchSlop;
    std::optional<double> physicalDoubleTapSlop;
};

}

namespace std{
template<>
struct hash<keels::GestureSettings> {
    size_t operator()(const keels::GestureSettings& obj) const {
            return obj.hashCode();
    }
};

template<>
struct hash<keels::AccessibilityFeatures> {
    size_t operator()(const keels::AccessibilityFeatures& obj) const {
            return obj.hashCode();
    }
};


}

#endif
