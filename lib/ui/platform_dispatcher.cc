#include <cassert>
#include <cmath>
#include <sstream>
#include <cstring>
#include <string_view>

#include "flutter/lib/ui/capsule_future.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window/platform_configuration.h"

namespace keels {

int64_t getInt64(const uint8_t* ptr, bool littleEndian) {
    int64_t value;
    if (littleEndian) {
        std::memcpy(&value, ptr, sizeof(int64_t));
    } else {
        //big endian
        uint8_t temp[sizeof(int64_t)];
        for (size_t i = 0; i < sizeof(int64_t); ++i) {
            temp[i] = ptr[(sizeof(int64_t) - 1 - i)];
        }
        std::memcpy(&value, temp, sizeof(int64_t));
    }
    return value;
}

uint64_t getUint64(const uint8_t* ptr, bool littleEndian) {
    uint64_t value;
    if (littleEndian) {
        std::memcpy(&value, ptr, sizeof(uint64_t));
    } else {
        //big endian
        uint8_t temp[sizeof(uint64_t)];
        for (size_t i = 0; i < sizeof(uint64_t); ++i) {
            temp[i] = ptr[(sizeof(uint64_t) - 1 - i)];
        }
        std::memcpy(&value, temp, sizeof(uint64_t));
    }
    return value;
}

uint32_t getUint32(const uint8_t* ptr, bool littleEndian) {
    uint32_t value;
    if (littleEndian) {
        std::memcpy(&value, ptr, sizeof(uint32_t));
    } else {
        //big endian
        uint8_t temp[sizeof(uint32_t)];
        for (size_t i = 0; i < sizeof(uint32_t); ++i) {
            temp[i] = ptr[(sizeof(uint32_t) - 1 - i)];
        }
        std::memcpy(&value, temp, sizeof(uint32_t));
    }
    return value;
}

double  getFloat64(const uint8_t* ptr, bool littleEndian) {
    double value;
    if (littleEndian) {
        std::memcpy(&value, ptr, sizeof(double));
    } else {
        // big endian
        uint8_t temp[sizeof(double)];
        for (size_t i = 0; i < sizeof(double); ++i) {
            temp[i] = ptr[(sizeof(double) - 1 - i)];
        }
        std::memcpy(&value, temp, sizeof(double));
    }
    return value;
}

FrameTiming::FrameTiming(int64_t vsyncStart,
                         int64_t buildStart,
                         int64_t buildFinish,
                         int64_t rasterStart,
                         int64_t rasterFinish,
                         int64_t rasterFinishWallTime,
                         int64_t layerCacheCount,
                         int64_t layerCacheBytes,
                         int64_t pictureCacheCount,
                         int64_t pictureCacheBytes,
                         int64_t frameNumber) {
    std::vector<int64_t> data = {vsyncStart, buildStart, buildFinish, rasterStart, rasterFinish,
                             rasterFinishWallTime, layerCacheCount, layerCacheBytes,
                             pictureCacheCount, pictureCacheBytes, frameNumber};
    _data = std::move(data);
}

FrameTiming::FrameTiming(const std::vector<int64_t>& data) {
    assert(static_cast<int>(data.size())==FrameTiming::_dataLength);
    _data = data;
}

std::string FrameTiming::toString() const {
    std::ostringstream oss;
    oss << "FrameTiming(buildDuration: " << _formatMS(buildDuration())
        << ", rasterDuration: " << _formatMS(rasterDuration())
        << ", vsyncOverhead: " << _formatMS(vsyncOverhead())
        << ", totalSpan: " << _formatMS(totalSpan())
        << ", layerCacheCount: " << layerCacheCount()
        << ", layerCacheBytes: " << layerCacheBytes()
        << ", pictureCacheCount: " << pictureCacheCount()
        << ", pictureCacheBytes: " << pictureCacheBytes()
        << ", frameNumber: " << frameNumber() << ")";
    return oss.str();
}

const ViewPadding ViewPadding::zero(0.0, 0.0, 0.0, 0.0);

bool ViewConstraints::isSatisfiedBy(Size size) const {
    return (minWidth <= size.width()) && (size.width() <= maxWidth) &&
           (minHeight <= size.height()) && (size.height() <= maxHeight);
}

size_t ViewConstraints::hashCode() const {
    size_t h1 = std::hash<double>()(minWidth);
    size_t h2 = std::hash<double>()(maxWidth);
    size_t h3 = std::hash<double>()(minHeight);
    size_t h4 = std::hash<double>()(maxHeight);
    return h1 ^ h2 ^ h3 ^ h4;
}


bool ViewConstraints::operator == (const ViewConstraints& other) const {
    return other.minWidth == minWidth
        && other.maxWidth == maxWidth
        && other.minHeight == minHeight
        && other.maxHeight == maxHeight;
}

std::string ViewConstraints::toString() const  {
    if (std::isinf(minWidth) && std::isinf(minHeight)) {
        return "ViewConstraints(biggest)";
    }
    if (minWidth == 0 && maxWidth == std::numeric_limits<double>::infinity() &&
        minHeight == 0 && maxHeight == std::numeric_limits<double>::infinity()) {
        return "ViewConstraints(unconstrained)";
    }

    auto describe = [](double min, double max, const std::string& dim) -> std::string {
        if (min == max) {
            return dim + "=" + std::to_string(min);
        }
        return std::to_string(min) + "<=" + dim + "<=" + std::to_string(max);
    };

    std::string width = describe(minWidth, maxWidth, "w");
    std::string height = describe(minHeight, maxHeight, "h");

    return "ViewConstraints(" + width + ", " + height + ")";
}

std::string toString(const DisplayFeatureType& type) {
    switch (type) {
        case DisplayFeatureType::unknown: return "unknown";
        case DisplayFeatureType::fold: return "fold";
        case DisplayFeatureType::hinge: return "higne";
        case DisplayFeatureType::cutout: return "cutout";
    }
}

std::string toString(const DisplayFeatureState& state) {
    switch (state) {
        case DisplayFeatureState::unknown : return "unknown";
        case DisplayFeatureState::postureFlat : return "postureFlat";
        case DisplayFeatureState::postureHalfOpened : return "postureHalfOpened";
        case DisplayFeatureState::_length : return "unknown";
    }
}

size_t DisplayFeature::hashCode() const {
    size_t h1 = bounds.hashCode();
    size_t h2 = std::hash<int>()(static_cast<int>(type) + static_cast<int>(state));
    return h1^h2;
}

bool DisplayFeature::operator == (const DisplayFeature &other) const {
    return bounds == other.bounds && 
             type == other.type && 
            state == other.state;
}


std::string DisplayFeature::toString() const {
    std::stringstream ss;
    ss << "DisplayFeature(rect: " << bounds.toString()
       << ", type: " << ::keels::toString(type)
       << ", state: " << ::keels::toString(state);
    return ss.str();
}

std::vector<DisplayFeature> DisplayFeature::decodeDisplayFeatures(const std::vector<double> &bounds,
                                                                  const std::vector<int> &type,
                                                                  const std::vector<int> &state,
                                                                  const double devicePixelRatio) {
    assert(bounds.size()/4 == type.size());
    assert(type.size() == state.size());
    std::vector<DisplayFeature> result;
    for(size_t i=0; i<type.size(); i++) {
        auto rectOffset = i * 4;
        DisplayFeature disp(Rect::fromLTRB(bounds[rectOffset] / devicePixelRatio,
                                           bounds[rectOffset + 1] / devicePixelRatio,
                                           bounds[rectOffset + 2] / devicePixelRatio,
                                           bounds[rectOffset + 3] / devicePixelRatio),
                            static_cast<DisplayFeatureType>(type[i]),
                            state[i]<static_cast<int>(DisplayFeatureState::_length) ? 
                                static_cast<DisplayFeatureState>(state[i]) :
                                DisplayFeatureState::unknown);
        result.push_back(disp);
    }
    return result;
}

Locale::Locale(const std::string& languageCode, const std::optional<std::string>&  countryCode) 
    :scriptCode(std::nullopt), _languageCode(languageCode), _countryCode(countryCode)
{
    assert(_languageCode!="");
}

Locale Locale::fromSubtags(const std::optional<std::string>& scriptCode,
                           const std::optional<std::string> &countryCode,
                           const std::string &languageCode) {
    assert(scriptCode.has_value());
    assert(scriptCode.value()!="");
    assert(countryCode.has_value());
    assert(countryCode.value()!="");
    assert(languageCode != "");
    Locale local(languageCode, countryCode);
    local.scriptCode = scriptCode;
    return local;
}

std::string Locale::languageCode() const {
    auto it = Locale::_deprecatedLanguageSubtagMap.find(_languageCode);
    if(it!=Locale::_deprecatedLanguageSubtagMap.end()) return it->second;
    return _languageCode;
}

std::optional<std::string> Locale::countryCode() const {
    if(!_countryCode.has_value()) return _countryCode;
    auto it = Locale::_deprecatedRegionSubtagMap.find(_countryCode.value());
    if(it!=Locale::_deprecatedRegionSubtagMap.end()) return it->second;
    return _countryCode;
}

bool Locale::operator ==(Locale other) const {
    auto thisCountryCode = countryCode();
    auto otherCountryCode = other.countryCode();
    return other.languageCode() == languageCode()
        && other.scriptCode == scriptCode // scriptCode cannot be ''
        && ((other.countryCode() == thisCountryCode) // Treat '' as equal to null.
            || (otherCountryCode.has_value() && otherCountryCode.value().empty() && !thisCountryCode.has_value())
            || (thisCountryCode.has_value() && thisCountryCode.value().empty() && !other.countryCode().has_value()));

}

size_t  Locale::hashCode() const {
    auto h1 = std::hash<std::string>()(_languageCode);
    if(_countryCode.has_value()) {
        h1 ^= std::hash<std::string>()(_countryCode.value());
    }
    if(scriptCode.has_value()) {
        h1 ^= std::hash<std::string>()(scriptCode.value());
    }
    return h1;
}

std::string Locale::_rawToString(std::string separator) const {
    std::stringstream ss;
    ss << languageCode();
    if(scriptCode.has_value() && !scriptCode.value().empty()) {
        ss << separator << scriptCode.value();
    }
    if(_countryCode.has_value() && !_countryCode.value().empty()) {
        auto cc = this->countryCode();
        if(cc.has_value() && !cc.value().empty()) {
            ss << separator << cc.value();
        }
    }
    return ss.str();
}

const std::unordered_map<std::string, std::string> Locale::_deprecatedLanguageSubtagMap = {
    {"in" , "id" }, // Indonesian; deprecated 1989-01-01
    {"iw" , "he" }, // Hebrew; deprecated 1989-01-01
    {"ji" , "yi" }, // Yiddish; deprecated 1989-01-01
    {"jw" , "jv" }, // Javanese; deprecated 2001-08-13
    {"mo" , "ro" }, // Moldavian, Moldovan; deprecated 2008-11-22
    {"aam", "aas"}, // Aramanik; deprecated 2015-02-12
    {"adp", "dz" }, // Adap; deprecated 2015-02-12
    {"aue", "ktz"}, // ǂKxʼauǁʼein; deprecated 2015-02-12
    {"ayx", "nun"}, // Ayi (China); deprecated 2011-08-16
    {"bgm", "bcg"}, // Baga Mboteni; deprecated 2016-05-30
    {"bjd", "drl"}, // Bandjigali; deprecated 2012-08-12
    {"ccq", "rki"}, // Chaungtha; deprecated 2012-08-12
    {"cjr", "mom"}, // Chorotega; deprecated 2010-03-11
    {"cka", "cmr"}, // Khumi Awa Chin; deprecated 2012-08-12
    {"cmk", "xch"}, // Chimakum; deprecated 2010-03-11
    {"coy", "pij"}, // Coyaima; deprecated 2016-05-30
    {"cqu", "quh"}, // Chilean Quechua; deprecated 2016-05-30
    {"drh", "khk"}, // Darkhat; deprecated 2010-03-11
    {"drw", "prs"}, // Darwazi; deprecated 2010-03-11
    {"gav", "dev"}, // Gabutamon; deprecated 2010-03-11
    {"gfx", "vaj"}, // Mangetti Dune ǃXung; deprecated 2015-02-12
    {"ggn", "gvr"}, // Eastern Gurung; deprecated 2016-05-30
    {"gti", "nyc"}, // Gbati-ri; deprecated 2015-02-12
    {"guv", "duz"}, // Gey; deprecated 2016-05-30
    {"hrr", "jal"}, // Horuru; deprecated 2012-08-12
    {"ibi", "opa"}, // Ibilo; deprecated 2012-08-12
    {"ilw", "gal"}, // Talur; deprecated 2013-09-10
    {"jeg", "oyb"}, // Jeng; deprecated 2017-02-23
    {"kgc", "tdf"}, // Kasseng; deprecated 2016-05-30
    {"kgh", "kml"}, // Upper Tanudan Kalinga; deprecated 2012-08-12
    {"koj", "kwv"}, // Sara Dunjo; deprecated 2015-02-12
    {"krm", "bmf"}, // Krim; deprecated 2017-02-23
    {"ktr", "dtp"}, // Kota Marudu Tinagas; deprecated 2016-05-30
    {"kvs", "gdj"}, // Kunggara; deprecated 2016-05-30
    {"kwq", "yam"}, // Kwak; deprecated 2015-02-12
    {"kxe", "tvd"}, // Kakihum; deprecated 2015-02-12
    {"kzj", "dtp"}, // Coastal Kadazan; deprecated 2016-05-30
    {"kzt", "dtp"}, // Tambunan Dusun; deprecated 2016-05-30
    {"lii", "raq"}, // Lingkhim; deprecated 2015-02-12
    {"lmm", "rmx"}, // Lamam; deprecated 2014-02-28
    {"meg", "cir"}, // Mea; deprecated 2013-09-10
    {"mst", "mry"}, // Cataelano Mandaya; deprecated 2010-03-11
    {"mwj", "vaj"}, // Maligo; deprecated 2015-02-12
    {"myt", "mry"}, // Sangab Mandaya; deprecated 2010-03-11
    {"nad", "xny"}, // Nijadali; deprecated 2016-05-30
    {"ncp", "kdz"}, // Ndaktup; deprecated 2018-03-08
    {"nnx", "ngv"}, // Ngong; deprecated 2015-02-12
    {"nts", "pij"}, // Natagaimas; deprecated 2016-05-30
    {"oun", "vaj"}, // ǃOǃung; deprecated 2015-02-12
    {"pcr", "adx"}, // Panang; deprecated 2013-09-10
    {"pmc", "huw"}, // Palumata; deprecated 2016-05-30
    {"pmu", "phr"}, // Mirpur Panjabi; deprecated 2015-02-12
    {"ppa", "bfy"}, // Pao; deprecated 2016-05-30
    {"ppr", "lcq"}, // Piru; deprecated 2013-09-10
    {"pry", "prt"}, // Pray 3; deprecated 2016-05-30
    {"puz", "pub"}, // Purum Naga; deprecated 2014-02-28
    {"sca", "hle"}, // Sansu; deprecated 2012-08-12
    {"skk", "oyb"}, // Sok; deprecated 2017-02-23
    {"tdu", "dtp"}, // Tempasuk Dusun; deprecated 2016-05-30
    {"thc", "tpo"}, // Tai Hang Tong; deprecated 2016-05-30
    {"thx", "oyb"}, // The; deprecated 2015-02-12
    {"tie", "ras"}, // Tingal; deprecated 2011-08-16
    {"tkk", "twm"}, // Takpa; deprecated 2011-08-16
    {"tlw", "weo"}, // South Wemale; deprecated 2012-08-12
    {"tmp", "tyj"}, // Tai Mène; deprecated 2016-05-30
    {"tne", "kak"}, // Tinoc Kallahan; deprecated 2016-05-30
    {"tnf", "prs"}, // Tangshewi; deprecated 2010-03-11
    {"tsf", "taj"}, // Southwestern Tamang; deprecated 2015-02-12
    {"uok", "ema"}, // Uokha; deprecated 2015-02-12
    {"xba", "cax"}, // Kamba (Brazil); deprecated 2016-05-30
    {"xia", "acn"}, // Xiandao; deprecated 2013-09-10
    {"xkh", "waw"}, // Karahawyana; deprecated 2016-05-30
    {"xsj", "suj"}, // Subi; deprecated 2015-02-12
    {"ybd", "rki"}, // Yangbye; deprecated 2012-08-12
    {"yma", "lrr"}, // Yamphe; deprecated 2012-08-12
    {"ymt", "mtm"}, // Mator-Taygi-Karagas; deprecated 2015-02-12
    {"yos", "zom"}, // Yos; deprecated 2013-09-10
    {"yuu", "yug"}  // Yugh; deprecated 2014-02-28
};

const std::unordered_map<std::string, std::string> Locale::_deprecatedRegionSubtagMap = {
    {"BU", "MM"}, // Burma; deprecated 1989-12-05
    {"DD", "DE"}, // German Democratic Republic; deprecated 1990-10-30
    {"FX", "FR"}, // Metropolitan France; deprecated 1997-07-14
    {"TP", "TL"}, // East Timor; deprecated 2002-05-20
    {"YD", "YE"}, // Democratic Yemen; deprecated 1990-08-14
    {"ZR", "CD"}  // Zaire; deprecated 1997-07-14
};

SemanticsActionEvent::SemanticsActionEvent(const SemanticsAction &type,
                                           int64_t viewId,
                                           int64_t nodeId,
                                           std::optional<std::any> arguments)
:type(type), viewId(viewId), nodeId(nodeId), arguments(arguments) {
}

SemanticsActionEvent SemanticsActionEvent::copyWith(std::optional<SemanticsAction> type,
                                                    std::optional<int64_t> viewId,
                                                    std::optional<int64_t> nodeId,
                                                    std::optional<std::any> arguments ) {
    SemanticsActionEvent event(
        type.has_value() ? type.value() : this->type,
        viewId.has_value() ? viewId.value() : this->viewId,
        nodeId.has_value() ? nodeId.value() : this->nodeId,
        arguments.has_value() ? arguments : this-> arguments
    );
    return event;
}

const std::optional<std::any> SemanticsActionEvent::_noArgumentPlaceholder = std::nullopt;

std::string toString(const ViewFocusState& state) {
    switch(state){
        case ViewFocusState::unfocused: return "unfocused";
        case ViewFocusState::focused: return "focused";
    }
}

std::string toString(const ViewFocusDirection& direction) {
    switch(direction){
        case ViewFocusDirection::undefined: return "undefined";
        case ViewFocusDirection::forward: return "forward";
        case ViewFocusDirection::backward: return "backward";
    }
}

ViewFocusEvent::ViewFocusEvent(int64_t viewId, ViewFocusState state,ViewFocusDirection direction)
    : viewId(viewId), state(state), direction(direction){}

std::string ViewFocusEvent::toString() const {
    std::stringstream ss;
    ss << "ViewFocusEvent(viewId: " << viewId
       << ", state: " << ::keels::toString(state)
       << ", , direction: " << ::keels::toString(direction);
    return ss.str();
}

_ViewConfiguration::_ViewConfiguration(double devicePixelRatio,
                                      const Size &size,
                                      const ViewPadding &viewInsets,
                                      const ViewPadding &viewPadding,
                                      const ViewPadding &systemGestureInsets,
                                      const ViewPadding &padding,
                                      const GestureSettings &gestureSettings,
                                      const std::vector<DisplayFeature> &displayFeatures,
                                      int64_t displayId):
displayId(displayId),devicePixelRatio(devicePixelRatio),size(size),
viewInsets(viewInsets),viewPadding(viewPadding),systemGestureInsets(systemGestureInsets),
padding(padding),gestureSettings(gestureSettings),displayFeatures(displayFeatures) {
}

std::shared_ptr<_ViewConfiguration> _ViewConfiguration::fromViewportMetrics(const ::flutter::ViewportMetrics& v) {
    return std::make_shared<_ViewConfiguration> (
        v.device_pixel_ratio,
        Size(v.physical_width, v.physical_height),
        ViewPadding(v.physical_view_inset_left,
                    v.physical_view_inset_top,
                    v.physical_view_inset_right,
                    v.physical_view_inset_bottom),
        ViewPadding(v.physical_padding_left,
                    v.physical_padding_top,
                    v.physical_padding_right,
                    v.physical_padding_bottom),
        ViewPadding(std::max(0.0,v.physical_system_gesture_inset_left),
                    std::max(0.0,v.physical_system_gesture_inset_top),
                    std::max(0.0,v.physical_system_gesture_inset_right),
                    std::max(0.0,v.physical_system_gesture_inset_bottom)),
        ViewPadding(std::max(0.0,v.physical_view_inset_left-v.physical_padding_left),
                    std::max(0.0,v.physical_padding_top-v.physical_view_inset_top),
                    std::max(0.0,v.physical_padding_right-v.physical_view_inset_right),
                    std::max(0.0,v.physical_padding_bottom-v.physical_view_inset_bottom)),
        GestureSettings(
            v.physical_touch_slop == ::keels::_kUnsetGestureSetting 
                ? std::nullopt
                : std::optional<double>(v.physical_touch_slop),
            std::nullopt),
        DisplayFeature::decodeDisplayFeatures(v.physical_display_features_bounds,
                                              v.physical_display_features_type,
                                              v.physical_display_features_state,
                                              v.device_pixel_ratio),
        v.display_id
    );
}

std::string _ViewConfiguration::toString() const {
    return "_ViewConfiguration[size: " + size.toString() + "]";
}

_PlatformConfiguration::_PlatformConfiguration(const AccessibilityFeatures &accessibilityFeatures,
                                               bool alwaysUse24HourFormat,
                                               bool semanticsEnabled,
                                               Brightness platformBrightness,
                                               double textScaleFactor,
                                               const std::vector<Locale> &locales,
                                               const std::optional<std::string> &defaultRouteName,
                                               const std::optional<std::string> &systemFontFamily,
                                               const std::optional<int64_t> &configurationId)
    :accessibilityFeatures(accessibilityFeatures),
     alwaysUse24HourFormat(alwaysUse24HourFormat),
     semanticsEnabled(semanticsEnabled),
     platformBrightness(platformBrightness),
     textScaleFactor(textScaleFactor),
     locales(locales),
     defaultRouteName(defaultRouteName),
     systemFontFamily(systemFontFamily),
     configurationId(configurationId) {}

_PlatformConfiguration _PlatformConfiguration::copyWith(const std::optional<AccessibilityFeatures> &accessibilityFeatures,
                                                        const std::optional<bool> &alwaysUse24HourFormat,
                                                        const std::optional<bool> &semanticsEnabled,
                                                        const std::optional<Brightness> &platformBrightness,
                                                        const std::optional<double>& textScaleFactor,
                                                        const std::optional<std::vector<Locale>>  &locales,
                                                        const std::optional<std::string> &defaultRouteName,
                                                        const std::optional<std::string> &systemFontFamily,
                                                        const std::optional<int64_t> &configurationId) {
    return _PlatformConfiguration(
        accessibilityFeatures.has_value() ? accessibilityFeatures.value() : this->accessibilityFeatures,
        alwaysUse24HourFormat.has_value() ? alwaysUse24HourFormat.value() : this->alwaysUse24HourFormat,
        semanticsEnabled.has_value() ? semanticsEnabled.value() : this->semanticsEnabled,
        platformBrightness.has_value() ? platformBrightness.value() : this->platformBrightness,
        textScaleFactor.has_value() ? textScaleFactor.value() : this->textScaleFactor,
        locales.has_value() ? locales.value() : this->locales,
        defaultRouteName.has_value() ? defaultRouteName : this->defaultRouteName,
        systemFontFamily.has_value() ? systemFontFamily : this->systemFontFamily,
        configurationId.has_value() ? configurationId : this->configurationId
    );
}

PlatformDispatcher::PlatformDispatcher() {
    _setNeedsReportTimings = [](bool value){
        //TODO, remove UIDartState;
        flutter::PlatformConfigurationNativeApi::SetNeedsReportTimings(value);
    };
}


// void PlatformDispatcher::dispatchPointerDataPacket(const flutter::PointerDataPacket& packet) {
//     if (onPointerDataPacket) {
//         onPointerDataPacket(packet);
//     }
// }

std::shared_ptr<FlutterView> PlatformDispatcher::view(int64_t id) {
    auto it = _views.find(id);
    if(it==_views.end()) return nullptr;
    return it->second;
}

std::shared_ptr<FlutterView> PlatformDispatcher::implicitView() {
    return view(::keels::_implicitViewId);
}

void PlatformDispatcher::_addView(int64_t id, std::shared_ptr<_ViewConfiguration> &viewConfiguration) {
    assert(_views.find(id)==_views.end());
    auto view = std::make_shared<FlutterView>(id, *this, viewConfiguration);
    _views[id] = view;
    if(_onMetricsChanged) {
        _onMetricsChanged();
    }
}

void PlatformDispatcher::_removeView(int64_t id) {
    assert(id != ::keels::_implicitViewId);
    if(id == ::keels::_implicitViewId){
        return;
    }
    assert(_views.find(id) != _views.end());
    _views.erase(id);
    if(_onMetricsChanged) {
        _onMetricsChanged();
    }
}

void PlatformDispatcher::_updateDisplays(const std::vector<Display> &displays) {
    _displays.clear();
    for(auto &d : displays) {
        _displays.insert(std::make_pair(d.id,d));
    }
    if(_onMetricsChanged) {
        _onMetricsChanged();
    }
}

void PlatformDispatcher::_updateWindowMetrics(int64_t viewId, std::shared_ptr<_ViewConfiguration> &viewConfiguration) {
    assert(_views.find(viewId) != _views.end());
    _views[viewId]->setViewConfiguration(viewConfiguration);
    if(_onMetricsChanged) {
        _onMetricsChanged();
    }
}

void  PlatformDispatcher::_beginFrame(int64_t microseconds) const {
    if(_onBeginFrame) {
        Duration d(microseconds);
        _onBeginFrame(d);
    }
}

void PlatformDispatcher::_drawFrame() const {
    if(_onDrawFrame) {
        _onDrawFrame();
    }
}


PlatformDispatcher& PlatformDispatcher::instance() {
    static std::unique_ptr<PlatformDispatcher> instance;
    if(!instance) {
        instance = std::unique_ptr<PlatformDispatcher>(new PlatformDispatcher);
    }
    return *instance;
}

PointerDataPacket PlatformDispatcher::_unpackPointerDataPacket(const ByteData &packet) {
    constexpr int64_t kStride = 8; //Int64List.bytesPerElement;
    constexpr int64_t kBytesPerPointerData = PlatformDispatcher::_kPointerDataFieldCount * kStride;
    constexpr bool _kFakeHostEndian = true; // littel endian
    int64_t length = packet.lengthInBytes() / kBytesPerPointerData;
    assert(length * kBytesPerPointerData == (int64_t)packet.lengthInBytes());
    std::vector<PointerData> data;
    data.reserve(length);
    for(int64_t i=0;i < length; i++){
        int64_t offset = i * _kPointerDataFieldCount;

        auto embedderId = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto timeStamp = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto change = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto kind = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto signalKind = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto device = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto pointerIdentifier = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto physicalX = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto physicalY = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto physicalDeltaX = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto physicalDeltaY = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto buttons = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto obscured = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto synthesized = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto pressure = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto pressureMin = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto pressureMax = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto distance = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto distanceMax = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto size = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto radiusMajor = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto radiusMinor = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto radiusMin = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto radiusMax = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto orientation = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto tilt = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto platformData = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto scrollDeltaX = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto scrollDeltaY = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto panX = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto panY = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto panDeltaX = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto panDeltaY = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto scale = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto rotation = ::keels::getFloat64(packet.data() + kStride * offset++, _kFakeHostEndian);
        auto viewId = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);

        data.emplace_back(viewId,
                          embedderId,
                          Duration(timeStamp),
                          static_cast<PointerChange>(change),
                          static_cast<PointerDeviceKind>(kind),
                          static_cast<PointerSignalKind>(signalKind),
                          device,
                          pointerIdentifier,
                          physicalX,
                          physicalY,
                          physicalDeltaX,
                          physicalDeltaY,
                          buttons,
                          obscured != 0,
                          synthesized != 0,
                          pressure,
                          pressureMin,
                          pressureMax,
                          distance,
                          distanceMax,
                          size,
                          radiusMajor,
                          radiusMinor,
                          radiusMin,
                          radiusMax,
                          orientation,
                          tilt,
                          platformData,
                          scrollDeltaX,
                          scrollDeltaY,
                          panX,
                          panY,
                          panDeltaX,
                          panDeltaY,
                          scale,
                          rotation);

    }
    return PointerDataPacket(std::move(data));
}

