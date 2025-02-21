#ifndef  FLUTTER_LIB_UI_PLATFORM_DISPATCHER_H_
#define  FLUTTER_LIB_UI_PLATFORM_DISPATCHER_H_

#include <functional>
#include <vector>
#include <list>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <any>
#include <exception>
#include "flutter/lib/ui/window/pointer_data_packet.h"
#include "flutter/lib/base/duration.h"
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/pointer.h"
#include "flutter/lib/ui/key.h"
#include "flutter/lib/ui/semantics.h"
#include "flutter/lib/ui/window.h"
#include "flutter/lib/ui/natives.h"
#include "flutter/lib/ui/channel_buffers.h"
#include "flutter/lib/ui/window/platform_configuration.h"
#include "flutter/lib/ui/window/viewport_metrics.h"
#include "flutter/lib/ui/ui_dart_state.h"

namespace keels {

int64_t getInt64(const uint8_t* ptr, bool littleEndian=true);
uint64_t getUint64(const uint8_t* ptr, bool littleEndian=true);
uint32_t getUint32(const uint8_t* ptr, bool littleEndian=true);
double  getFloat64(const uint8_t* ptr, bool littleEndian=true);

enum class FramePhase {
        vsyncStart=0,
        buildStart,
        buildFinish,
        rasterStart,
        rasterFinish,
        rasterFinishWallTime,
        /// enum length
        _length 
};

enum class _FrameTimingInfo {
    layerCacheCount=0,
    layerCacheBytes,
    pictureCacheCount,
    pictureCacheBytes,
    frameNumber,
    // enum length
    _length 
};

class FrameTiming {
public:
    FrameTiming(int64_t vsyncStart,
                int64_t buildStart,
                int64_t buildFinish,
                int64_t rasterStart,
                int64_t rasterFinish,
                int64_t rasterFinishWallTime,
                int64_t layerCacheCount = 0,
                int64_t layerCacheBytes = 0,
                int64_t pictureCacheCount = 0,
                int64_t pictureCacheBytes = 0,
                int64_t frameNumber = -1);
    FrameTiming(const std::vector<int64_t>& data);
    
    int64_t timestampInMicroseconds(FramePhase phase) const {return _data[static_cast<int64_t>(phase)]; }
    Duration buildDuration() const {return _rawDuration(FramePhase::buildFinish) - _rawDuration(FramePhase::buildStart); }
    Duration rasterDuration() const {return _rawDuration(FramePhase::rasterFinish) - _rawDuration(FramePhase::rasterStart);}
    Duration vsyncOverhead() const {return _rawDuration(FramePhase::buildStart) - _rawDuration(FramePhase::vsyncStart);}
    Duration totalSpan() const {return _rawDuration(FramePhase::rasterFinish) - _rawDuration(FramePhase::vsyncStart); }
    int64_t layerCacheCount() const  { return _rawInfo(_FrameTimingInfo::layerCacheCount);}
    int64_t layerCacheBytes() const {return _rawInfo(_FrameTimingInfo::layerCacheBytes); }
    double layerCacheMegabytes() const {return layerCacheBytes() / 1024.0 / 1024.0; }
    int64_t pictureCacheCount() const {return  _rawInfo(_FrameTimingInfo::pictureCacheCount); }
    int64_t pictureCacheBytes() const {return _rawInfo(_FrameTimingInfo::pictureCacheBytes); }
    double pictureCacheMegabytes() const { return pictureCacheBytes() / 1024.0 / 1024.0; }
    int64_t frameNumber() const { return  _data.back(); }
    std::string toString() const;

