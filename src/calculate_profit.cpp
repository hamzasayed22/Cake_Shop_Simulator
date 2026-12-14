#include "simulation.h"

double calculateProfit(int quantity, int demand, const Assumptions& a) {
    const int sold = quantity < demand ? quantity : demand;
    const int leftover = quantity > demand ? quantity - demand : 0;
    return a.price * sold + a.salvageValue * leftover - a.unitCost * quantity;
}
