#include "simulation.h"
#include "tolerance.h"
#include <iostream>

namespace keels {

// Initializes the tolerance field for subclasses.
Simulation::Simulation(Tolerance tolerance)
    : tolerance_(std::move(tolerance)) {}

std::string Simulation::toString() const {
    return std::string("Simulation");
}

}   // namespace keels