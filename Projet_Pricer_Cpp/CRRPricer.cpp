#include "CRRPricer.h"

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
    double up, double down, double interest_rate)
    : _option(option), _depth(depth), _asset_price(asset_price),
    _up(up), _down(down), _interest_rate(interest_rate), _computed(false)
{
    // Condition de non-arbitrage : D < R < U.
    if (interest_rate >= up || interest_rate <= down) {
        throw std::runtime_error("invalid risk free rate");
    }

    // La moyenne d'une trajectoire n'est pas representee par cet arbre.
    if (option->isAsianOption()) {
        throw std::invalid_argument("CRRPricer does not support Asian options");
    }

    _pricetree.setDepth(depth);
}

void CRRPricer::compute() {

    // Probabilite risque-neutre d'une hausse sur un pas.
    double q = (_interest_rate - _down) / (_up - _down);

    // A l'echeance, le prix est directement le payoff.
    for (int i = 0; i <= _depth; ++i) {

        double S = _asset_price * std::pow(1 + _up, i) * std::pow(1 + _down, _depth-i);
        double payoff = _option->payoff(S);
        _pricetree.setNode(_depth, i, payoff);

    }

    // Remontee : moyenne risque-neutre des deux fils, puis actualisation.
    for (int n = _depth - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            double H_up = _pricetree.getNode(n + 1, i + 1);
            double H_down = _pricetree.getNode(n + 1, i);

            double H = (q * H_up + (1 - q) * H_down) / (1 + _interest_rate);
            _pricetree.setNode(n, i, H);
        }

    }

    _computed = true;

}

double CRRPricer::operator()(bool closed_form) {
    if (closed_form) {

        // Probabilite risque-neutre d'une hausse sur un pas.
        double q = (_interest_rate - _down) / (_up - _down);
        double sum{ 0.0 };
        // A l'echeance, le prix est directement le payoff.
        for (int i = 0; i <= _depth; ++i) {

            double S = _asset_price * std::pow(1 + _up, i) * std::pow(1 + _down, _depth - i);
            double payoff = _option->payoff(S);
            // C(N, i) q^i (1-q)^(N-i) calcule en logarithme : C(N, i) seul
            // depasse la capacite d'un double des que N depasse environ 1000.
            double logProbability = std::lgamma(_depth + 1.0) - std::lgamma(i + 1.0)
                - std::lgamma(_depth - i + 1.0)
                + i * std::log(q) + (_depth - i) * std::log(1 - q);
            double probability = std::exp(logProbability);

            sum += probability * payoff;
        }

        // Actualisation sur les N pas de l'arbre.
        return std::pow(1 + _interest_rate, -_depth) * sum;

    }

    // Le premier appel calcule l'arbre ; les suivants reutilisent la racine.
    if (!_computed)
    {
        compute();
    }

    return get(0, 0);

}
