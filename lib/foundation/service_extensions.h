#ifndef FLUTTER_LIB_FOUNDATION_SERVICE_EXTENSIONS_H_
#define FLUTTER_LIB_FOUNDATION_SERVICE_EXTENSIONS_H_

namespace keels {
    // Service extension constants for the foundation library.
    enum class FoundationServiceExtensions {
        // Name of service extension that, when called, will cause the entire application to redraw.
        REASSEMBLE,
        // Name of service extension that, when called, will terminate the Flutter application.
        EXIT,
        // Name of service extension that, when called, will get or set the value of [connectedVmServiceUri].
        CONNECTED_VM_SERVICE_URI,
        // Name of service extension that, when called, will get or set the value of [activeDevToolsServerAddress].
        ACTIVE_DEV_TOOLS_SERVER_ADDRESS,
        // Name of service extension that, when called, will change the value of [defaultTargetPlatform], which controls which [TargetPlatform] that the framework will execute for.
        PLATFORM_OVERRIDE,
        // Name of service extension that, when called, will override the platform [Brightness].
        BRIGHTNESS_OVERRIDE,
    };
}

#endif // FLUTTER_LIB_FOUNDATION_SERVICE_EXTENSIONS_H_