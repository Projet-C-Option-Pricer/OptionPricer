#ifndef BLACKSCHOLESMCPRICER_H
#define BLACKSCHOLESMCPRICER_H
#include <vector>
#include "Option.h"

// Estimation du prix par moyenne de payoffs actualises.
class BlackScholesMCPricer {
private:
    Option* _option;
    double _initial_price;
    double _interest_rate;
    double _volatility;
    // Statistiques cumulees : aucune trajectoire n'est conservee dans l'objet.
    int _nbPaths{ 0 };
    double _meanPayoff{ 0.0 };
    double _varianceSum{ 0.0 };

public:
    BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility);

    // Ajoute de nouvelles simulations a celles deja effectuees.
    void generate(int nb_paths);

    int getNbPaths() const {
        return _nbPaths;
    }

    // Prix courant ; il faut avoir genere au moins une trajectoire.
    double operator()() const;

    // Intervalle de confiance a 95 %, defini a partir de deux trajectoires.
    std::vector<double> confidenceInterval() const;

};

#endif
