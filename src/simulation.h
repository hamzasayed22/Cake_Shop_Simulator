#pragma once

#include <cstdint>
#include <random>
#include <vector>

struct Assumptions {
    double price = 8.5;
    double unitCost = 5.0;
    double salvageValue = 2.5;
};

struct DemandPoint {
    int demand = 0;
    double probability = 0.0;
};

struct ProductionResult {
    int quantity = 0;
    double averageProfit = 0.0;
    double totalProfit = 0.0;
};

double calculateProfit(int quantity, int demand, const Assumptions& assumptions);
void validateDistribution(const std::vector<DemandPoint>& distribution);
int sampleDemand(const std::vector<DemandPoint>& distribution, std::mt19937_64& rng);
std::vector<ProductionResult> simulate(const Assumptions& assumptions,
                                       const std::vector<DemandPoint>& distribution,
                                       int days, std::uint64_t seed);
int bestQuantity(const std::vector<ProductionResult>& results);

