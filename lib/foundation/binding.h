#ifndef FLUTTER_LIB_FOUNDATION_BINDING_H_
#define FLUTTER_LIB_FOUNDATION_BINDING_H_

#include "basic_types.h"
#include "timeline.h"
#include "constants.h"
#include "debug.h"
#include "utils.h"
#include "platform.h"
#include "flutter/lib/developer/extension.h"
#include "flutter/lib/ui/singleton_flutter_window.h"
#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window.h"

#include <string>
#include <map>
#include <functional>
#include <memory>
#include <optional>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <iostream>
#include <any>


namespace keels {
    enum class BindingType {
        BindingBase,
        FooBinding,
        FooLibraryBinding
    };

    // Define the mapping of enumeration values to strings
    extern std::unordered_map<BindingType, std::string> typeStringMap;
    // Convert enumeration values to strings
    extern std::string typeToString(BindingType type);

    // Signature for service extensions.
    using ServiceExtensionCallback = std::function<std::future<std::map<std::string, std::string>>(const std::map<std::string, std::string>&)>;

    // Base class for mixins that provide singleton services.
    class BindingBase {
    public:
        // Default abstract constructor for bindings.
        BindingBase();

        // Cause the entire application to redraw, e.g. after a hot reload.
        std::future<void> reassembleApplication();

        std::future<void> exitApplication();

        virtual ~BindingBase() = default;

        virtual BindingType getType();

        // Whether [debugCheckZone] should throw (true) or just report the error (false).
        static bool debugZoneErrorsAreFatal_;

        // In debug builds, the type of the current binding, if any, or else null.
        static std::optional<BindingType> debugBindingType();

        // Checks that the current [Zone] is the same as that which was used to initialize the binding.
        bool debugCheckZone(std::string entryPoint);

        // Whether [lockEvents] is currently locking events.
        virtual bool locked() const;

        // Called by [lockEvents] when events get unlocked.
        virtual void unlocked();

        bool getDebugConstructed();

        // Locks the dispatching of asynchronous events and callbacks until the callback's future completes.
        std::future<void> lockEvents(std::function<std::future<void>()> callback);

        // The initialization method. Subclasses override this method to hook into the platform and otherwise configure their services. Subclasses must call "super.initInstances()".
        virtual void initInstances();

        // Called when the binding is initialized, to register service extensions.
        virtual void initServiceExtensions();

        // Registers a service extension method with the given name (full name "ext.flutter.name").
        virtual void registerServiceExtension(
            const std::string& name,
            const ServiceExtensionCallback& callback
        );

        // Registers a service extension method with the given name (full name "ext.flutter.name"), which takes no arguments and returns no value.
        void registerSignalServiceExtension(
            const std::string &name,
            const AsyncCallback &callback
        );

        // Registers a service extension method with the given name (full name "ext.flutter.name"), 
        // which takes a single argument "enabled" which can have the value "true" or the value "false"
        // or can be omitted to read the current value. (Any value other
        // than "true" is considered equivalent to "false". Other arguments are ignored.)
        void registerBoolServiceExtension(
            const std::string &name,
            const AsyncValueGetter<bool> &getter,
            const AsyncValueSetter<bool> &setter
        );

        // Registers a service extension method with the given name (full
        // name "ext.flutter.name"), which takes a single argument with the
        // same name as the method which, if present, must have a value
        // that can be parsed by [double.parse], and can be omitted to read
        // the current value. (Other arguments are ignored.)
        void registerNumericServiceExtension(
            const std::string &name,
            const AsyncValueGetter<double> &getter,
            const AsyncValueSetter<double> &setter
        );

        // Registers a service extension method with the given name (full name
        // "ext.flutter.name"), which optionally takes a single argument with the
        // name "value". If the argument is omitted, the value is to be read,
        // otherwise it is to be set. Returns the current value.
        void registerStringServiceExtension(
            const std::string &name,
            const AsyncValueGetter<std::string> &getter,
            const AsyncValueSetter<std::string> &setter
        );

