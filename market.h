#pragma once

namespace market {
	int calculateSpread(int bid, int ask);
	double calculateMidpoint(int bid, int ask);
    bool isValidMarket(int bid, int ask);
}