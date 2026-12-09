#include "AsianOption.h"
#include <cmath>

AsianOption::AsianOption(std::vector<double> timeSteps)
    : Option(timeSteps.empty()
        ? throw std::invalid_argument("The observation dates are empty")
        : timeSteps.back()),
    _timeSteps(timeSteps)
{
    // Les increments de temps doivent etre positifs entre deux fixings.
    for (std::size_t i = 0; i < timeSteps.size(); ++i) {
        if (!std::isfinite(timeSteps[i]) || timeSteps[i] < 0.0
            || (i > 0 && timeSteps[i] <= timeSteps[i - 1])) {
            throw std::invalid_argument("The observation dates must be non-negative and increasing");
        }
    }
}

double AsianOption::payoffPath(std::vector<double> path) {
    // Evite de calculer une moyenne sur un vecteur vide.
    if (path.empty()) {
        throw std::invalid_argument("The price path is empty");
    }

    double sum = 0.0;
    for (double price : path) {
        sum += price;
    }

    // Le call ou put derive applique ensuite sa formule a cette moyenne.
    const double average = sum / path.size();
    return payoff(average);
}