KeyData PlatformDispatcher::_unpackKeyData(const ByteData &packet) {
    constexpr int64_t kStride = 8;
    constexpr bool _kFakeHostEndian = true; // littel endian
    int64_t offset = 0;
    
    auto  charDataSize = ::keels::getUint64(packet.data() + kStride * offset++, _kFakeHostEndian);
    //TODO, utf8
    std::string_view character;
    if(charDataSize>0){
        auto ptr = packet.data() + kStride * (offset + _kKeyDataFieldCount);
        character = std::string_view((char*)ptr, charDataSize);
    }

    auto timeStamp = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
    auto type = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
    auto physical = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
    auto logical = ::keels::getInt64(packet.data() + kStride * offset++, _kFakeHostEndian);
    auto synthesized = ::keels::getUint64(packet.data() + kStride * offset++, _kFakeHostEndian);
    return KeyData( Duration(timeStamp),
                    static_cast<KeyEventType>(type),
                    physical,
                    logical,
                    character.empty() ? std::nullopt : std::optional<std::string>(std::string(character)),
                    synthesized != 0);
}

ChannelCallback PlatformDispatcher::_keyDataListener(KeyDataCallback onKeyData) {
    ChannelCallback cb = [&onKeyData](const std::optional<ByteData>& data,const PlatformMessageResponseCallback &callback) {
        auto fn=[&onKeyData, &callback](const KeyData &keyData) {
            bool handled = onKeyData(keyData);
            std::optional<ByteData> response = std::nullopt;
            if(handled) response = std::vector<uint8_t>{1};
            else response = std::vector<uint8_t>{0};
            callback(response);
        };
        auto keydata = _unpackKeyData(data.value());
        fn(keydata);
    };
    return cb;
}

