#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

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

    std::cout << '\n' << failures << " test(s) en echec.\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
