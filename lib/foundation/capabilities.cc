#include "capabilities.h"

namespace keels {
    bool isCanvasKit() {
        #ifdef __EMSCRIPTEN__
        // run js code
        EM_ASM({
            if (window.flutterCanvasKit) {
                return true;
            } else {
                return false;
            }
        });
        #else
        std::cout << "Not running in a web environment." << std::endl;
        return false;
        #endif
        return false;
    }
}
