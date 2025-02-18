#ifndef FLUTTER_LIB_BASE_CLAMP_H_
#define FLUTTER_LIB_BASE_CLAMP_H_

#include <cmath>
#include <cassert>
namespace keels {

// Same as [num.clamp] but optimized for a non-null [double].
inline double clampDouble(double x, double min, double max) {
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