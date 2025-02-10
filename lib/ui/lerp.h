
#ifndef KEELS_LIB_UI_LERP_H_
#define KEELS_LIB_UI_LERP_H_

#include <cassert>
#include <cmath>

namespace keels {

/// Linearly interpolate between two numbers, `a` and `b`, by an extrapolation
/// factor `t`.
double lerpDouble(double a, double b, double t) {
  // Check if a and b are equal or if both are NaN
  if (a == b || (std::isnan(a) && std::isnan(b))) {
    return a;
  }

  // Ensure a and b are finite numbers (non-NaN and non-infinite)
  a = std::isfinite(a) ? a : 0.0;
  b = std::isfinite(b) ? b : 0.0;
  assert(std::isfinite(a) &&
         "Cannot interpolate between finite and non-finite values");
  assert(std::isfinite(b) &&
         "Cannot interpolate between finite and non-finite values");
  assert(std::isfinite(t) &&
         "t must be finite when interpolating between values");

  return a * (1.0 - t) + b * t;
}

/// Linearly interpolate between two doubles.
///
/// Same as [lerpDouble] but specialized for non-null `double` type.
double _lerpDouble(double a, double b, double t) {
  return a * (1.0 - t) + b * t;
}

/// Linearly interpolate between two integers.
///
/// Same as [lerpDouble] but specialized for non-null `int` type.
double _lerpInt(int a, int b, double t) {
  return a + (b - a) * t;
}

/// Same as [num.clamp] but specialized for non-null [int].
int _clampInt(int value, int min, int max) {
  assert(min <= max);
  if (value < min) {
    return min;
  } else if (value > max) {
    return max;
  } else {
    return value;
  }
}

}  // namespace keels

#endif
