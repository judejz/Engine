#include "binding.h"

namespace keels {
    std::unordered_map<BindingType, std::string> typeStringMap = {
        {BindingType::BindingBase, "BindingBase"},
        {BindingType::FooBinding, "FooBinding"},
        {BindingType::FooLibraryBinding, "FooLibraryBinding"}
    };

    std::string typeToString(BindingType type) {
        return typeStringMap[type];
    }

    std::optional<BindingType> BindingBase::debugInitializedType_ = std::nullopt;
    bool BindingBase::debugServiceExtensionsRegistered_ = false;
    bool BindingBase::debugZoneErrorsAreFatal_ = false;

    BindingType BindingBase::getType() {
        return BindingType::BindingBase;
    }

    bool BindingBase::getDebugConstructed() {
        return debugConstructed_;
    }

    BindingBase::BindingBase() {
        if (!kReleaseMode) {
            FlutterTimeline::startSync("Framework initialization");
        }

        // assert([&](){
        //     debugConstructed_ = true;
        //     return true;
        // }());

        // assert([](){
        //     if (debugInitializedType_.has_value()) {
        //         std::cout << "Binding is already initialized to" << typeToString(debugInitializedType_.value()) << std::endl;
        //     }
        //     return !debugInitializedType_.has_value();
        // }());
        // // TODO
        // // assert(debugInitializedType_.has_value());

        // // TODO
        // //assert(!debugServiceExtensionsRegistered_);
        // //assert(debugServiceExtensionsRegistered_);

        if (!kReleaseMode) {
            // TODO replace with lib/developer/extension.dart
            postEvent(
                "Flutter.FrameworkInitialization", 
                std::map<std::string, std::string>{}
            );
            FlutterTimeline::finishSync();
        }
    }

    void BindingBase::initInstances() {
        // TODO
        // assert(!debugInitializedType_.has_value());
        // assert([&](){
        //     // TODO the base class constructor does not call derived class methods.
        //     debugInitializedType_ = getType();
        //     debugBindingZone_ = Zone::getCurrent();
        //     return true;
        // }());
    }

    std::optional<BindingType> BindingBase::debugBindingType() {
        return debugInitializedType_;
    }

    bool BindingBase::debugCheckZone(std::string entryPoint) {
        assert([&](){
            assert([&](){
                if (!debugBindingZone_) {
                   std::cout << "debugCheckZone can only be used after the binding is fully initialized." << std::endl;
                }
                return debugInitializedType_.has_value();
            }());

            if (Zone::getCurrent() != debugBindingZone_) {
                // TODO replace with FlutterError
                std::cout << "The Flutter bindings were initialized in a different zone than is now being used." << std::endl;
                if (debugZoneErrorsAreFatal_) {
                    return false;
                }
            }
            return true;
        }());
        return true;
    }

    std::future<void> BindingBase::reassembleApplication() {
        return lockEvents([this]() -> std::future<void> {
            return performReassemble();
        });
    }

    std::future<void> BindingBase::performReassemble() {
        return std::async(std::launch::async, []() -> void {
            // TODO replace with FlutterError
        });
    }

    std::future<void> BindingBase::exitApplication() {
        return std::async(std::launch::async, []() -> void {
            std::exit(0);
        });
    }

