#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "BinaryTree.h"
#include "CRRPricer.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "BlackScholesPricer.h"
#include "CallOption.h"
#include "PutOption.h"

// Outils de verification locaux a ce fichier de test.
namespace {

    constexpr double expiry = 1.0;
    constexpr double strike = 100.0;
    constexpr double spot = 100.0;
    // Les tests deterministes comparent les nombres avec cette tolerance absolue.
    constexpr double tolerance = 1e-10;

    int failures = 0;

    void checkNear(const char* label, double actual, double expected) {
        const bool passed = std::abs(actual - expected) <= tolerance;
        if (!passed) {
            ++failures;
        }
        std::cout << (passed ? "[OK]   " : "[FAIL] ") << label
            << " | obtenu = " << actual << " | attendu = " << expected << '\n';
    }

    void checkCRR(const char* label, Option& option, double expected) {
        // Les parametres CRR sont des rendements par pas, en decimales.
        CRRPricer pricer(&option, 2, spot, 0.25, -0.25, 0.05);
        const double backward = pricer();  // Premier appel, sans compute() explicite.
        const double closedForm = pricer(true);

        std::cout << label << '\n';
        checkNear("  Backward induction", backward, expected);
        checkNear("  Formule fermee", closedForm, expected);
        checkNear("  Accord des deux methodes", backward, closedForm);
        checkNear("  Racine de l'arbre", pricer.get(0, 0), expected);
        checkNear("  Deuxieme appel", pricer(), expected);
    }

}  // namespace

int main() {
    std::cout << std::setprecision(12);

    CallOption call(expiry, strike);
    PutOption put(expiry, strike);

    checkNear("Call vanilla, S_T = 110", call.payoff(110.0), 10.0);
    checkNear("Call vanilla, S_T = 90", call.payoff(90.0), 0.0);
    checkNear("Put vanilla, S_T = 110", put.payoff(110.0), 0.0);
    checkNear("Put vanilla, S_T = 90", put.payoff(90.0), 10.0);
    const double rate = 0.05;
    const double volatility = 0.20;
    BlackScholesPricer bsCall(&call, spot, rate, volatility);
    BlackScholesPricer bsPut(&put, spot, rate, volatility);
    checkNear("Prix call vanilla", bsCall(), 10.45058357218555);
    checkNear("Delta call vanilla", bsCall.delta(), 0.636830651175619);
    checkNear("Prix put vanilla", bsPut(), 5.573526022256964);
    checkNear("Delta put vanilla", bsPut.delta(), -0.363169348824381);

    EuropeanDigitalCallOption digitalCall(expiry, strike);
    EuropeanDigitalPutOption digitalPut(expiry, strike);

    std::cout << "\n--- Cox-Ross-Rubinstein ---\n";
    // A deux pas, les cours finaux sont 56.25, 93.75 et 156.25.
    // Avec q = 0.60, leurs probabilites sont 0.16, 0.48 et 0.36.
    const double growth = 1.05 * 1.05;
    checkCRR("Call vanilla", call, 0.36 * 56.25 / growth);
    checkCRR("Put vanilla", put, (0.16 * 43.75 + 0.48 * 6.25) / growth);
    checkCRR("Call digital", digitalCall, 0.36 / growth);
    checkCRR("Put digital", digitalPut, (0.16 + 0.48) / growth);

    std::cout << '\n' << failures << " test(s) en echec.\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
