#ifndef FLUTTER_LIB_PHYSICS_TOLERANCE_H
#define FLUTTER_LIB_PHYSICS_TOLERANCE_H

#include <string>
namespace keels {
class Tolerance {
public:
    // Default constructor, using the default epsilon value
    Tolerance(double distance = kEpsilonDefault, double time = kEpsilonDefault, double velocity = kEpsilonDefault);

    // Default Tolerance object
    static const Tolerance kDefaultTolerance;

    // Get distance tolerance
    double getDistance() const;

    // Get time tolerance
    double getTime() const;

    // Get velocity tolerance
    double getVelocity() const;

    // Convert to string representation
    std::string toString() const;

private:
    static const double kEpsilonDefault;

    double distance_;
    double time_;
    double velocity_;
};
} // namespace keels

#endif // TOLERANCE_H