    void BindingBase::initServiceExtensions() {
        assert(!debugServiceExtensionsRegistered_);

        assert([this](){
            registerSignalServiceExtension("reassemble", [this](){ return reassembleApplication(); });
            return true;
        }());

        if (!kReleaseMode) {
            if (!kIsWeb) {
                registerSignalServiceExtension("exit", [this](){ return exitApplication(); });
            }
            registerStringServiceExtension(
                "connectedVmServiceUri",
                []() -> std::future<std::string> {
                    return std::async(std::launch::async, []() -> std::string {
                        if (connectedVmServiceUri == nullptr) {
                            return "";
                        }
                        return *connectedVmServiceUri;
                    });
                },
                [](std::string uri) -> std::future<void> {
                    return std::async(std::launch::async, [uri]() -> void { 
                        connectedVmServiceUri = std::make_shared<std::string>(uri); 
                    });
                }
            );

            registerStringServiceExtension(
                "activeDevToolsServerAddress",
                []() -> std::future<std::string> {
                    return std::async(std::launch::async, []() -> std::string { 
                        if (activeDevToolsServerAddress == nullptr) {
                            return "";
                        }
                        return *activeDevToolsServerAddress; 
                    });
                },
                [](std::string serverAddress) -> std::future<void> {
                    return std::async(std::launch::async, [serverAddress]() -> void { 
                        activeDevToolsServerAddress = std::make_shared<std::string>(serverAddress); 
                    });
                }
            );
        }

        assert([this](){
            registerServiceExtension(
                "platformOverride",
                [this](const std::map<std::string, std::string>& parameters) -> std::future<std::map<std::string, std::string>> {
                    return std::async(std::launch::async, [this, parameters]() -> std::map<std::string, std::string> {
                        if (parameters.find("value") != parameters.end()) {
                            std::string value = parameters.at("value");
                            debugDefaultTargetPlatformOverride_ = std::nullopt;
                            for (const auto& pair : targetPlatformName) {
                                if (targetPlatformToString(pair.first) == value) {
                                    debugDefaultTargetPlatformOverride_ = pair.first;
                                    break;
                                }
                            }
                            // TODO
                            postExtensionStateChangedEvent("platformOverride", targetPlatformToString(getDefaultTargetPlatform()));
                            std::async(std::launch::async, [this](){
                                return reassembleApplication();
                            });
                        }
                        return std::map<std::string, std::string> { {"value", targetPlatformToString(getDefaultTargetPlatform())} };
                    });
                }
            );

            registerServiceExtension(
                "brightnessOverride",
                [this](const std::map<std::string, std::string>& parameters) -> std::future<std::map<std::string, std::string>> {
                    return std::async(std::launch::async, [this, parameters]() -> std::map<std::string, std::string> {
                        if (parameters.find("value") != parameters.end()) {
                            std::string value = parameters.at("value");
                            if (value == "Brightness.light") {
                                debugBrightnessOverride = std::make_shared<Brightness>(Brightness::light);
                            } else if (value == "Brightness.dark") {
                                debugBrightnessOverride = std::make_shared<Brightness>(Brightness::dark);
                            } else {
                                debugBrightnessOverride = nullptr;
                            }
                            auto brightnessString = brightnessToString(Brightness::light);
                            if (debugBrightnessOverride == nullptr) {
                                brightnessString = brightnessToString(getPlatformDispatcher().platformBrightness());
                            }
                            postExtensionStateChangedEvent("brightnessOverride", brightnessString);
                            std::async(std::launch::async, [this](){return reassembleApplication();});
                        }
                        auto brightnessString = brightnessToString(Brightness::light);
                        if (debugBrightnessOverride == nullptr) {
                            brightnessString = brightnessToString(getPlatformDispatcher().platformBrightness());
                        }
                        return std::map<std::string, std::string> { {"value", brightnessString} };
                    });
                }
            );
            return true;
        }());

        assert([](){
            debugServiceExtensionsRegistered_ = true;
            return true;
        }());
    }

    bool BindingBase::locked() const {
        return lockCount_ > 0;
    }

    void BindingBase::unlocked() {
        assert(!locked());
    }

    std::future<void> BindingBase::lockEvents(std::function<std::future<void>()> callback) {
        // TODO std::cout replace with TimelineTask in lib/developer/timeline.dart
        if (!kReleaseMode) {
            std::cout << "Lock events start" << std::endl;
        }
        lockCount_ += 1;
        std::future<void> future = callback();
        future.get();
        lockCount_ -= 1;
        if (locked()) {
            if (!kReleaseMode) {
                std::cout << "Lock events finish" << std::endl;
            }
            unlocked();
        }

        return future;
    }

    void BindingBase::registerSignalServiceExtension(const std::string &name, const AsyncCallback &callback) {
        registerServiceExtension(name, [callback](const std::map<std::string, std::string> &parameters) -> std::future<std::map<std::string, std::string>> {
            return std::async(std::launch::async, [callback]() -> std::map<std::string, std::string> {
                callback();
                return std::map<std::string, std::string>{};
            });
        });
    }

