#include "simulation.h"

#include <cmath>
#include <stdexcept>

void validateDistribution(const std::vector<DemandPoint>& distribution) {
    if (distribution.empty()) throw std::invalid_argument("Demand distribution cannot be empty.");
    double total = 0.0;
    int previous = -1;
    for (const auto& point : distribution) {
        if (point.demand < 0 || point.demand <= previous)
            throw std::invalid_argument("Demand values must be nonnegative and strictly increasing.");
        if (!std::isfinite(point.probability) || point.probability < 0.0)
            throw std::invalid_argument("Probabilities must be finite and nonnegative.");
        total += point.probability;
        previous = point.demand;
    }
    if (std::abs(total - 1.0) > 1e-9)
        throw std::invalid_argument("Demand probabilities must sum to 1.");
}
