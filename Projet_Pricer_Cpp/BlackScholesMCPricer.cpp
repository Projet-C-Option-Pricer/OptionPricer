#include "BlackScholesMCPricer.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include "AsianOption.h"
#include "MT.h"

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
    double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price),
    _interest_rate(interest_rate), _volatility(volatility)
{
    if (option == nullptr) {
        throw std::invalid_argument("The option pointer is null");
    }

    // Une simulation du payoff final ne tient pas compte de l'exercice anticipe.
    if (option->isAmericanOption()) {
        throw std::invalid_argument("Use CRRPricer for American options");
    }

    if (!std::isfinite(initial_price) || initial_price <= 0.0
        || !std::isfinite(interest_rate)
        || !std::isfinite(volatility) || volatility < 0.0
        || !std::isfinite(option->getExpiry()) || option->getExpiry() < 0.0) {
        throw std::invalid_argument("Invalid Monte-Carlo parameters");
    }
}

void BlackScholesMCPricer::generate(int nb_paths) {
    if (nb_paths < 0) {
        throw std::invalid_argument("The number of paths must be non-negative");
    }
    if (nb_paths > std::numeric_limits<int>::max() - _nbPaths) {
        throw std::overflow_error("Too many Monte-Carlo paths");
    }
    if (nb_paths == 0) {
        return;
    }

    // Une europeenne a une seule date ; une asiatique utilise ses fixings.
    std::vector<double> timeSteps;
    if (_option->isAsianOption()) {
        AsianOption* asianOption = dynamic_cast<AsianOption*>(_option);
        if (asianOption == nullptr) {
            throw std::invalid_argument("Invalid Asian option type");
        }
        timeSteps = asianOption->getTimeSteps();
    }
    else {
        timeSteps.push_back(_option->getExpiry());
    }

    const double discount = std::exp(-_interest_rate * _option->getExpiry());
    // Ce vecteur est local a generate et reutilise pour chaque simulation.
    std::vector<double> path(timeSteps.size());

    for (int i = 0; i < nb_paths; ++i) {
        double asset_price = _initial_price;
        double previousTime = 0.0;

        for (std::size_t k = 0; k < timeSteps.size(); ++k) {
            // On part du cours precedent pour conserver une vraie trajectoire.
            double maturity = timeSteps[k] - previousTime;
            double z = MT::rand_norm();
            double drift = (_interest_rate - _volatility * _volatility * 0.5) * maturity;
            double diffusion = _volatility * std::sqrt(maturity) * z;
            asset_price *= std::exp(drift + diffusion);
            path[k] = asset_price;
            previousTime = timeSteps[k];
        }

        // payoffPath choisit le dernier cours ou la moyenne selon l'option.
        const double payoff = discount * _option->payoffPath(path);

        // Mise a jour de la moyenne et des ecarts carres sans stocker les gains.
        ++_nbPaths;
        const double difference = payoff - _meanPayoff;
        _meanPayoff += difference / _nbPaths;
        _varianceSum += difference * (payoff - _meanPayoff);
    }
}

double BlackScholesMCPricer::operator()() const {
    if (_nbPaths == 0) {
        throw std::runtime_error("The Monte-Carlo price is undefined");
    }
    return _meanPayoff;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const {
    if (_nbPaths < 2) {
        throw std::runtime_error("At least two paths are needed for a confidence interval");
    }

    // Variance empirique corrigee, puis erreur-type de la moyenne.
    const double variance = std::max(_varianceSum / (_nbPaths - 1), 0.0);
    const double margin = 1.96 * std::sqrt(variance / _nbPaths);
    return { _meanPayoff - margin, _meanPayoff + margin };
}
