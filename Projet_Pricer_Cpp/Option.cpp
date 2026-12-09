#include "Option.h"

double Option::payoffPath(std::vector<double> path) {
    if (path.empty()) {
        throw std::invalid_argument("The price path is empty");
    }

    // Pour une option europeenne, les cours precedents ne changent pas le gain.
    return payoff(path.back());
}