void PlatformDispatcher::_dispatchPointerDataPacket(ByteData &packet) {
    if(_onPointerDataPacket) {
        auto data = ::keels::PlatformDispatcher::_unpackPointerDataPacket(packet);
        _onPointerDataPacket(data);
    }
}

void PlatformDispatcher::setOnKeyData(const KeyDataCallback& callback) {
    _onKeyData = callback;
    if (callback) {
        ::keels::channelBuffers.setListener(::keels::_kFlutterKeyDataChannel, _keyDataListener(callback));
    } else {
        ::keels::channelBuffers.clearListener(::keels::_kFlutterKeyDataChannel);
    }
}

void PlatformDispatcher::setOnReportTimings(const TimingsCallback& callback) {
    if((!callback) != (!_onReportTimings)) {
        _setNeedsReportTimings((bool)callback);
    }
    _onReportTimings = callback;
}

void PlatformDispatcher::_reportTimings(const std::vector<int64_t> &timings) const {
    assert(timings.size() % FrameTiming::_dataLength == 0);

    std::vector<FrameTiming> frameTimings {};
    for (size_t i = 0; i < timings.size(); i += FrameTiming::_dataLength) {
      frameTimings.emplace_back(FrameTiming(timings[i+0],
                                   timings[i+1],
                                   timings[i+2],
                                   timings[i+3],
                                   timings[i+4],
                                   timings[i+5],
                                   timings[i+6],
                                   timings[i+7],
                                   timings[i+8],
                                   timings[i+9],
                                   timings[i+10]));
    }
    if(!_onReportTimings) {
        _onReportTimings(frameTimings);
    }
}

