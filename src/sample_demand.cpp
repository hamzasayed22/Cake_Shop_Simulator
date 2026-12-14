#include "simulation.h"

#include <stdexcept>
#include <utility>

int sampleDemand(const std::vector<DemandPoint>& distribution, std::mt19937_64& rng) {
    if (distribution.empty()) throw std::invalid_argument("Demand distribution cannot be empty.");
    std::uniform_real_distribution<double> draw(0.0, 1.0);
    const double value = draw(rng);
    double cumulative = 0.0;
    for (const auto& point : distribution) {
        cumulative += point.probability;
        if (value < cumulative) return point.demand;
    }
    return distribution.back().demand;
}
