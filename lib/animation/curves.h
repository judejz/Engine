#ifndef FLUTTER_LIB_ANIMATION_CURVES_H
#define FLUTTER_LIB_ANIMATION_CURVES_H

#include <cmath>
#include <vector>
#include <algorithm>
#include "flutter/lib/base/geometry.h"

namespace keels {
// Base class for parametric curves
template <typename T>
class ParametricCurve {
public:
    virtual ~ParametricCurve() = default;

    // Public transform method, ensures t is within [0, 1]
    virtual T transform(double t) const {
        return transformInternal(t);
    }

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    virtual T transformInternal(double t) const = 0;
};

class FlippedCurve;

// Base class for 1D animation curves, inherits from ParametricCurve<double>
class Curve : public ParametricCurve<double> {
public:
    virtual ~Curve() = default;

    // Flip the curve
    Curve flipped() const;

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    double transformInternal(double t) const override {
        return t; // Default linear behavior
    }
};

// Flipped curve class
class FlippedCurve : public Curve {
public:
    FlippedCurve(const Curve& curve) : curve_(curve) {}

protected:
    double transformInternal(double t) const override {
        return 1.0 - curve_.transform(1.0 - t);
    }

private:
    const Curve& curve_;
};

// Linear curve class
class Linear : public Curve {
public:
    Linear() = default;

protected:
    double transformInternal(double t) const override {
        return t;
    }
};

// Cubic Bezier curve class
class Cubic : public Curve {
public:
    Cubic(double a, double b, double c, double d)
        : a_(a), b_(b), c_(c), d_(d) {}

protected:
    double transformInternal(double t) const override {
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

private:
    double evaluateCubic(double a, double b, double t) const {
        return 3 * a * (1 - t) * (1 - t) * t +
               3 * b * (1 - t) * t * t +
               t * t * t;
    }

    double a_, b_, c_, d_;
};

// Bounce out curve class
class BounceOutCurve : public Curve {
public:
    BounceOutCurve() = default;

protected:
    double transformInternal(double t) const override {
        return bounce(t);
    }

private:
    double bounce(double t) const {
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
};

// Elastic in curve class
class ElasticInCurve : public Curve {
public:
    ElasticInCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override {
        double s = period_ / 4.0;
        t = t - 1.0;
        return -std::pow(2.0, 10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_);
    }

private:
    double period_;
};

// Elastic out curve class
class ElasticOutCurve : public Curve {
public:
    ElasticOutCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override {
        double s = period_ / 4.0;
        return std::pow(2.0, -10 * t) * std::sin((t - s) * (2.0 * M_PI) / period_) + 1.0;
    }

private:
    double period_;
};

// Interval curve class
class Interval : public Curve {
public:
    Interval(double begin, double end, const Curve& curve = Linear())
        : begin_(begin), end_(end), curve_(curve) {}

protected:
    double transformInternal(double t) const override {
        t = (t - begin_) / (end_ - begin_);
        t = std::max(0.0, std::min(1.0, t));
        return curve_.transform(t);
    }

private:
    double begin_;
    double end_;
    const Curve& curve_;
};

// Bounce in curve class
class BounceInCurve : public Curve {
public:
    BounceInCurve() = default;

protected:
    double transformInternal(double t) const override {
        return 1.0 - bounce(1.0 - t);
    }

private:
    double bounce(double t) const {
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
};

// Bounce in-out curve class
class BounceInOutCurve : public Curve {
public:
    BounceInOutCurve() = default;

protected:
    double transformInternal(double t) const override {
        if (t < 0.5) {
            return (1.0 - bounce(1.0 - t * 2.0)) * 0.5;
        } else {
            return bounce(t * 2.0 - 1.0) * 0.5 + 0.5;
        }
    }

private:
    double bounce(double t) const {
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
};

// Threshold curve class
class Threshold : public Curve {
public:
    Threshold(double threshold) : threshold_(threshold) {}

protected:
    double transformInternal(double t) const override {
        return t < threshold_ ? 0.0 : 1.0;
    }

private:
    double threshold_;
};

// Elastic in-out curve class
class ElasticInOutCurve : public Curve {
public:
    ElasticInOutCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override {
        double s = period_ / 4.0;
        t = 2.0 * t - 1.0;
        if (t < 0.0) {
            return -0.5 * std::pow(2.0, 10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_);
        } else {
            return std::pow(2.0, -10.0 * t) * std::sin((t - s) * (2.0 * M_PI) / period_) * 0.5 + 1.0;
        }
    }

private:
    double period_;
};

// Sawtooth curve class
class SawTooth : public Curve {
public:
    SawTooth(int count) : count_(count) {}

protected:
    double transformInternal(double t) const override {
        t *= count_;
        return t - std::floor(t);
    }

private:
    int count_;
};

// Base class for 2D curves
class Curve2D {
public:
    virtual ~Curve2D() = default;

    // Public transform method, ensures t is within [0, 1]
    virtual Offset transform(double t) const {
        return transformInternal(t);
    }

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    virtual Offset transformInternal(double t) const = 0;
};

// 2D Catmull-Rom curve class
class CatmullRomCurve2D : public Curve2D {
public:
    CatmullRomCurve2D(const std::vector<Offset>& controlPoints, double tension = 0.0)
        : controlPoints_(controlPoints), tension_(tension) {}

protected:
    Offset transformInternal(double t) const override {
        int n = controlPoints_.size() - 1;
        int i = static_cast<int>(t * n);
        i = std::max(0, std::min(n - 2, i));
        double localT = t * n - i;
        double t2 = localT * localT;
        double t3 = t2 * localT;
        Offset p0 = controlPoints_[i];
        Offset p1 = controlPoints_[i + 1];
        Offset p2 = controlPoints_[i + 2];
        Offset p3 = controlPoints_[i + 3];
        return Offset(
            0.5 * ((2 * p1.dx()) +
                   (-p0.dx() + p2.dx()) * localT +
                   (2 * p0.dx() - 5 * p1.dx() + 4 * p2.dx() - p3.dx()) * t2 +
                   (-p0.dx() + 3 * p1.dx() - 3 * p2.dx() + p3.dx()) * t3),
            0.5 * ((2 * p1.dy()) +
                   (-p0.dy() + p2.dy()) * localT +
                   (2 * p0.dy() - 5 * p1.dy() + 4 * p2.dy() - p3.dy()) * t2 +
                   (-p0.dy() + 3 * p1.dy() - 3 * p2.dy() + p3.dy()) * t3)
        );
    }

private:
    std::vector<Offset> controlPoints_;
    [[maybe_unused]] double tension_;
};

// TODO: 有待补充
class Curves {
public:
    static const Cubic ease;
};
}   // namespace keels
#endif // CURVES_H