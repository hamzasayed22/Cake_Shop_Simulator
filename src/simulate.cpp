#include "simulation.h"
#include <stdexcept>

std::vector<ProductionResult> simulate(const Assumptions& assumptions,
                                       const std::vector<DemandPoint>& distribution,
                                       int days, std::uint64_t seed) {
    validateDistribution(distribution);
    if (days < 1) throw std::invalid_argument("Days must be positive.");
    if (assumptions.price < 0 || assumptions.unitCost < 0 || assumptions.salvageValue < 0)
        throw std::invalid_argument("Price, cost, and salvage value must be nonnegative.");
    if (assumptions.salvageValue > assumptions.unitCost)
        throw std::invalid_argument("Salvage value cannot exceed unit cost when there is no production capacity limit; otherwise profit grows without bound.");

    const int maxQuantity = distribution.back().demand;
    std::mt19937_64 rng(seed);
    std::vector<ProductionResult> results;
    results.reserve(static_cast<std::size_t>(maxQuantity + 1));
    for (int quantity = 0; quantity <= maxQuantity; ++quantity) {
        double total = 0.0;
        for (int day = 0; day < days; ++day)
            total += calculateProfit(quantity, sampleDemand(distribution, rng), assumptions);
        results.push_back({quantity, total / days, total});
    }
    return results;
}