    static constexpr int _dataLength = static_cast<int>(FramePhase::_length) + static_cast<int>( _FrameTimingInfo::_length);

private:
    Duration _rawDuration(FramePhase phase) const { return Duration(static_cast<int64_t>(_data[static_cast<int>(phase)]));}
    int64_t _rawInfo(_FrameTimingInfo info) const { return _data[static_cast<int64_t>(FramePhase::_length) + static_cast<int>(info)];}
    std::string _formatMS(Duration duration) const { return  std::to_string(duration.inMicroseconds() * 0.001) + "ms"; };
    std::vector<int64_t> _data;
};

enum class AppLifecycleState {
    detached,
    resumed,
    inactive,
    hidden,
    paused
};

enum class AppExitResponse {
    exit,
    cancel
};

enum class AppExitType {
    cancelable,
    required
};

struct ViewPadding {
    ViewPadding(double left, double top, double right, double bottom):
        left(left),top(top),right(right),bottom(bottom){}
  
    double left;
    double top;
    double right;
    double bottom;
  
    /// A view padding that has zeros for each edge.
    static const ViewPadding zero;
    std::string toString() {
        std::stringstream ss;
        ss << "ViewPadding(left: " << left;
        ss << ", top: " << top;
        ss <<  ", right: " << right;
        ss << ", bottom: " << bottom;
        return ss.str();
    }
};

using WindowPadding = ViewPadding;

struct ViewConstraints {
    /// Creates view constraints with the given constraints.
    ViewConstraints(double minWidth = 0.0,
                    double maxWidth = std::numeric_limits<double>::infinity(),
                    double minHeight = 0.0,
                    double maxHeight = std::numeric_limits<double>::infinity()):
                    minWidth(minWidth), maxWidth(maxWidth),minHeight(minHeight),maxHeight(maxHeight){}
  
    /// Creates view constraints that is respected only by the given size.
    static ViewConstraints tight(Size size) { return ViewConstraints(size.width(),size.width(), size.height(),size.height()); }
  
    /// Whether the given size satisfies the constraints.
    bool isSatisfiedBy(Size size)const;
  
    /// Whether there is exactly one size that satisfies the constraints.
    bool isTight() const {return  minWidth >= maxWidth && minHeight >= maxHeight;}
  
    /// Scales each constraint parameter by the inverse of the given factor.
    ViewConstraints operator/(double factor) { return ViewConstraints(minWidth/factor, maxWidth/factor, minHeight/factor, maxHeight/factor);}
  
    size_t hashCode() const;
    bool operator == (const ViewConstraints& other) const;
    std::string toString() const;

    double minWidth;
    double maxWidth;
    double minHeight;
    double maxHeight;
};

enum class DisplayFeatureType {
    unknown,
    fold,
    hinge,
    cutout
};

std::string toString(const DisplayFeatureType&);

enum class DisplayFeatureState {
    unknown,
    postureFlat,
    postureHalfOpened,
    _length
};

std::string toString(const DisplayFeatureState&);

struct DisplayFeature {
    DisplayFeature(Rect bounds,
                   DisplayFeatureType type,
                   DisplayFeatureState state):
                   bounds(bounds),type(type),state(state){ assert(!(type==DisplayFeatureType::cutout) || (state==DisplayFeatureState::unknown)); }
                         
    Rect bounds;
    DisplayFeatureType type;
    DisplayFeatureState state;
  
    size_t hashCode() const;
    bool operator == (const DisplayFeature &other) const;
    std::string toString() const;

    static std::vector<DisplayFeature> decodeDisplayFeatures(const std::vector<double> &bounds,
                                                             const std::vector<int> &type,
                                                             const std::vector<int> &state,
                                                             const double devicePixelRatio);
};

class Locale {
public:
    Locale(const std::string& languageCode,
           const std::optional<std::string>&  _countryCode=std::nullopt);

    static Locale fromSubtags(const std::optional<std::string>& scriptCode,
                              const std::optional<std::string> &countryCode,
                              const std::string &languageCode = "und");

