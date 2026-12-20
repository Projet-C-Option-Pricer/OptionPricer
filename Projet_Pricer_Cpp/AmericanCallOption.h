#ifndef AMERICANCALLOPTION_H
#define AMERICANCALLOPTION_H

#include <algorithm>
#include "AmericanOption.h"

class AmericanCallOption : public AmericanOption {
public:
    AmericanCallOption(double expiry, double strike)
        : AmericanOption(expiry, strike) {}

    double payoff(double z) override {
        return std::max(z - GetStrike(), 0.0);
    }
};

#endif
