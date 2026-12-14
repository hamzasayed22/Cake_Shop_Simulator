#include "simulation.h"

#include <stdexcept>

int bestQuantity(const std::vector<ProductionResult>& results) {
    if (results.empty()) throw std::invalid_argument("Cannot select a best quantity from empty results.");
    int bestIndex = 0;
    for (std::size_t i = 1; i < results.size(); ++i)
        if (results[i].averageProfit > results[static_cast<std::size_t>(bestIndex)].averageProfit)
            bestIndex = static_cast<int>(i);
    return results[static_cast<std::size_t>(bestIndex)].quantity;
}