    std::string languageCode() const;
    std::optional<std::string> countryCode() const;
    bool operator ==(Locale other) const;
    size_t hashCode() const;
    std::string toLanguageTag() const {return  _rawToString("-"); }
    std::string toString() const {return _rawToString("="); }
    std::optional<std::string> scriptCode;
private:
    std::string _rawToString(std::string separator) const;
    std::string _languageCode;
    std::optional<std::string> _countryCode;
    static const std::unordered_map<std::string, std::string> _deprecatedLanguageSubtagMap;
    static const std::unordered_map<std::string, std::string> _deprecatedRegionSubtagMap;
};


struct SemanticsActionEvent {
    SemanticsActionEvent(const SemanticsAction &type,
                         int64_t viewId,
                         int64_t nodeId,
                         std::optional<std::any> arguments=std::nullopt);
    SemanticsActionEvent copyWith(std::optional<SemanticsAction> type,
                                  std::optional<int64_t> viewId,
                                  std::optional<int64_t> nodeId,
                                  std::optional<std::any> arguments = SemanticsActionEvent::_noArgumentPlaceholder);

    SemanticsAction type;
    int64_t viewId;
    int64_t nodeId;
    std::optional<std::any> arguments;
private:
    static const std::optional<std::any> _noArgumentPlaceholder;
};

enum class ViewFocusState {
    unfocused,
    focused
};

std::string toString(const ViewFocusState&);
  
enum class ViewFocusDirection {
    undefined,
    forward,
    backward
};

std::string toString(const ViewFocusDirection&);

struct ViewFocusEvent {
    ViewFocusEvent(int64_t viewId, ViewFocusState state,ViewFocusDirection direction);
    std::string toString() const;

    int64_t viewId;
    ViewFocusState state;
    ViewFocusDirection direction;
};

using ViewFocusChangeCallback = std::function<void (const ViewFocusEvent &viewFocusEvent)>;

using VoidCallback = std::function<void()>;

using FrameCallback = std::function<void(const Duration &duration)>;

using TimingsCallback = std::function< void (const std::vector<FrameTiming> &timings)>;

using PointerDataPacketCallback = std::function<void(const PointerDataPacket &packet)>;

using KeyDataCallback = std::function<bool (const KeyData& data)>;

using SemanticsActionEventCallback = std::function<void (SemanticsActionEvent action)>;

using PlatformMessageResponseCallback =  std::function<void (const std::optional<ByteData>& data)>;

using PlatformMessageCallback = std::function<void (const std::string& name, 
                                                    const std::optional<ByteData>& data, 
                                                    const std::optional<PlatformMessageResponseCallback>& callback)>;

using _SetNeedsReportTimingsFunc =  std::function<void (bool value)>;

//TODO, dart function would print stack trace, but c++ can't
using ErrorCallback = std::function<bool (const std::exception &exception)>;

constexpr double _kUnsetGestureSetting = -1.0;

inline const std::string _kFlutterKeyDataChannel = "flutter/keydata";

struct _ViewConfiguration {
    _ViewConfiguration(double devicePixelRatio = 1.0,
                       const Size &size = Size::zero,
                       const ViewPadding &viewInsets = ViewPadding::zero,
                       const ViewPadding &viewPadding = ViewPadding::zero,
                       const ViewPadding &systemGestureInsets = ViewPadding::zero,
                       const ViewPadding &padding = ViewPadding::zero,
                       const GestureSettings &gestureSettings = GestureSettings(),
                       const std::vector<DisplayFeature> &displayFeatures = {},
                       int64_t displayId = 0);
    static std::shared_ptr<_ViewConfiguration> fromViewportMetrics(const ::flutter::ViewportMetrics&);
  
    int64_t displayId;
    double devicePixelRatio;
    Size size;
    ViewPadding viewInsets;
    ViewPadding viewPadding;
    ViewPadding systemGestureInsets;
    ViewPadding padding;
    GestureSettings gestureSettings;
    std::vector<DisplayFeature> displayFeatures;
  
