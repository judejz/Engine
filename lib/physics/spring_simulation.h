#ifndef FLUTTER_LIB_PHYSICS_SPRING_SIMULATION_H
#define FLUTTER_LIB_PHYSICS_SPRING_SIMULATION_H

#include <string>
#include <cmath>
#include "tolerance.h"
#include "simulation.h"
namespace keels {
class SpringDescription {
public:
    SpringDescription(double mass = 0.0, double stiffness = 0.0, double damping = 0.0);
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

class SpringSolution {
    // TODO: SpringSolution
};
// TODO: Realization of SpringSimulation methods
class SpringSimulation final : public Simulation {
public:
    enum class SpringType { Critical, UnderDamped, OverDamped };

    /// Creates a spring simulation from the provided spring description, start
    /// distance, end distance, and initial velocity.
    ///
    /// The units for the start and end distance arguments are arbitrary, but must
    /// be consistent with the units used for other lengths in the system.
    ///
    /// The units for the velocity are L/T, where L is the aforementioned
    /// arbitrary unit of length, and T is the time unit used for driving the
    /// [SpringSimulation].
    SpringSimulation(
        SpringDescription spring,
        double start,
        double end,
        double velocity,
        Tolerance tolerance = Tolerance()
    ) { _endPosition = end; };

    /// The kind of spring being simulated, for debugging purposes.
    ///
    /// This is derived from the [SpringDescription] provided to the [
    /// SpringSimulation] constructor.
    SpringType type() const { return SpringType::Critical; };

    // Simulation interface
    double x(double time) override { return _endPosition; };
    double dx(double time) override { return 0.0; };
    bool isDone(double time) override { return false; };

    std::string toString() const override { return nullptr; };

private:
    double _endPosition;
    std::unique_ptr<SpringSolution> solution;
};

} // namespace keels

#endif // SPRING_SIMULATION_H
