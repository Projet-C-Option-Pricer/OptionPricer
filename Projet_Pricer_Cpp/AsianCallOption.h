#ifndef ASIANCALLOPTION_H
#define ASIANCALLOPTION_H

#include <algorithm>
#include <stdexcept>
#include <vector>
#include "AsianOption.h"

// Call asiatique : AsianOption applique ce payoff a la moyenne des cours.
class AsianCallOption : public AsianOption {
private:
    double _strike;

public:
    AsianCallOption(std::vector<double> timeSteps, double strike)
        : AsianOption(timeSteps), _strike(strike)
    {
        if (strike < 0.0) {
            throw std::invalid_argument("The strike must be non-negative");
        }
    }

    double payoff(double z) override {
        return std::max(z - _strike, 0.0);
    }
};

#endif