    void BindingBase::registerBoolServiceExtension(
        const std::string &name,
        const AsyncValueGetter<bool> &getter,
        const AsyncValueSetter<bool> &setter) {
        registerServiceExtension(name, [this, name, getter, setter](const std::map<std::string, std::string> &parameters) -> std::future<std::map<std::string, std::string>> {
            return std::async(std::launch::async, [this, name, getter, setter, parameters]() -> std::map<std::string, std::string> {
                if (parameters.count("enabled")) {
                    auto enabledParam = parameters.at("enabled") == "true";
                    setter(enabledParam);
                    auto value = getter().get();
                    postExtensionStateChangedEvent(name, value ? "true" : "false");
                }
                auto value = getter().get();
                return std::map<std::string, std::string>{{"enabled", value ? "true" : "false"}};
            });    
        });
    }

    void BindingBase::registerNumericServiceExtension(
        const std::string &name,
        const AsyncValueGetter<double> &getter,
        const AsyncValueSetter<double> &setter) {
        registerServiceExtension(name, [name, getter, setter](const std::map<std::string, std::string> &parameters) -> std::future<std::map<std::string, std::string>> {
            return std::async(std::launch::async, [name, parameters, getter, setter]() -> std::map<std::string, std::string> {
                if (parameters.count(name)) {
                    auto param = std::stod(parameters.at(name));
                    setter(param);
                }
                auto value = getter().get();
                return std::map<std::string, std::string>{{name, std::to_string(value)}};
            });   
        });
    }

    void BindingBase::registerStringServiceExtension(
        const std::string &name,
        const AsyncValueGetter<std::string> &getter,
        const AsyncValueSetter<std::string> &setter) {
        registerServiceExtension(
            name,
            [this, name, getter, setter](const std::map<std::string, std::string>& parameters) {
                if (parameters.count("value")) {
                    auto param = parameters.at("value");
                    setter(param);
                }
                return std::async(std::launch::async, [this, parameters, name, getter, setter](){
                    if (parameters.find("value") != parameters.end()) {
                        auto param = parameters.at("value");
                        std::async(std::launch::async, setter, std::ref(param));
                        postExtensionStateChangedEvent(name, getter().get());
                    }
                    return std::map<std::string, std::string> {{"value",  getter().get()}};
            });
        });
    }

    void BindingBase::registerServiceExtension(const std::string &name, const ServiceExtensionCallback& callback) {
        std::string methodName = "ext.flutter." + name;
        // TODO mock developer.registerExtension
        auto handler = [methodName, callback](std::string& method, std::map<std::string, std::string>& parameters) -> std::future<ServiceExtensionResponse> {
            return std::async(std::launch::async, [methodName, callback, method, parameters]()-> ServiceExtensionResponse {
                assert(method == methodName);
                assert([method](){
                    if (debugInstrumentationEnabled) {
                        std::cout << "service extension method received: " << method << std::endl;
                    }
                    return true;
                }());
                debugInstrumentAction<int>("Wait for outer event loop",
                    [](){ 
                        return std::async(std::launch::async, [](){
                            return std::make_optional(1);
                        }
                    );
                }).get();

                auto future = callback(parameters);
                std::map<std::string, std::string> result = future.get();
                result["type"] = "_extensionType";
                result["method"] = method;
                nlohmann::json jsonResult = result;
                return ServiceExtensionResponse(jsonResult.dump(4));
            });
        };
        registerExtension(methodName, handler);
    }

    void BindingBase::postExtensionStateChangedEvent(const std::string &name, const std::string &value) {
        postEvent(
            "Flutter.ServiceExtensionStateChanged", 
            std::map<std::string, std::string>{
                {"extension", "ext.flutter." + name}, 
                {"value", value}
            }
        );
    }

    void BindingBase::postEvent(const std::string &eventKind, const std::map<std::string, std::string> &eventData) {
        ::keels::postEvent<std::string, std::string>(eventKind, eventData);
    }

    std::shared_ptr<SingletonFlutterWindow> BindingBase::getWindow() {
        return window;
    }

    PlatformDispatcher& BindingBase::getPlatformDispatcher() {
        return PlatformDispatcher::instance();
    }

} // namespace keels