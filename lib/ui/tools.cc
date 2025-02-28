#include "flutter/lib/ui/tools.h"

namespace keels {

::flutter::RRect convertToFlutterRRect(const ::keels::RRect& rrect) {
  std::vector<float> rrectVal = {
      static_cast<float>(rrect.left),      static_cast<float>(rrect.top),
      static_cast<float>(rrect.right),     static_cast<float>(rrect.bottom),
      static_cast<float>(rrect.tlRadiusX), static_cast<float>(rrect.tlRadiusY),
      static_cast<float>(rrect.trRadiusX), static_cast<float>(rrect.trRadiusY),
      static_cast<float>(rrect.brRadiusX), static_cast<float>(rrect.brRadiusY),
      static_cast<float>(rrect.blRadiusX), static_cast<float>(rrect.blRadiusY)};
  SkVector radii[4] = {{rrectVal[4], rrectVal[5]},
                       {rrectVal[6], rrectVal[7]},
                       {rrectVal[8], rrectVal[9]},
                       {rrectVal[10], rrectVal[11]}};
  ::flutter::RRect result;
  result.sk_rrect.setRectRadii(
      SkRect::MakeLTRB(rrectVal[0], rrectVal[1], rrectVal[2], rrectVal[3]),
      radii);
  result.is_null = false;
  return result;
}
}  // namespace keels
