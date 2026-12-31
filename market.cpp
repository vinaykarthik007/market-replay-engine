#include "market.h"

namespace market {
    int calculateSpread(int bid, int ask) {
        return ask - bid;
    }

    double calculateMidpoint(int bid, int ask) {
        return bid + (ask - bid) / 2.0;
    }

    bool isValidMarket(int bid, int ask) {
        return bid > 0 && bid < ask;
    }
}