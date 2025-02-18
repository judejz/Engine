#ifndef FLUTTER_LIB_BASE_LERP_H_
#define FLUTTER_LIB_BASE_LERP_H_

#include <cassert>
#include <cmath>

namespace keels {

/// Linearly interpolate between two numbers, `a` and `b`, by an extrapolation
/// factor `t`.
///
/// When `a` and `b` are equal or both NaN, `a` is returned.  Otherwise,
/// `a`, `b`, and `t` are required to be finite or null, and the result of `a +
/// (b - a) * t` is returned, where nulls are defaulted to 0.0.
inline double lerpDouble(double a, double b, double t) {
  // Check if a and b are equal or if both are NaN
  if (a == b || (std::isnan(a) && std::isnan(b))) {
    return a;
  }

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
inline double _lerpDouble(double a, double b, double t) {
  return a * (1.0 - t) + b * t;
}

/// Linearly interpolate between two integers.
///
/// Same as [lerpDouble] but specialized for non-null `int` type.
inline double _lerpInt(int64_t a, int64_t b, double t) {
  return a + (b - a) * t;
}

/// Same as [num.clamp] but specialized for non-null [int].
inline int64_t _clampInt(int64_t value, int64_t min, int64_t max) {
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
