#ifndef ASIANOPTION_H
#define ASIANOPTION_H

#include <stdexcept>
#include <vector>
#include "Option.h"

// Base commune aux options asiatiques, dont le payoff depend d'une moyenne.
class AsianOption : public Option {
private:
    // Dates auxquelles le cours doit etre observe.
    std::vector<double> _timeSteps;

public:
    // La derniere date d'observation donne la maturite de l'option.
    AsianOption(std::vector<double> timeSteps);

    std::vector<double> getTimeSteps() const {
        return _timeSteps;
    }

    // Applique le payoff a la moyenne arithmetique des cours observes.
    double payoffPath(std::vector<double> path) override;
    
    bool isAsianOption() override {
        return true;
    }
};

#endif