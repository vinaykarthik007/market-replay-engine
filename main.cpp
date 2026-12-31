#include <iostream>
#include <limits>
#include <iomanip>
#include <cstdlib>
#include "market.h"

int main() {
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Enter bid price in cents: ";
    int bid {};
    if (!(std::cin >> bid) || std::cin.peek() != '\n') {
        std::cerr << "Invalid input.\n";
        return EXIT_FAILURE;
    }
    std::cin.ignore();

    std::cout << "Enter ask price in cents: ";
    int ask {};
    if (!(std::cin >> ask) || std::cin.peek() != '\n') {
        std::cerr << "Invalid input.\n";
        return EXIT_FAILURE;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (market::isValidMarket(bid, ask)) {
        std::cout << "Spread: " << market::calculateSpread(bid, ask) << " cents\n";
        std::cout << "Midpoint: " << market::calculateMidpoint(bid, ask) << " cents\n";
    }
    else {
        std::cerr << "Market is invalid\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}