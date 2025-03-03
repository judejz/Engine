#define FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_CC_
#include "flutter/lib/ui/singleton_flutter_window.h"

namespace keels {


SingletonFlutterWindow::SingletonFlutterWindow()
:FlutterView(::keels::_implicitViewId,
             PlatformDispatcher::instance(),
             std::make_shared<_ViewConfiguration>())
{}

std::shared_ptr<_ViewConfiguration> SingletonFlutterWindow::viewConfiguration() const {
    auto it = platformDispatcher._views.find(viewId);
    if(it != platformDispatcher._views.end()) {
        return it->second->viewConfiguration();
    }
    return _viewConfiguration;
}

const VoidCallback& SingletonFlutterWindow::onMetricsChanged() const {
    return platformDispatcher.onMetricsChanged();
}

void SingletonFlutterWindow::setOnMetricsChanged(const VoidCallback&cb) {
    platformDispatcher.setOnMetricsChanged(cb);
}

const Locale& SingletonFlutterWindow::locale() const {
    return platformDispatcher.locale();
}

const std::vector<Locale>& SingletonFlutterWindow::locales() const {
    return platformDispatcher.locales();
}

std::optional<Locale> SingletonFlutterWindow::computePlatformResolvedLocale(const std::vector<Locale> &supportedLocales) {
    return platformDispatcher.computePlatformResolvedLocale(supportedLocales);
}

const VoidCallback& SingletonFlutterWindow::onLocaleChanged() const {
    return platformDispatcher.onLocaleChanged();
}

void SingletonFlutterWindow::setOnLocaleChanged(const VoidCallback& cb) {
    platformDispatcher.setOnLocaleChanged(cb);
}

const std::string& SingletonFlutterWindow::initialLifecycleState() {
    return platformDispatcher.initialLifecycleState();
}

double SingletonFlutterWindow::textScaleFactor() const {
    return platformDispatcher.textScaleFactor();
}

bool SingletonFlutterWindow::nativeSpellCheckServiceDefined() const {
    return platformDispatcher.nativeSpellCheckServiceDefined();
}

bool SingletonFlutterWindow::brieflyShowPassword() const {
    return platformDispatcher.brieflyShowPassword();
}

bool SingletonFlutterWindow::alwaysUse24HourFormat() const {
    return platformDispatcher.alwaysUse24HourFormat();
}

const VoidCallback& SingletonFlutterWindow::onTextScaleFactorChanged() const {
    return platformDispatcher.onTextScaleFactorChanged();
}
void SingletonFlutterWindow::setOnTextScaleFactorChanged(const VoidCallback& cb) {
    platformDispatcher.setOnTextScaleFactorChanged(cb);
}

Brightness SingletonFlutterWindow::platformBrightness() const {
    return platformDispatcher.platformBrightness();
}

const VoidCallback& SingletonFlutterWindow::onPlatformBrightnessChanged() const {
    return platformDispatcher.onPlatformBrightnessChanged();
}

void SingletonFlutterWindow::setOnPlatformBrightnessChanged(const VoidCallback& cb) {
    platformDispatcher.setOnPlatformBrightnessChanged(cb);
}

const std::optional<std::string>& SingletonFlutterWindow::systemFontFamily() const {
    return platformDispatcher.systemFontFamily();
} 

const VoidCallback& SingletonFlutterWindow::onSystemFontFamilyChanged() const {
    return platformDispatcher.onSystemFontFamilyChanged();
}

void SingletonFlutterWindow::setOnSystemFontFamilyChanged(const VoidCallback& cb) {
    platformDispatcher.setOnSystemFontFamilyChanged(cb);
}

const FrameCallback& SingletonFlutterWindow::onBeginFrame() const {
    return platformDispatcher.onBeginFrame();
}

void SingletonFlutterWindow::setOnBeginFrame(const FrameCallback& cb) {
    platformDispatcher.setOnBeginFrame(cb);
}

const VoidCallback& SingletonFlutterWindow::onDrawFrame() {
    return platformDispatcher.onDrawFrame();
}

void SingletonFlutterWindow::setOnDrawFrame(const VoidCallback& cb) {
    platformDispatcher.setOnDrawFrame(cb);
}

const TimingsCallback& SingletonFlutterWindow::onReportTimings() const {
    return platformDispatcher.onReportTimings();
}

void SingletonFlutterWindow::setOnReportTimings(const TimingsCallback& cb) {
    platformDispatcher.setOnReportTimings(cb);
}

const PointerDataPacketCallback& SingletonFlutterWindow::onPointerDataPacket() {
    return platformDispatcher.onPointerDataPacket();
}
void SingletonFlutterWindow::setOnPointerDataPacket(const PointerDataPacketCallback& cb) {
    platformDispatcher.setOnPointerDataPacket(cb);
}

const KeyDataCallback& SingletonFlutterWindow::onKeyData() {
    return platformDispatcher.onKeyData();
}

void SingletonFlutterWindow::setOnKeyData(const KeyDataCallback& cb) {
    return platformDispatcher.setOnKeyData(cb);
}

std::string SingletonFlutterWindow::defaultRouteName() {
    return platformDispatcher.defaultRouteName();
}

void SingletonFlutterWindow::scheduleFrame() {
    platformDispatcher.scheduleFrame();
}

bool SingletonFlutterWindow::semanticsEnabled() const {
    return platformDispatcher.semanticsEnabled();
}

const VoidCallback& SingletonFlutterWindow::onSemanticsEnabledChanged() const {
    return platformDispatcher.onSemanticsEnabledChanged();
}
void SingletonFlutterWindow::setOnSemanticsEnabledChanged(const VoidCallback& cb) {
    platformDispatcher.setOnSemanticsEnabledChanged(cb);
}

const FrameData& SingletonFlutterWindow::frameData() const {
    return platformDispatcher.frameData();
}

const VoidCallback& SingletonFlutterWindow::onFrameDataChanged() const {
    return platformDispatcher.onFrameDataChanged();
}

void SingletonFlutterWindow::setOnFrameDataChanged(const VoidCallback& cb) {
    platformDispatcher.setOnFrameDataChanged(cb);
}

const AccessibilityFeatures& SingletonFlutterWindow::accessibilityFeatures() const {
    return platformDispatcher.accessibilityFeatures();
}

const VoidCallback& SingletonFlutterWindow::onAccessibilityFeaturesChanged() const {
    return platformDispatcher.onAccessibilityFeaturesChanged();
}

void SingletonFlutterWindow::setOnAccessibilityFeaturesChanged(const VoidCallback& cb) {
    platformDispatcher.setOnAccessibilityFeaturesChanged(cb);
}

void SingletonFlutterWindow::sendPlatformMessage(const std::string &name,
                                                 const std::optional<ByteData> &data,
                                                 const PlatformMessageResponseCallback &callback) const {
    platformDispatcher.sendPlatformMessage(name, data, callback);
}

const PlatformMessageCallback& SingletonFlutterWindow::onPlatformMessage() const {
    return platformDispatcher.onPlatformMessage();
}

void SingletonFlutterWindow::setOnPlatformMessage(const PlatformMessageCallback& cb) {
    platformDispatcher.setOnPlatformMessage(cb);
}

auto window = std::make_shared<SingletonFlutterWindow>();


}