        // Deprecated. Will be removed in a future version of Flutter.
        //
        // This property has been deprecated to prepare for Flutter's upcoming
        // support for multiple views and multiple windows.
        //
        // It represents the main view for applications where there is only one
        // view, such as applications designed for single-display mobile devices.
        // If the embedder supports multiple views, it points to the first view
        // created which is assumed to be the main view. It throws if no view has
        // been created yet or if the first view has been removed again.
        //
        // The following options exists to migrate code that relies on accessing
        // this deprecated property:
        //
        // If a [BuildContext] is available, consider looking up the current
        // [FlutterView] associated with that context via [View.of]. It gives access
        // to the same functionality as this deprecated property. However, the
        // platform-specific functionality has moved to the [PlatformDispatcher],
        // which may be accessed from the view returned by [View.of] via
        // [FlutterView.platformDispatcher]. Using [View.of] with a [BuildContext] is
        // the preferred option to migrate away from this deprecated [window]
        // property.
        //
        // If no context is available to look up a [FlutterView], the
        // [platformDispatcher] exposed by this binding can be used directly for
        // platform-specific functionality. It also maintains a list of all available
        // [FlutterView]s in [PlatformDispatcher.views] to access view-specific
        // functionality without a context.
        //
        // See also:
        //
        // * [View.of] to access view-specific functionality on the [FlutterView]
        //   associated with the provided [BuildContext].
        // * [FlutterView.platformDispatcher] to access platform-specific
        //   functionality from a given [FlutterView].
        // * [platformDispatcher] on this binding to access the [PlatformDispatcher],
        //   which provides platform-specific functionality.
        std::shared_ptr<SingletonFlutterWindow> getWindow();

        // The [ui.PlatformDispatcher] to which this binding is bound.
        //
        // A number of additional bindings are defined as extensions of
        // [BindingBase], e.g., [ServicesBinding], [RendererBinding], and
        // [WidgetsBinding]. Each of these bindings define behaviors that interact
        // with a [ui.PlatformDispatcher], e.g., [ServicesBinding] registers
        // listeners with the [ChannelBuffers], [RendererBinding]
        // registers [ui.PlatformDispatcher.onMetricsChanged],
        // [ui.PlatformDispatcher.onTextScaleFactorChanged], and [SemanticsBinding]
        // registers [ui.PlatformDispatcher.onSemanticsEnabledChanged],
        // [ui.PlatformDispatcher.onSemanticsActionEvent], and
        // [ui.PlatformDispatcher.onAccessibilityFeaturesChanged] handlers.
        //
        // Each of these other bindings could individually access a
        // [ui.PlatformDispatcher] statically, but that would preclude the ability to
        // test these behaviors with a fake platform dispatcher for verification
        // purposes. Therefore, [BindingBase] exposes this [ui.PlatformDispatcher]
        // for use by other bindings. A subclass of [BindingBase], such as
        // [TestWidgetsFlutterBinding], can override this accessor to return a
        // different [ui.PlatformDispatcher] implementation.
        PlatformDispatcher& getPlatformDispatcher();
        // A method that shows a useful error message if the given binding instance is not initialized.
        template <typename T>
        static std::unique_ptr<T>& checkInstance(std::unique_ptr<T>& instance);
    
    protected:
        bool debugConstructed_ = false;
        std::shared_ptr<Zone> debugBindingZone_;
        int lockCount_ = 0;

        // This method is called by [reassembleApplication] to actually cause the application to reassemble, e.g. after a hot reload.
        virtual std::future<void> performReassemble();
        void postExtensionStateChangedEvent(const std::string &name, const std::string &value);
        
        virtual void postEvent(const std::string &eventKind, const std::map<std::string, std::string> &eventData);

        static std::optional<BindingType> debugInitializedType_;
        static bool debugServiceExtensionsRegistered_;
    };

    template <typename T>
    std::unique_ptr<T>& BindingBase::checkInstance(std::unique_ptr<T>& instance) {
            assert([&](){
                if (!debugInitializedType_.has_value() && !instance) {
                    // TODO replace with FlutterError
                    std::cerr << "Binding has not yet been initialized." << std::endl;
                    return false;
                }

                if (!instance) {
                    assert(!debugInitializedType_.has_value());
                    // TODO replace with FlutterError
                    std::cerr << "Binding mixin instance is null but bindings are already initialized." << std::endl;
                    return false;
                }

                // if (instance->debugConstructed_ && !debugInitializedType_.has_value()) {
                //     // TODO replace with FlutterError
                //     std::cerr << "Binding initialized without calling initInstances." << std::endl;
                //     return false;
                // }

                // if (!instance->debugConstructed_) {
                //     // TODO replace with FlutterError
                //     std::cerr << "Binding did not complete initialization." << std::endl;
                //     return false;
                // }
                return true;
            }());
            return instance;
        }
}

#endif // FLUTTER_LIB_FOUNDATION_BINDING_H_