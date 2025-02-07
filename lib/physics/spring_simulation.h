#ifndef SPRING_SIMULATION_H
#define SPRING_SIMULATION_H

#include <string>
#include <cmath>
#include "tolerance.h"
namespace keels {
class SpringDescription {
public:
    SpringDescription(double mass, double stiffness, double damping);
    static SpringDescription withDampingRatio(double mass, double stiffness, double ratio = 1.0);
    double getMass() const;
    double getStiffness() const;
    double getDamping() const;
    std::string toString() const;

private:
    double mass_;
    double stiffness_;
    double damping_;
};

enum class SpringType {
    criticallyDamped,
    underDamped,
    overDamped
};
} // namespace keels

#endif // SPRING_SIMULATION_H