void PlatformDispatcher::sendPlatformMessage(const std::string &name,
                                             const std::optional<ByteData> &data,
                                             const PlatformMessageResponseCallback &callback) const {
//TODO, c++ code should rewrite
//PlatformConfigurationNativeApi::SendPlatformMessage
}

void PlatformDispatcher::_respondToPlatformMessage(int64_t responseId, const std::optional<ByteData> &data) {
    //TODO, PlatformConfigurationNativeApi::RespondToPlatformMessage
}

void PlatformDispatcher::_dispatchPlatformMessage(const std::string &name, const std::optional<ByteData>& data, int64_t responseId) {
    if (name == ChannelBuffers::kControlChannelName) {
        if(data.has_value()){
            ::keels::channelBuffers.handleMessage(data.value());
            _respondToPlatformMessage(responseId, std::nullopt);  
        }
    } else if (_onPlatformMessage) {
        auto fn = [this, &responseId](const std::optional<ByteData> &responseData){
            this->_respondToPlatformMessage(responseId, responseData);
        };
        _onPlatformMessage(name, data, fn);
      } else {
        auto fn = [this, &responseId](const std::optional<ByteData> &responseData){
            this->_respondToPlatformMessage(responseId, responseData);
        };
        ::keels::channelBuffers.push(name, data,fn);
    }
}

