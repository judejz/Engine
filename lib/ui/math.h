#ifndef KEELS_LIB_UI_MATH_H_
#define KEELS_LIB_UI_MATH_H_

#include <cmath>

namespace keels {
double clampDouble(double x, double min, double max) {
  assert(min <= max && !std::isnan(min) && !std::isnan(max));
  if (x < min) {
    return min;
  }
  if (x > max) {
    return max;
  }
  if (std::isnan(x)) {
    return max;
  }
  return x;
}

}  // namespace keels

#endif