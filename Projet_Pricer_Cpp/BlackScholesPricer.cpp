#include "BlackScholesPricer.h"

double BlackScholesPricer::operator()() {
    // Le constructeur indique la famille de l'option a traiter.
    if (_vanillaOption != nullptr) {

        double T = _vanillaOption->getExpiry();
        double K = _vanillaOption->_strike;

        // d2 s'obtient en retirant sigma * sqrt(T) a d1.
        double d1 = ComputeD1(K, T);
        double d2 = d1 - _sigma * std::sqrt(T);

        // Formules vanilla : gain proportionnel a l'ecart au strike.
        double callPrice = _S0 * NormalCDF(d1) - K * std::exp(-_r * T) * NormalCDF(d2);

        double putPrice = -_S0 * NormalCDF(-d1) + K * std::exp(-_r * T) * NormalCDF(-d2);

        if (_vanillaOption->GetOptionType() == OptionType::call) {
            return callPrice;
        }
        else {
            return putPrice;
        }

    }
    else {

        double T = _digitalOption->getExpiry();
        double K = _digitalOption->_strike;

        // d2 s'obtient en retirant sigma * sqrt(T) a d1.
        double d1 = ComputeD1(K, T);
        double d2 = d1 - _sigma * std::sqrt(T);

        // Formules digitales : probabilite de gain actualisee.
        double callPrice = std::exp(-_r * T) * NormalCDF(d2);
        double putPrice = std::exp(-_r * T) * NormalCDF(-d2);

        if (_digitalOption->GetOptionType() == OptionType::call) {
            return callPrice;
        }
        else {
            return putPrice;

        }
    }
}

double BlackScholesPricer::delta() {

    // Le constructeur indique la famille de l'option a traiter.
    if (_vanillaOption != nullptr) {

        double T = _vanillaOption->getExpiry();
        double K = _vanillaOption->_strike;
        // Le delta vanilla ne depend que de d1.
        double d1 = ComputeD1(K, T);

        if (_vanillaOption->GetOptionType() == OptionType::call) {
            return NormalCDF(d1);
        }
        else {
            return NormalCDF(d1) - 1;
        }
    }
    else {

        double T = _digitalOption->getExpiry();
        double K = _digitalOption->_strike;
        // d2 s'obtient en retirant sigma * sqrt(T) a d1.
        double d1 = ComputeD1(K, T);
        double d2 = d1 - _sigma * std::sqrt(T);

        if (_digitalOption->GetOptionType() == OptionType::call) {
            return std::exp(-_r * T) * NormalPDF(d2) / (_S0 * _sigma * std::sqrt(T)); 
        }
        else {
            return -std::exp(-_r * T) * NormalPDF(d2) / (_S0 * _sigma * std::sqrt(T));

        }
    }

}
