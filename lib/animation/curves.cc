#include "curves.h"
namespace keels{
// Flip the curve
Curve Curve::flipped() const {
    return FlippedCurve(*this);
}

double Curve::transformInternal(double t) const {
    return t; // Default linear behavior
}

double FlippedCurve::transformInternal(double t) const {
    return 1.0 - curve_.transform(1.0 - t);
}

double Linear::transformInternal(double t) const {
    return t;
}

double Cubic::transformInternal(double t) const {
    double start = 0.0;
    double end = 1.0;
    const double cubicErrorBound = 0.001;
    
    while (true) {
        double midpoint = (start + end) / 2;
        double estimate = evaluateCubic(a_, c_, midpoint);
        if (std::abs(t - estimate) < cubicErrorBound) {
            return evaluateCubic(b_, d_, midpoint);
        }
        if (estimate < t) {
            start = midpoint;
        } else {
            end = midpoint;
        }
    }
}

double Cubic::evaluateCubic(double a, double b, double t) const {
    return 3 * a * (1 - t) * (1 - t) * t +
            3 * b * (1 - t) * t * t +
            t * t * t;
}

double BounceOutCurve::transformInternal(double t) const {
    return bounce(t);
}

double BounceOutCurve::bounce(double t) const {
    if (t < 1.0 / 2.75) {
        return 7.5625 * t * t;
    } else if (t < 2 / 2.75) {
        t -= 1.5 / 2.75;
        return 7.5625 * t * t + 0.75;
    } else if (t < 2.5 / 2.75) {
        t -= 2.25 / 2.75;
        return 7.5625 * t * t + 0.9375;
    }
    t -= 2.625 / 2.75;
    return 7.5625 * t * t + 0.984375;
}

double ElasticInCurve::transformInternal(double t) const {
    double s = period_ / 4.0;
    t = t - 1.0;
    return -std::pow(2.0, 10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_);
}

double ElasticOutCurve::transformInternal(double t) const {
    double s = period_ / 4.0;
    return std::pow(2.0, -10 * t) * std::sin((t - s) * (2.0 * M_PI) / period_) + 1.0;
}

double Interval::transformInternal(double t) const {
    t = (t - begin_) / (end_ - begin_);
    t = std::max(0.0, std::min(1.0, t));
    return curve_.transform(t);
}

double BounceInCurve::transformInternal(double t) const {
    return 1.0 - bounce(1.0 - t);
}

double BounceInCurve::bounce(double t) const {
    if (t < 1.0 / 2.75) {
        return 7.5625 * t * t;
    } else if (t < 2 / 2.75) {
        t -= 1.5 / 2.75;
        return 7.5625 * t * t + 0.75;
    } else if (t < 2.5 / 2.75) {
        t -= 2.25 / 2.75;
        return 7.5625 * t * t + 0.9375;
    }
    t -= 2.625 / 2.75;
    return 7.5625 * t * t + 0.984375;
}

double BounceInOutCurve::transformInternal(double t) const {
    if (t < 0.5) {
        return (1.0 - bounce(1.0 - t * 2.0)) * 0.5;
    } else {
        return bounce(t * 2.0 - 1.0) * 0.5 + 0.5;
    }
}

double BounceInOutCurve::bounce(double t) const {
    if (t < 1.0 / 2.75) {
        return 7.5625 * t * t;
    } else if (t < 2 / 2.75) {
        t -= 1.5 / 2.75;
        return 7.5625 * t * t + 0.75;
    } else if (t < 2.5 / 2.75) {
        t -= 2.25 / 2.75;
        return 7.5625 * t * t + 0.9375;
    }
    t -= 2.625 / 2.75;
    return 7.5625 * t * t + 0.984375;
}

double Threshold::transformInternal(double t) const {
    return t < threshold_ ? 0.0 : 1.0;
}

double ElasticInOutCurve::transformInternal(double t) const {
    double s = period_ / 4.0;
    t = 2.0 * t - 1.0;
    if (t < 0.0) {
        return -0.5 * std::pow(2.0, 10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_);
    } else {
        return std::pow(2.0, -10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_) * 0.5 + 1.0;
    }
}

double SawTooth::transformInternal(double t) const {
    t *= count_;
    return t - std::floor(t);
}

Offset Curve2D::transform(double t) const {
    return transformInternal(t);
}

// TODO: CatmullRomCurve::transformIntelval not correct
Offset CatmullRomCurve2D::transformInternal(double t) const {
    int length = controlPoints_.size();
    double position;
    double localT;
    int index;
    if (t < 1.0) {
        position = t * (double)length;
        localT = std::fmod(position, 1.0);
        index = std::floor(position);
    }
    else {
        position = length;
        localT = 1.0;
        index = controlPoints_.size() - 1;
    }
    std::vector<Offset> cubicControlPoints = controlPoints_;
    double t2 = localT * localT;
    double t3 = t2 * localT;
    Offset p0 = controlPoints_[0];
    Offset p1 = controlPoints_[1];
    Offset p2 = controlPoints_[2];
    Offset p3 = controlPoints_[3];

    return Offset (
        p0.dx() * t3 + p1.dx() * t2 + p2.dx() * localT + p3.dx(),
        p0.dy() * t3 + p1.dy() * t2 + p2.dy() * localT + p3.dy()
    );
    // return Offset(
    //     0.5 * ((2 * p1.dx()) +
    //             (-p0.dx() + p2.dx()) * localT +
    //             (2 * p0.dx() - 5 * p1.dx() + 4 * p2.dx() - p3.dx()) * t2 +
    //             (-p0.dx() + 3 * p1.dx() - 3 * p2.dx() + p3.dx()) * t3),
    //     0.5 * ((2 * p1.dy()) +
    //             (-p0.dy() + p2.dy()) * localT +
    //             (2 * p0.dy() - 5 * p1.dy() + 4 * p2.dy() - p3.dy()) * t2 +
    //             (-p0.dy() + 3 * p1.dy() - 3 * p2.dy() + p3.dy()) * t3)
    // );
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

const Linear Curves::_Linear_ = Linear();
const Cubic Curves::ease = Cubic(0.25, 0.1, 0.25, 1.0);
} // namespace keels