void PlatformDispatcher::scheduleFrame() {
    //TODO, remove UIDartState
    ::flutter::PlatformConfigurationNativeApi::ScheduleFrame();
}

void PlatformDispatcher::scheduleWarmUpFrame(const VoidCallback &beginFrame, const VoidCallback &drawFrame) {
    beginFrame();
    drawFrame();
    ::flutter::PlatformConfigurationNativeApi::EndWarmUpFrame(); //TODO, UIDartState
}

const AccessibilityFeatures& PlatformDispatcher::accessibilityFeatures() const {
    return _configuration.accessibilityFeatures;
}

void PlatformDispatcher::_updateAccessibilityFeatures(int64_t values) {
    AccessibilityFeatures newFeatures(values);
    _PlatformConfiguration previousConfiguration = _configuration;
    if (newFeatures == previousConfiguration.accessibilityFeatures) {
      return;
    }
    _configuration = previousConfiguration.copyWith(newFeatures, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt, std::nullopt);
    if(_onPlatformConfigurationChanged) _onPlatformConfigurationChanged();
    if(_onAccessibilityFeaturesChanged) _onAccessibilityFeaturesChanged();
}

void PlatformDispatcher::updateSemantics(::flutter::SemanticsUpdate &update) {
    //TODO, remove UIDartState
    ::flutter::PlatformConfigurationNativeApi::UpdateSemantics(&update);
}

