#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include <cmath>
#include <stdexcept>
#include "Option.h"

// Le call et le put americains partagent le strike et les dates d'exercice.
class AmericanOption : public Option {
private:
    double _strike;

protected:
    AmericanOption(double expiry, double strike)
        : Option(expiry), _strike(strike)
    {
        if (!std::isfinite(expiry) || expiry < 0.0 || !std::isfinite(strike) || strike < 0.0) {
            throw std::invalid_argument("Invalid expiry or strike");
        }
    }

    double GetStrike() const {
        return _strike;
    }

public:
    bool isAmericanOption() override {
        return true;
    }
};

#endif
