#include "painting_utils.h"
namespace keels {
double lerpDouble(double a, double b, double t)
{
    // return a + t * (b - a);
    return a * (1.0 - t) + b * t;
}
} // namespace keels