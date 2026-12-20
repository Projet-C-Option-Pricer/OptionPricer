#ifndef AMERICANPUTOPTION_H
#define AMERICANPUTOPTION_H

#include <algorithm>
#include "AmericanOption.h"

class AmericanPutOption : public AmericanOption {
public:
    AmericanPutOption(double expiry, double strike)
        : AmericanOption(expiry, strike) {}

    double payoff(double z) override {
        return std::max(GetStrike() - z, 0.0);
    }
};

#endif
