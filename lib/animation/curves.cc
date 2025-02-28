#include "curves.h"
namespace keels{
// Flip the curve
Curve Curve::flipped() const {
    return FlippedCurve(*this);
}

// Global easing curve instances
const Linear linearCurve;
const Cubic cubicCurve(0.25, 0.1, 0.25, 1.0);
const BounceOutCurve bounceOutCurve;
const ElasticInCurve elasticInCurve;
const ElasticOutCurve elasticOutCurve;
const BounceInCurve bounceInCurve;
const BounceInOutCurve bounceInOutCurve;
const Threshold thresholdCurve(0.5);
const ElasticInOutCurve elasticInOutCurve;
const SawTooth sawToothCurve(5);

const Cubic Curves::ease = Cubic(0.25, 0.1, 0.25, 1.0);
} // namespace keels