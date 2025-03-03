#ifndef FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_H_
#define FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_H_
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels{

/// Deprecated. Will be removed in a future version of Flutter.
///
/// This class is deprecated to prepare for Flutter's upcoming support for
/// multiple views and eventually multiple windows.
///
/// This class has been split into two classes: [FlutterView] and
/// [PlatformDispatcher]. A [FlutterView] gives an application access to
/// view-specific functionality while the [PlatformDispatcher] contains
/// platform-specific functionality that applies to all views.
///
/// This class backs the global [window] singleton, which is also deprecated.
/// See the docs on [window] for migration options.
///
/// See also:
///
/// * [FlutterView], which gives an application access to view-specific
///   functionality.
/// * [PlatformDispatcher], which gives an application access to
///   platform-specific functionality.
class SingletonFlutterWindow: public FlutterView {
public:
    SingletonFlutterWindow();

    /// Gets its configuration from the FlutterView with the same ID if it exists.
    std::shared_ptr<_ViewConfiguration> viewConfiguration() const override;

    /// A callback that is invoked whenever the [devicePixelRatio],
    /// [physicalSize], [padding], [viewInsets], [PlatformDispatcher.views], or
    /// [systemGestureInsets] values change.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// When using the Flutter framework, the [MediaQuery] widget exposes much of
    /// these metrics. Using [MediaQuery.of] to obtain them allows the framework
    /// to automatically rebuild widgets that depend on them, without having to
    /// manage the [onMetricsChanged] callback.
    ///
    /// See [PlatformDispatcher.onMetricsChanged] for more information.
    const VoidCallback& onMetricsChanged() const;
    void setOnMetricsChanged(const VoidCallback&cb);


    /// The system-reported default locale of the device.
    ///
    /// {@template dart.ui.window.accessorForwardWarning}
    /// Accessing this value returns the value contained in the
    /// [PlatformDispatcher] singleton, so instead of getting it from here, you
    /// should consider getting it from
    /// `WidgetsBinding.instance.platformDispatcher` instead (or, when
    /// `WidgetsBinding` isn't available, from [PlatformDispatcher.instance]). The
    /// reason this value forwards to the [PlatformDispatcher] is to provide
    /// convenience for applications that only use a single main window.
    /// {@endtemplate}
    ///
    /// This establishes the language and formatting conventions that window
    /// should, if possible, use to render their user interface.
    ///
    /// This is the first locale selected by the user and is the user's primary
    /// locale (the locale the device UI is displayed in)
    ///
    /// This is equivalent to `locales.first` and will provide an empty non-null
    /// locale if the [locales] list has not been set or is empty.
    const Locale& locale() const;

    /// The full system-reported supported locales of the device.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This establishes the language and formatting conventions that window
    /// should, if possible, use to render their user interface.
    ///
    /// The list is ordered in order of priority, with lower-indexed locales being
    /// preferred over higher-indexed ones. The first element is the primary [locale].
    ///
    /// The [onLocaleChanged] callback is called whenever this value changes.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this value changes.
    const std::vector<Locale>& locales() const;

    /// Performs the platform-native locale resolution.
    ///
    /// Each platform may return different results.
    ///
    /// If the platform fails to resolve a locale, then this will return null.
    ///
    /// This method returns synchronously and is a direct call to
    /// platform specific APIs without invoking method channels.
    std::optional<Locale> computePlatformResolvedLocale(const std::vector<Locale> &supportedLocales);

    /// A callback that is invoked whenever [locale] changes value.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this callback is invoked.
    const VoidCallback& onLocaleChanged() const;
    void setOnLocaleChanged(const VoidCallback& cb);

    /// The lifecycle state immediately after dart isolate initialization.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This property will not be updated as the lifecycle changes.
    ///
    /// It is used to initialize [SchedulerBinding.lifecycleState] at startup
    /// with any buffered lifecycle state events.
    const std::string& initialLifecycleState();

    /// The system-reported text scale.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This establishes the text scaling factor to use when rendering text,
    /// according to the user's platform preferences.
    ///
    /// The [onTextScaleFactorChanged] callback is called whenever this value
    /// changes.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this value changes.
    double textScaleFactor() const;

    /// Whether the spell check service is supported on the current platform.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This option is used by [EditableTextState] to define its
    /// [SpellCheckConfiguration] when spell check is enabled, but no spell check
    /// service is specified.
    bool nativeSpellCheckServiceDefined() const;

    /// Whether briefly displaying the characters as you type in obscured text
    /// fields is enabled in system settings.
    ///
    /// See also:
    ///
    ///  * [EditableText.obscureText], which when set to true hides the text in
    ///    the text field.
    bool brieflyShowPassword() const;

    /// The setting indicating whether time should always be shown in the 24-hour
    /// format.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This option is used by [showTimePicker].
    bool alwaysUse24HourFormat() const;

    /// A callback that is invoked whenever [textScaleFactor] changes value.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this callback is invoked.
    const VoidCallback& onTextScaleFactorChanged() const;
    void setOnTextScaleFactorChanged(const VoidCallback& cb);

    /// The setting indicating the current brightness mode of the host platform.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// If the platform has no preference, [platformBrightness] defaults to
    /// [Brightness.light].
    Brightness platformBrightness() const;

    /// A callback that is invoked whenever [platformBrightness] changes value.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this callback is invoked.
    const VoidCallback& onPlatformBrightnessChanged() const;
    void setOnPlatformBrightnessChanged(const VoidCallback& cb);

    /// The setting indicating the system font of the host platform.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    const std::optional<std::string>& systemFontFamily() const; 

    /// A callback that is invoked whenever [systemFontFamily] changes value.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [WidgetsBindingObserver], for a mechanism at the widgets layer to
    ///    observe when this callback is invoked.
    const VoidCallback& onSystemFontFamilyChanged() const;
    void setOnSystemFontFamilyChanged(const VoidCallback& cb);

    /// A callback that is invoked to notify the window that it is an appropriate
    /// time to provide a scene using the [SceneBuilder] API and the [render]
    /// method.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// When possible, this is driven by the hardware VSync signal. This is only
    /// called if [scheduleFrame] has been called since the last time this
    /// callback was invoked.
    ///
    /// The [onDrawFrame] callback is invoked immediately after [onBeginFrame],
    /// after draining any microtasks (e.g. completions of any [Future]s) queued
    /// by the [onBeginFrame] handler.
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [SchedulerBinding], the Flutter framework class which manages the
    ///    scheduling of frames.
    ///  * [RendererBinding], the Flutter framework class which manages layout and
    ///    painting.
    const FrameCallback& onBeginFrame() const;
    void setOnBeginFrame(const FrameCallback& cb);

    /// A callback that is invoked for each frame after [onBeginFrame] has
    /// completed and after the microtask queue has been drained.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This can be used to implement a second phase of frame rendering that
    /// happens after any deferred work queued by the [onBeginFrame] phase.
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [SchedulerBinding], the Flutter framework class which manages the
    ///    scheduling of frames.
    ///  * [RendererBinding], the Flutter framework class which manages layout and
    ///    painting.
    const VoidCallback& onDrawFrame();
    void setOnDrawFrame(const VoidCallback& cb);

    /// A callback that is invoked to report the [FrameTiming] of recently
    /// rasterized frames.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// It's preferred to use [SchedulerBinding.addTimingsCallback] than to use
    /// [PlatformDispatcher.onReportTimings] directly because
    /// [SchedulerBinding.addTimingsCallback] allows multiple callbacks.
    ///
    /// This can be used to see if the window has missed frames (through
    /// [FrameTiming.buildDuration] and [FrameTiming.rasterDuration]), or high
    /// latencies (through [FrameTiming.totalSpan]).
    ///
    /// Unlike [Timeline], the timing information here is available in the release
    /// mode (additional to the profile and the debug mode). Hence this can be
    /// used to monitor the application's performance in the wild.
    ///
    /// {@macro dart.ui.TimingsCallback.list}
    ///
    /// If this is null, no additional work will be done. If this is not null,
    /// Flutter spends less than 0.1ms every 1 second to report the timings
    /// (measured on iPhone6S). The 0.1ms is about 0.6% of 16ms (frame budget for
    /// 60fps), or 0.01% CPU usage per second.
    const TimingsCallback& onReportTimings() const;
    void setOnReportTimings(const TimingsCallback& cb);

    /// A callback that is invoked when pointer data is available.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    ///
    /// See also:
    ///
    ///  * [GestureBinding], the Flutter framework class which manages pointer
    ///    events.
    const PointerDataPacketCallback& onPointerDataPacket();
    void setOnPointerDataPacket(const PointerDataPacketCallback& cb);

    /// A callback that is invoked when key data is available.
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    const KeyDataCallback& onKeyData();
    void setOnKeyData(const KeyDataCallback& cb);

    /// The route or path that the embedder requested when the application was
    /// launched.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// This will be the string "`/`" if no particular route was requested.
    ///
    /// ## Android
    ///
    /// On Android, the initial route can be set on the [initialRoute](/javadoc/io/flutter/embedding/android/FlutterActivity.NewEngineIntentBuilder.html#initialRoute-java.lang.String-)
    /// method of the [FlutterActivity](/javadoc/io/flutter/embedding/android/FlutterActivity.html)'s
    /// intent builder.
    ///
    /// On a standalone engine, see https://flutter.dev/docs/development/add-to-app/android/add-flutter-screen#initial-route-with-a-cached-engine.
    ///
    /// ## iOS
    ///
    /// On iOS, the initial route can be set with the
    /// [`FlutterViewController.setInitialRoute`](/ios-embedder/interface_flutter_view_controller.html#a7f269c2da73312f856d42611cc12a33f)
    /// initializer.
    ///
    /// On a standalone engine, see https://flutter.dev/docs/development/add-to-app/ios/add-flutter-screen#route.
    ///
    /// See also:
    ///
    ///  * [Navigator], a widget that handles routing.
    ///  * [SystemChannels.navigation], which handles subsequent navigation
    ///    requests from the embedder.
    std::string defaultRouteName();

    /// Requests that, at the next appropriate opportunity, the [onBeginFrame] and
    /// [onDrawFrame] callbacks be invoked.
    ///
    /// {@template dart.ui.window.functionForwardWarning}
    /// Calling this function forwards the call to the same function on the
    /// [PlatformDispatcher] singleton, so instead of calling it here, you should
    /// consider calling it on `WidgetsBinding.instance.platformDispatcher` instead (or, when
    /// `WidgetsBinding` isn't available, on [PlatformDispatcher.instance]). The
    /// reason this function forwards to the [PlatformDispatcher] is to provide
    /// convenience for applications that only use a single main window.
    /// {@endtemplate}
    ///
    /// See also:
    ///
    /// * [SchedulerBinding], the Flutter framework class which manages the
    ///   scheduling of frames.
    void scheduleFrame();

    /// Whether the user has requested that [updateSemantics] be called when
    /// the semantic contents of window changes.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The [onSemanticsEnabledChanged] callback is called whenever this value
    /// changes.
    bool semanticsEnabled() const;

    /// A callback that is invoked when the value of [semanticsEnabled] changes.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    const VoidCallback& onSemanticsEnabledChanged() const;
    void setOnSemanticsEnabledChanged(const VoidCallback& cb);

    /// The [FrameData] object for the current frame.
    const FrameData& frameData() const;

    /// A callback that is invoked when the window updates the [FrameData].
    const VoidCallback& onFrameDataChanged() const;
    void setOnFrameDataChanged(const VoidCallback& cb);

    /// Additional accessibility features that may be enabled by the platform.
    const AccessibilityFeatures& accessibilityFeatures() const;

    /// A callback that is invoked when the value of [accessibilityFeatures] changes.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    const VoidCallback& onAccessibilityFeaturesChanged() const;
    void setOnAccessibilityFeaturesChanged(const VoidCallback& cb);

    /// Sends a message to a platform-specific plugin.
    ///
    /// {@macro dart.ui.window.functionForwardWarning}
    ///
    /// The `name` parameter determines which plugin receives the message. The
    /// `data` parameter contains the message payload and is typically UTF-8
    /// encoded JSON but can be arbitrary data. If the plugin replies to the
    /// message, `callback` will be called with the response.
    ///
    /// The framework invokes [callback] in the same zone in which this method
    /// was called.
    void sendPlatformMessage(const std::string &name,
                             const std::optional<ByteData> &data,
                             const PlatformMessageResponseCallback &callback) const;

    /// Deprecated. Migrate to [ChannelBuffers.setListener] instead.
    ///
    /// Called whenever this window receives a message from a platform-specific
    /// plugin.
    ///
    /// {@macro dart.ui.window.accessorForwardWarning}
    ///
    /// The `name` parameter determines which plugin sent the message. The `data`
    /// parameter is the payload and is typically UTF-8 encoded JSON but can be
    /// arbitrary data.
    ///
    /// Message handlers must call the function given in the `callback` parameter.
    /// If the handler does not need to respond, the handler should pass null to
    /// the callback.
    ///
    /// The framework invokes this callback in the same zone in which the
    /// callback was set.
    const PlatformMessageCallback& onPlatformMessage() const;
    void setOnPlatformMessage(const PlatformMessageCallback& cb);
};

#ifndef FLUTTER_LIB_UI_SINGLETON_FLUTTER_WINDOW_CC_ 
extern std::shared_ptr<SingletonFlutterWindow> window;
#endif

}
#endif
        