    std::string toString() const;
};

struct _PlatformConfiguration {
     _PlatformConfiguration(const AccessibilityFeatures &accessibilityFeatures = AccessibilityFeatures(0),
                            bool alwaysUse24HourFormat = false,
                            bool semanticsEnabled = false,
                            Brightness platformBrightness = Brightness::light,
                            double textScaleFactor = 1.0,
                            const std::vector<Locale> &locales = {},
                            const std::optional<std::string> &defaultRouteName = std::nullopt,
                            const std::optional<std::string> &systemFontFamily = std::nullopt,
                            const std::optional<int64_t> &configurationId = std::nullopt);
  
    _PlatformConfiguration copyWith(const std::optional<AccessibilityFeatures> &accessibilityFeatures,
                                   const std::optional<bool> &alwaysUse24HourFormat,
                                   const std::optional<bool> &semanticsEnabled,
                                   const std::optional<Brightness> &platformBrightness,
                                   const std::optional<double>& textScaleFactor,
                                   const std::optional<std::vector<Locale>>  &locales,
                                   const std::optional<std::string> &defaultRouteName,
                                   const std::optional<std::string> &systemFontFamily,
                                   const std::optional<int64_t> &configurationId);
  
    AccessibilityFeatures accessibilityFeatures;
    bool alwaysUse24HourFormat;
    bool semanticsEnabled;
    Brightness platformBrightness;
    double textScaleFactor;
    std::vector<Locale> locales;
    std::optional<std::string> defaultRouteName;
    std::optional<std::string> systemFontFamily;
    std::optional<int64_t> configurationId;
};

class PlatformDispatcher {
public:
    // std::function<void(const flutter::PointerDataPacket&)> onPointerDataPacket;
    // void dispatchPointerDataPacket(const flutter::PointerDataPacket& packet);

    const VoidCallback& onPlatformConfigurationChanged() const {return _onPlatformConfigurationChanged;}
    void setOnPlatformConfigurationChanged(const VoidCallback& cb){_onPlatformConfigurationChanged = cb;}
    std::unordered_map<int64_t, Display>& displays() {return _displays;}
    std::unordered_map<int64_t, std::shared_ptr<FlutterView>>& views() {return _views;}
    std::shared_ptr<FlutterView> view(int64_t id);
    std::shared_ptr<FlutterView> implicitView();
    const VoidCallback& onMetricsChanged() const{return _onMetricsChanged;}
    void setOnMetricsChanged(const VoidCallback& cb){_onMetricsChanged = cb;}
    void _addView(int64_t id, std::shared_ptr<_ViewConfiguration> &viewConfiguration);
    void _removeView(int64_t id);
    void _updateDisplays(const std::vector<Display> &displays);
    void _updateWindowMetrics(int64_t viewId, std::shared_ptr<_ViewConfiguration> &viewConfiguration);
    const ViewFocusChangeCallback& onViewFocusChange() const {return _onViewFocusChange;}
    void setOnViewFocusChange( const ViewFocusChangeCallback& cb) {_onViewFocusChange=cb;}
    const FrameCallback& onBeginFrame() const {return _onBeginFrame;}
    void setOnBeginFrame(const FrameCallback& cb) {_onBeginFrame = cb;}
    void _beginFrame(int64_t microseconds) const;
    const VoidCallback& onDrawFrame(){return _onDrawFrame;}
    void setOnDrawFrame(const VoidCallback& cb){_onDrawFrame = cb;}
    void _drawFrame() const;
    const PointerDataPacketCallback& onPointerDataPacket() {return _onPointerDataPacket;}
    void setOnPointerDataPacket(const PointerDataPacketCallback& cb){_onPointerDataPacket=cb;}
    void _dispatchPointerDataPacket(ByteData &packet);
    const KeyDataCallback& onKeyData() {return _onKeyData;}
    void setOnKeyData(const KeyDataCallback& cb);
    const TimingsCallback& onReportTimings() const {return _onReportTimings;}
    void setOnReportTimings(const TimingsCallback& cb);
    void _reportTimings(const std::vector<int64_t> &timings) const;
    void sendPlatformMessage(const std::string &name,
                             const std::optional<ByteData> &data,
                             const PlatformMessageResponseCallback &callback) const; 
    // TODO SendPort is defined in isolate.dart, cpp doesn't have this type
    // void sendPortPlatformMessage(String name, ByteData? data, int identifier,SendPort por)

