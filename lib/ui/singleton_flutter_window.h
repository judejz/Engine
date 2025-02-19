#ifndef FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_H_
#define FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_H_
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels{

class SingletonFlutterWindow: public FlutterView {
public:
    SingletonFlutterWindow();
    std::shared_ptr<_ViewConfiguration> _viewConfiguration() const override;
    const VoidCallback& onMetricsChanged() const;
    void setOnMetricsChanged(const VoidCallback&cb);
    const Locale& locale() const;
    const std::vector<Locale>& locales() const;
    std::optional<Locale> computePlatformResolvedLocale(const std::vector<Locale> &supportedLocales);
    const VoidCallback& onLocaleChanged() const;
    void setOnLocaleChanged(const VoidCallback& cb);
    const std::string& initialLifecycleState();
    double textScaleFactor() const;
    bool nativeSpellCheckServiceDefined() const;
    bool brieflyShowPassword() const;
    bool alwaysUse24HourFormat() const;
    const VoidCallback& onTextScaleFactorChanged() const;
    void setOnTextScaleFactorChanged(const VoidCallback& cb);
    Brightness platformBrightness() const;
    const VoidCallback& onPlatformBrightnessChanged() const;
    void setOnPlatformBrightnessChanged(const VoidCallback& cb);
    const std::optional<std::string>& systemFontFamily() const; 
    const VoidCallback& onSystemFontFamilyChanged() const;
    void setOnSystemFontFamilyChanged(const VoidCallback& cb);
    const FrameCallback& onBeginFrame() const;
    void setOnBeginFrame(const FrameCallback& cb);
    const VoidCallback& onDrawFrame();
    void setOnDrawFrame(const VoidCallback& cb);
    const TimingsCallback& onReportTimings() const;
    void setOnReportTimings(const TimingsCallback& cb);
    const PointerDataPacketCallback& onPointerDataPacket();
    void setOnPointerDataPacket(const PointerDataPacketCallback& cb);
    const KeyDataCallback& onKeyData();
    void setOnKeyData(const KeyDataCallback& cb);
    std::string defaultRouteName();
    void scheduleFrame();
    bool semanticsEnabled() const;
    const VoidCallback& onSemanticsEnabledChanged() const;
    void setOnSemanticsEnabledChanged(const VoidCallback& cb);
    const FrameData& frameData() const;
    const VoidCallback& onFrameDataChanged() const;
    void setOnFrameDataChanged(const VoidCallback& cb);
    const AccessibilityFeatures& accessibilityFeatures() const;
    const VoidCallback& onAccessibilityFeaturesChanged() const;
    void setOnAccessibilityFeaturesChanged(const VoidCallback& cb);
    void sendPlatformMessage(const std::string &name,
                             const std::optional<ByteData> &data,
                             const PlatformMessageResponseCallback &callback) const;
    const PlatformMessageCallback& onPlatformMessage() const;
    void setOnPlatformMessage(const PlatformMessageCallback& cb);
};

}
#endif
        