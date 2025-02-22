#ifndef FLUTTER_LIB_FOUNDATION_BINDING_H_
#define FLUTTER_LIB_FOUNDATION_BINDING_H_

#include "basic_types.h"
#include "timeline.h"
#include "constants.h"
#include "debug.h"
#include "utils.h"
#include "platform.h"
#include "flutter/lib/developer/extension.h"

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

    using ServiceExtensionCallback = std::function<std::future<std::map<std::string, std::string>>(const std::map<std::string, std::string>&)>;

    class BindingBase {
    public:
        BindingBase();

        std::future<void> reassembleApplication();

        std::future<void> exitApplication();

        virtual ~BindingBase() = default;

        virtual BindingType getType();

        static bool debugZoneErrorsAreFatal_;

        static std::optional<BindingType> debugBindingType();

        bool debugCheckZone(std::string entryPoint);

        bool locked() const;

        void unlocked();

        bool getDebugConstructed();

        // Lock events and execute callbacks
        std::future<void> lockEvents(std::function<std::future<void>()> callback);


        virtual void initInstances();

        virtual void initServiceExtensions();

        void registerServiceExtension(
            const std::string &name,
            const ServiceExtensionCallback &callback);

        void registerSignalServiceExtension(
            const std::string &name,
            const AsyncCallback &callback);

        void registerBoolServiceExtension(
            const std::string &name,
            const AsyncValueGetter<bool> &getter,
            const AsyncValueSetter<bool> &setter);

        void registerNumericServiceExtension(
            const std::string &name,
            const AsyncValueGetter<double> &getter,
            const AsyncValueSetter<double> &setter);

        void registerStringServiceExtension(
            const std::string &name,
            const AsyncValueGetter<std::string> &getter,
            const AsyncValueSetter<std::string> &setter);

        template <typename T>
        static std::shared_ptr<T> checkInstance(std::shared_ptr<T>& instance);

    private:
        bool debugConstructed_ = false;
        std::shared_ptr<Zone> debugBindingZone_;
        int lockCount_ = 0;

        std::future<void> performReassemble();
        void postExtensionStateChangedEvent(const std::string &name, const std::string &value);

        static std::optional<BindingType> debugInitializedType_;
        static bool debugServiceExtensionsRegistered_;
    };

    template <typename T>
    std::shared_ptr<T> BindingBase::checkInstance(std::shared_ptr<T>& instance) {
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

            if (instance->debugConstructed_ && !debugInitializedType_.has_value()) {
                // TODO replace with FlutterError
                std::cerr << "Binding initialized without calling initInstances." << std::endl;
                return false;
            }

            if (!instance->debugConstructed_) {
                // TODO replace with FlutterError
                std::cerr << "Binding did not complete initialization." << std::endl;
                return false;
            }
            return true;
        }());
        return instance;
    }
}

#endif // FLUTTER_LIB_FOUNDATION_BINDING_H_