#ifndef KEELS_LIB_UI_MATH_H_
#define KEELS_LIB_UI_MATH_H_

#include <cassert>
#include <cmath>

namespace keels {

inline double clampDouble(double value, double minVal, double maxVal) {
  if (std::isnan(value)) {
    return value;
  }
  if (std::isnan(minVal)) {
    minVal = -std::numeric_limits<double>::infinity();
  }
  if (std::isnan(maxVal)) {
    maxVal = std::numeric_limits<double>::infinity();
  }

  return std::min(std::max(value, minVal), maxVal);
}

}  // namespace keels

#endif