const Locale& PlatformDispatcher::locale() const {
    static Locale empty = Locale::fromSubtags(std::nullopt, std::nullopt);
    if(_configuration.locales.empty()) return empty;
    return _configuration.locales.front();
}

std::optional<Locale> PlatformDispatcher::computePlatformResolvedLocale(const std::vector<Locale> &supportedLocales) {
    std::vector<std::string> supportedLocalesData{};
    for (const Locale& locale : supportedLocales) {
      supportedLocalesData.push_back(locale.languageCode());
      auto cc = locale.countryCode();
      auto& sc = locale.scriptCode;
      supportedLocalesData.push_back(cc.has_value() ? cc.value() : std::string());
      supportedLocalesData.push_back(sc.has_value() ? sc.value() : std::string());
    }

    std::vector<std::string> result = _computePlatformResolvedLocale(supportedLocalesData);

    if (!result.empty()) {
      return Locale::fromSubtags(
        result[2] == "" ? std::nullopt : std::optional<std::string>(result[2]),
        result[1] == "" ? std::nullopt : std::optional<std::string>(result[1]),
        result[0]);
    }
    return std::nullopt;
}

std::vector<std::string> PlatformDispatcher::_computePlatformResolvedLocale(const std::vector<std::string> &supportedLocalesData) {
    //TODO, 
    //PlatformConfigurationNativeApi::ComputePlatformResolvedLocale
    return {};
}