    const PlatformMessageCallback& onPlatformMessage() const {return _onPlatformMessage;}
    void setOnPlatformMessage(const PlatformMessageCallback& cb) { _onPlatformMessage = cb;}
    void _respondToPlatformMessage(int64_t responseId, const std::optional<ByteData> &data);
    void _dispatchPlatformMessage(const std::string &name, const std::optional<ByteData>& data, int64_t responseId);
    void scheduleFrame();
    void scheduleWarmUpFrame(const VoidCallback &beginFrame, const VoidCallback &drawFrame);
    const AccessibilityFeatures& accessibilityFeatures() const;
    const VoidCallback& onAccessibilityFeaturesChanged() const {return _onAccessibilityFeaturesChanged;}
    void setOnAccessibilityFeaturesChanged(const VoidCallback& cb) {_onAccessibilityFeaturesChanged=cb;}
    void _updateAccessibilityFeatures(int64_t values);
    void updateSemantics(::flutter::SemanticsUpdate &update);
    const std::vector<Locale>& locales() const {return _configuration.locales;}
    const Locale& locale() const;
    std::optional<Locale> computePlatformResolvedLocale(const std::vector<Locale> &supportedLocales);
    std::vector<std::string> _computePlatformResolvedLocale(const std::vector<std::string> &supportedLocalesData);
    const VoidCallback& onLocaleChanged() const {return _onLocaleChanged;}
    void setOnLocaleChanged(const VoidCallback& cb) {_onLocaleChanged = cb;}
    void _updateLocales(const std::vector<std::string>& locales);
    std::string _localeClosure() const {return locale().toString();}
    const std::string& initialLifecycleState();
    void _updateInitialLifecycleState(const std::string& state);
    bool alwaysUse24HourFormat() const {return _configuration.alwaysUse24HourFormat;}
    double textScaleFactor() const {return _configuration.textScaleFactor;}
    const VoidCallback& onTextScaleFactorChanged() const {return _onTextScaleFactorChanged;}
    void setOnTextScaleFactorChanged(const VoidCallback& cb) {_onTextScaleFactorChanged=cb;}
    bool nativeSpellCheckServiceDefined() const {return _nativeSpellCheckServiceDefined;}
    bool brieflyShowPassword() const { return _brieflyShowPassword;}
    Brightness platformBrightness() const {return _configuration.platformBrightness;}
    const VoidCallback& onPlatformBrightnessChanged() const {return _onPlatformBrightnessChanged;}
    void setOnPlatformBrightnessChanged(const VoidCallback& cb) {_onPlatformBrightnessChanged=cb;}
    const std::optional<std::string>& systemFontFamily() const {return _configuration.systemFontFamily;} 
    const VoidCallback& onSystemFontFamilyChanged() const {return _onSystemFontFamilyChanged;}
    void setOnSystemFontFamilyChanged(const VoidCallback& cb) {_onSystemFontFamilyChanged = cb;}
    void _updateUserSettingsData(std::string jsonData);
    bool semanticsEnabled() const {return _configuration.semanticsEnabled;}
    const VoidCallback& onSemanticsEnabledChanged() const {return _onSemanticsEnabledChanged;}
    void setOnSemanticsEnabledChanged(const VoidCallback& cb) {_onSemanticsEnabledChanged=cb;}
    void _updateSemanticsEnabled(bool enabled);
    const SemanticsActionEventCallback& OnSemanticsActionEvent () const {return _onSemanticsActionEvent;}
    void setOnSemanticsActionEvent(const SemanticsActionEventCallback& cb){_onSemanticsActionEvent=cb;}
    const FrameData& frameData() const {return _frameData;}
    const VoidCallback& onFrameDataChanged() const {return _onFrameDataChanged;}
    void setOnFrameDataChanged(const VoidCallback& cb){_onFrameDataChanged=cb;}
    void _updateFrameData(int64_t frameNumber);
    void _dispatchSemanticsAction(int64_t nodeId, int64_t action, const std::optional<ByteData>& args);
    const ErrorCallback&  onError() const {return _onError;}
    void setOnError(const ErrorCallback& cb) {_onError=cb;}
    //TODO StackTrace
    bool _dispatchError(const std::exception &exception);
    std::string defaultRouteName();
    double scaleFontSize(double unscaledFontSize);
    std::optional<double> _scaleAndMemoize(int64_t unscaledFontSize);

