#ifndef FLUTTER_LIB_FOUNDATION_CONSTANTS_H_
#define FLUTTER_LIB_FOUNDATION_CONSTANTS_H_

#include <string>

namespace keels {
// A constant that is true if the application was compiled to run on the web.
extern const bool kIsWeb;

// A constant that is true if the application was compiled in release mode.
extern const bool kReleaseMode;

// A constant that is true if the application was compiled in profile mode.
extern const bool kProfileMode;

// A constant that is true if the application was compiled in debug mode.
extern const bool kDebugMode;

// The epsilon of tolerable double precision error
extern const double precisionErrorTolerance;

extern const bool kMemoryAllocations;

extern const bool kFlutterMemoryAllocationsEnabled;

// A constant that is true if run unittest.
extern bool kIsFlutterTest;
} // namespace keels

#endif // FLUTTER_LIB_FOUNDATION_CONSTANTS_H_