void PlatformDispatcher::_updateLocales(const std::vector<std::string>& locales) {
    constexpr int64_t stringsPerLocale = 4;
    int64_t numLocales = static_cast<int64_t>(locales.size()) / stringsPerLocale;
    _PlatformConfiguration previousConfiguration = _configuration;

    std::vector<Locale> newLocales{};
    bool localesDiffer = !(numLocales == static_cast<int64_t>(previousConfiguration.locales.size()));
    for (int64_t localeIndex = 0; localeIndex < numLocales; localeIndex++) {
        const std::string& countryCode = locales[localeIndex * stringsPerLocale + 1];
        const std::string& scriptCode = locales[localeIndex * stringsPerLocale + 2];

        newLocales.emplace_back(Locale::fromSubtags(
            scriptCode.empty() ? std::nullopt : std::optional<std::string>(scriptCode),
            countryCode.empty() ? std::nullopt : std::optional<std::string>(countryCode),
            locales[localeIndex * stringsPerLocale]));
        if (!localesDiffer && !(newLocales[localeIndex] == previousConfiguration.locales[localeIndex])) {
            localesDiffer = true;
        }
    }
    if (!localesDiffer) {
        return;
    }
    _configuration = previousConfiguration.copyWith(std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::optional<std::vector<Locale>>(newLocales),
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt);
    if(_onPlatformConfigurationChanged) _onPlatformConfigurationChanged();
    if(_onLocaleChanged) _onLocaleChanged();
}

