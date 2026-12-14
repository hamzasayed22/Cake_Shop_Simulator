#include "simulation.h"

#include <iomanip>
#include <iostream>
#include <random>

int main(int argc, char* argv[]) {
    Assumptions assumptions;
    int days = 20;
    std::uint64_t seed = static_cast<std::uint64_t>(std::random_device{}());

    if (argc > 1) assumptions.price = std::stod(argv[1]);
    if (argc > 2) assumptions.unitCost = std::stod(argv[2]);
    if (argc > 3) assumptions.salvageValue = std::stod(argv[3]);
    if (argc > 4) days = std::stoi(argv[4]);
    if (argc > 5) seed = std::stoull(argv[5]);

    // CDF: 0, .05, .15, .20, .30, .45, .75, .90, .95, 1.00; demand: 0..8.
    const std::vector<DemandPoint> demand = {
        {0, .05}, {1, .10}, {2, .05}, {3, .10}, {4, .15},
        {5, .30}, {6, .15}, {7, .05}, {8, .05}
    };

    try {
        const auto results = simulate(assumptions, demand, days, seed);
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Production quantity | Average daily profit | Total simulated profit\n";
        for (const auto& row : results)
            std::cout << row.quantity << " | $" << row.averageProfit << " | $" << row.totalProfit << '\n';
        const int best = bestQuantity(results);
        std::cout << "\nBest quantity: " << best << " cakes; estimated average daily profit: $"
                  << results[static_cast<std::size_t>(best)].averageProfit << '\n';
        std::cout << "Seed: " << seed << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
