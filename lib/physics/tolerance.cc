#include "tolerance.h"
#include <sstream>
namespace keels {
// Default epsilon value
const double Tolerance::kEpsilonDefault = 1e-3;

// Default Tolerance object
const Tolerance Tolerance::kDefaultTolerance = Tolerance();

// Constructor
Tolerance::Tolerance(double distance, double time, double velocity)
    : distance_(distance), time_(time), velocity_(velocity) {}

// Get distance tolerance
double Tolerance::getDistance() const {
    return distance_;
}

// Get time tolerance
double Tolerance::getTime() const {
    return time_;
}

// Get velocity tolerance
double Tolerance::getVelocity() const {
    return velocity_;
}

// Convert to string representation
std::string Tolerance::toString() const {
    std::ostringstream oss;
    oss << "Tolerance(distance: ±" << distance_ << ", time: ±" << time_ << ", velocity: ±" << velocity_ << ")";
    return oss.str();
}
} // namespace keels