const std::string& PlatformDispatcher::initialLifecycleState() {
    _initialLifecycleStateAccessed = true;
    return _initialLifecycleState;
}

void PlatformDispatcher::_updateInitialLifecycleState(const std::string& state) {
    if (!_initialLifecycleStateAccessed) {
        _initialLifecycleState = state;
    }
}

void PlatformDispatcher::_updateUserSettingsData(std::string jsonData) {
    //TODO, parse json
}

void PlatformDispatcher::_updateSemanticsEnabled(bool enabled) {
    _PlatformConfiguration previousConfiguration = _configuration;
    if (previousConfiguration.semanticsEnabled == enabled) {
        return;
    }
    _configuration = previousConfiguration.copyWith(std::nullopt,
                                                    std::nullopt,
                                                    std::optional<bool>(enabled),
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt,
                                                    std::nullopt);
    if(_onPlatformConfigurationChanged) _onPlatformConfigurationChanged();
    if(_onSemanticsEnabledChanged) _onSemanticsEnabledChanged();
}

void PlatformDispatcher::_updateFrameData(int64_t frameNumber) {
    FrameData previous = _frameData;
    if (previous.frameNumber == frameNumber) {
      return;
    }
    _frameData = FrameData(frameNumber);
    if(_onFrameDataChanged) _onFrameDataChanged();
}

void PlatformDispatcher::_dispatchSemanticsAction(int64_t nodeId, int64_t action, const std::optional<ByteData>& args)
{
    if(_onSemanticsActionEvent) {
        SemanticsActionEvent event(SemanticsAction::fromIndex(action), 0, nodeId, args);
        _onSemanticsActionEvent(event);
    }
}

bool PlatformDispatcher::_dispatchError(const std::exception &exception) {
    if(_onError) return _onError(exception);
    return false;
}

std::string PlatformDispatcher::defaultRouteName() {
    //TODO, remove UIDartState
    return ::flutter::PlatformConfigurationNativeApi::DefaultRouteName();
}

double PlatformDispatcher::scaleFontSize(double unscaledFontSize) {
    assert(unscaledFontSize >= 0);
    assert(!std::isinf(unscaledFontSize));

    if (textScaleFactor() == 1.0) {
        return unscaledFontSize;
    }

    int64_t unscaledFloor = static_cast<int64_t>(unscaledFontSize);
    int64_t unscaledCeil = static_cast<int64_t>(unscaledFontSize+0.5);
    if (unscaledFloor == unscaledCeil) {
        auto scale = _scaleAndMemoize(unscaledFloor);
        if(scale.has_value()) return scale.value();
        else return  unscaledFontSize * textScaleFactor();
    }
    assert(unscaledCeil - unscaledFloor == 1);
    auto lower = _scaleAndMemoize(unscaledFloor);
    auto upper = _scaleAndMemoize(unscaledCeil);
    if(!lower.has_value() || !upper.has_value()) return unscaledFontSize * textScaleFactor();
    return lower.value() + (upper.value() - lower.value()) * (unscaledFontSize - unscaledFloor);
}

std::optional<double> PlatformDispatcher::_scaleAndMemoize(int64_t unscaledFontSize) {

    auto configurationId = _configuration.configurationId;
    if (configurationId == std::nullopt) {
        return std::nullopt;
    }
    auto valIt = _cachedFontSizes.find(unscaledFontSize);
    if(valIt != _cachedFontSizes.end()) {
        assert(valIt->second);
        return valIt->second;
    }
    double unscaledFontSizeDouble =  static_cast<double>(unscaledFontSize);
    double fontSize = PlatformDispatcher::_getScaledFontSize(unscaledFontSizeDouble, configurationId.value());
    
    if (fontSize >= 0) {
        _cachedFontSizes[unscaledFontSize] = fontSize;
        return fontSize;
    }
    return std::nullopt;
}

double PlatformDispatcher::_getScaledFontSize(double unscaledFontSize, int64_t configurationId) {
    //TODO,
    //PlatformConfigurationNativeApi::GetScaledFontSize
    return 0;
}




} // namespace keels
