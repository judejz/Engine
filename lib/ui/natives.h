#ifndef FLUTTER_LIB_UI_NATIVES_H_
#define FLUTTER_LIB_UI_NATIVES_H_

#include <cstdint>
#include  "flutter/common/constants.h"
namespace keels{

constexpr int64_t _implicitViewId = flutter::kFlutterImplicitViewId;

#ifndef FLUTTER_LIB_UI_NATIVES_CC_
extern bool _impellerEnabled;
#endif

}

#endif