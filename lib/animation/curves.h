#ifndef FLUTTER_LIB_ANIMATION_CURVES_H
#define FLUTTER_LIB_ANIMATION_CURVES_H

#include <cmath>
#include <vector>
#include <algorithm>
#include <string>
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

    virtual std::string toString() const {
        return "ParametricCurve";
    }

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    virtual T transformInternal(double t) const = 0;
};

// Base class for 1D animation curves, inherits from ParametricCurve<double>
class Curve : public ParametricCurve<double> {
public:
    virtual ~Curve() = default;

    // Flip the curve
    Curve flipped() const;

    virtual std::string toString() const override {
        return "Curve";
    }

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    double transformInternal(double t) const override;
};

class Linear;
class Cubic;

// TODO: Define more static Curve object instances.
class Curves {
public:
    static const Linear _Linear_;
    static const Cubic ease;
};

// Flipped curve class
class FlippedCurve : public Curve {
public:
    FlippedCurve(const Curve& curve) : curve_(curve) {}

protected:
    double transformInternal(double t) const override;

private:
    const Curve& curve_;
};

// Linear curve class
class Linear : public Curve {
public:
    Linear() = default;

    std::string toString() const override {
        return "Linear";
    }

protected:
    double transformInternal(double t) const override;
};

// Cubic Bezier curve class
class Cubic : public Curve {
public:
    Cubic(double a, double b, double c, double d)
        : a_(a), b_(b), c_(c), d_(d) {}

protected:
    double transformInternal(double t) const override;

private:
    double evaluateCubic(double a, double b, double t) const;

    double a_, b_, c_, d_;
};

// Elastic in curve class
class ElasticInCurve : public Curve {
public:
    ElasticInCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override;
private:
    double period_;
};

// Elastic out curve class
class ElasticOutCurve : public Curve {
public:
    ElasticOutCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override;

private:
    double period_;
};

// Elastic in-out curve class
class ElasticInOutCurve : public Curve {
public:
    ElasticInOutCurve(double period = 0.4) : period_(period) {}

protected:
    double transformInternal(double t) const override;
private:
    double period_;
};

// Interval curve class
class Interval : public Curve {
public:
    Interval(double begin, double end, const Curve& curve = Curves::_Linear_)
        : begin_(begin), end_(end), curve_(curve) {}

protected:
    double transformInternal(double t) const override;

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
    double transformInternal(double t) const override;

private:
    double bounce(double t) const;
};

// Bounce out curve class
class BounceOutCurve : public Curve {
public:
    BounceOutCurve() = default;

protected:
    double transformInternal(double t) const override;

private:
    double bounce(double t) const;
};

// Bounce in-out curve class
class BounceInOutCurve : public Curve {
public:
    BounceInOutCurve() = default;

protected:
    double transformInternal(double t) const override;

private:
    double bounce(double t) const;
};

// Threshold curve class
class Threshold : public Curve {
public:
    Threshold(double threshold) : threshold_(threshold) {}

protected:
    double transformInternal(double t) const override;

private:
    double threshold_;
};

// Sawtooth curve class
class SawTooth : public Curve {
public:
    SawTooth(int count) : count_(count) {}

protected:
    double transformInternal(double t) const override;

private:
    int count_;
};

// Base class for 2D curves
class Curve2D {
public:
    virtual ~Curve2D() = default;

    // Public transform method, ensures t is within [0, 1]
    virtual Offset transform(double t) const;

    virtual std::string toString() const {
        return "Curve2D";
    }

protected:
    // Abstract method to be implemented by subclasses for curve calculation
    virtual Offset transformInternal(double t) const = 0;
};

// 2D Catmull-Rom curve class (CatmullRomSpline)
class CatmullRomCurve2D : public Curve2D {
public:
    CatmullRomCurve2D(const std::vector<Offset>& controlPoints, double tension = 0.0)
        : controlPoints_(controlPoints), tension_(tension) {}

protected:
    Offset transformInternal(double t) const override;

private:
    std::vector<Offset> controlPoints_;
    [[maybe_unused]] double tension_;
};

}   // namespace keels
#endif // CURVES_H