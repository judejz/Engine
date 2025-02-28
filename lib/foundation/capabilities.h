#ifndef FLUTTER_LIB_FOUNDATION_CAPABILITIES_H_
#define FLUTTER_LIB_FOUNDATION_CAPABILITIES_H_
#include <iostream>

namespace keels {
    // Returns true if the application is using CanvasKit. Only to be used for web.
    bool isCanvasKit();
}

#endif // FLUTTER_LIB_FOUNDATION_CAPABILITIES_H_