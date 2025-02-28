#ifndef KEELS_LIB_UI_TOOLS_H_
#define KEELS_LIB_UI_TOOLS_H_

#include <vector>
#include "flutter/lib/base/geometry.h"
#include "flutter/lib/ui/painting/rrect.h"

namespace keels {

::flutter::RRect convertToFlutterRRect(const ::keels::RRect& rrect) ;

}  // namespace keels

#endif