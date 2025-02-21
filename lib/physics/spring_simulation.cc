#include "spring_simulation.h"
#include <sstream>
#include <memory>
namespace keels {
SpringDescription::SpringDescription(double mass, double stiffness, double damping)
    : mass_(mass), stiffness_(stiffness), damping_(damping) {}

SpringDescription SpringDescription::withDampingRatio(double mass, double stiffness, double ratio) {
    double damping = ratio * 2.0 * std::sqrt(mass * stiffness);
    return SpringDescription(mass, stiffness, damping);
}

double SpringDescription::getMass() const {
    return mass_;
}

double SpringDescription::getStiffness() const {
    return stiffness_;
}

double SpringDescription::getDamping() const {
    return damping_;
}

std::string SpringDescription::toString() const {
    std::ostringstream oss;
    oss << "SpringDescription(mass: " << mass_ << ", stiffness: " << stiffness_ << ", damping: " << damping_ << ")";
    return oss.str();
}

// TODO: Realization of SpringSimulation methods

} // namespace keels
