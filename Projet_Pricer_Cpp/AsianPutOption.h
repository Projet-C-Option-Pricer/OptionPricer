#ifndef ASIANPUTOPTION_H
#define ASIANPUTOPTION_H

#include <algorithm>
#include <stdexcept>
#include <vector>
#include "AsianOption.h"

// Put asiatique : AsianOption applique ce payoff a la moyenne des cours.
class AsianPutOption : public AsianOption {
private:
    double _strike;

public:
    AsianPutOption(std::vector<double> timeSteps, double strike)
        : AsianOption(timeSteps), _strike(strike)
    {
        if (strike < 0.0) {
            throw std::invalid_argument("The strike must be non-negative");
        }
    }

    double payoff(double z) override {
        return std::max(_strike - z, 0.0);
    }
};

#endif