    flutter::PlatformConfiguration* platformConfiguration() {return _platformConfiguration;}
    void setPlatformConfiguration(flutter::PlatformConfiguration* cfg) {_platformConfiguration=cfg;}
    flutter::UIDartState::Context* context() {return _context;}
    void setContext(flutter::UIDartState::Context* ctx){_context = ctx;}

    static double _getScaledFontSize(double unscaledFontSize, int64_t configurationId);
    static PlatformDispatcher& instance();
    static ChannelCallback _keyDataListener(KeyDataCallback onKeyData);
    static constexpr int64_t _kPointerDataFieldCount = 36;
    static constexpr int64_t _kKeyDataFieldCount = 6;

    std::unordered_map<int64_t, Display> _displays;
    std::unordered_map<int64_t, std::shared_ptr<FlutterView>> _views;

private:
    PlatformDispatcher();
    static PointerDataPacket _unpackPointerDataPacket(const ByteData &packet);
    static KeyData _unpackKeyData(const ByteData &packet);

private:
    _SetNeedsReportTimingsFunc _setNeedsReportTimings;

    _PlatformConfiguration _configuration = _PlatformConfiguration();
    VoidCallback _onPlatformConfigurationChanged;
    VoidCallback _onMetricsChanged;
    ViewFocusChangeCallback _onViewFocusChange;
    FrameCallback _onBeginFrame;
    VoidCallback _onDrawFrame;
    PointerDataPacketCallback _onPointerDataPacket;
    KeyDataCallback _onKeyData;
    TimingsCallback _onReportTimings;
    PlatformMessageCallback _onPlatformMessage;
    VoidCallback _onAccessibilityFeaturesChanged;
    VoidCallback _onLocaleChanged;
    bool _initialLifecycleStateAccessed = false;
    std::string _initialLifecycleState;
    VoidCallback _onTextScaleFactorChanged;
    bool _nativeSpellCheckServiceDefined = false;
    bool _brieflyShowPassword = true;
    VoidCallback _onPlatformBrightnessChanged;
    VoidCallback _onSystemFontFamilyChanged;
    VoidCallback _onSemanticsEnabledChanged;
    SemanticsActionEventCallback _onSemanticsActionEvent;
    FrameData _frameData;
    VoidCallback _onFrameDataChanged;
    ErrorCallback _onError;
    std::map<int64_t, double> _cachedFontSizes;

    flutter::PlatformConfiguration* _platformConfiguration = nullptr;
    flutter::UIDartState::Context* _context = nullptr;
};

} // namespace keels

namespace std {
template<>
struct hash<keels::ViewConstraints> {
    size_t operator()(const keels::ViewConstraints& obj) const {
            return obj.hashCode();
    }
};

template<>
struct hash<keels::DisplayFeature> {
    size_t operator()(const keels::DisplayFeature& obj) const {
            return obj.hashCode();
    }
};

template<>
struct hash<keels::Locale> {
    size_t operator()(const keels::Locale& obj) const {
            return obj.hashCode();
    }
};

}

#endif // PLATFORM_DISPATCHER_H