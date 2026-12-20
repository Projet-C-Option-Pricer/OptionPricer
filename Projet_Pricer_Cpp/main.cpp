#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "BlackScholesMCPricer.h"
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

    // Le type concret permet de choisir le constructeur vanilla ou digital.
    template <typename EuropeanOption>
    void compareEuropean(const char* label, EuropeanOption& option) {
        const double initialPrice = 95.0;
        const double rate = 0.02;
        const double volatility = 0.20;
        BlackScholesPricer bs(&option, initialPrice, rate, volatility);
        CRRPricer tree(&option, 150, initialPrice, rate, volatility);
        BlackScholesMCPricer mc(&option, initialPrice, rate, volatility);
        mc.generate(100000);
        const auto ci = mc.confidenceInterval();

        std::cout << label << " | Black-Scholes = " << bs()
            << " | CRR = " << tree() << " | Monte Carlo = " << mc()
            << " | IC 95 % = [" << ci[0] << ", " << ci[1] << "]\n";
        checkNear("  Arbre et somme binomiale", tree(), tree(true));
    }

    void checkAmericanOptions() {
        AmericanCallOption call(expiry, strike);
        AmericanPutOption put(expiry, strike);
        CRRPricer callTree(&call, 2, spot, 0.25, -0.25, 0.05);
        CRRPricer putTree(&put, 2, spot, 0.25, -0.25, 0.05);
        callTree.compute();
        putTree.compute();

        // A 75, exercer le put rapporte 25. A 125, il vaut mieux attendre.
        checkNear("Valeur du put apres une baisse", putTree.get(1, 0), 25.0);
        checkNear("Exercice du put apres une baisse", putTree.getExercise(1, 0), true);
        checkNear("Attente du put apres une hausse", putTree.getExercise(1, 1), false);
        const double putUp = 0.40 * 6.25 / 1.05;
        checkNear("Prix put americain", putTree(), (0.40 * 25.0 + 0.60 * putUp) / 1.05);
        // A 75, le call vaut zero dans les deux branches. L'egalite donne true.
        checkNear("Exercice en cas d'egalite", callTree.getExercise(1, 0), true);
        checkNear("Prix call americain", callTree(), 0.36 * 56.25 / (1.05 * 1.05));

        // Egalite exacte en reel, mais l'arrondi double donne une attente de 50.000000000000007.
        AmericanCallOption tieCall(1.0, 50.0);
        CRRPricer tieTree(&tieCall, 1, 100.0, 0.1, -0.1, 0.0);
        tieTree.compute();
        checkNear("Exercice a egalite positive", tieTree.getExercise(0, 0), true);
        checkNear("Prix a egalite positive", tieTree(), 50.0);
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

    std::cout << "\n--- Exercice anticipe ---\n";
    checkAmericanOptions();

    std::cout << "\n--- Comparaison des prix europeens a six mois ---\n";
    CallOption call6m(0.5, strike);
    PutOption put6m(0.5, strike);
    EuropeanDigitalCallOption digitalCall6m(0.5, strike);
    EuropeanDigitalPutOption digitalPut6m(0.5, strike);
    compareEuropean("Call", call6m);
    compareEuropean("Put", put6m);
    compareEuropean("Call digital", digitalCall6m);
    compareEuropean("Put digital", digitalPut6m);

    // Memes parametres que le test 3 du professeur.
    AmericanCallOption americanCall6m(0.5, strike);
    AmericanPutOption americanPut6m(0.5, strike);
    CRRPricer americanCallTree(&americanCall6m, 150, 95.0, 0.02, 0.20);
    CRRPricer americanPutTree(&americanPut6m, 150, 95.0, 0.02, 0.20);
    std::cout << "Call americain = " << americanCallTree()
        << " | Put americain = " << americanPutTree() << '\n';

    std::cout << '\n' << failures << " test(s) en echec.\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
