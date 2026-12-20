#include <algorithm>
#include <limits>
#include "CRRPricer.h"

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
    double up, double down, double interest_rate)
    : _option(option), _depth(depth), _asset_price(asset_price),
    _up(up), _down(down), _interest_rate(interest_rate)
{
    initializeTree();
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
    double r, double volatility)
    : _option(option), _depth(depth), _asset_price(asset_price)
{
    if (option == nullptr || depth <= 0 || !std::isfinite(r)
        || !std::isfinite(volatility) || volatility <= 0.0) {
        throw std::invalid_argument("Invalid Black-Scholes parameters for CRR");
    }

    // Schema de la section 8 du sujet. Chaque rendement correspond a un pas.
    const double h = option->getExpiry() / depth;
    const double drift = (r + volatility * volatility / 2.0) * h;
    const double diffusion = volatility * std::sqrt(h);
    _up = std::expm1(drift + diffusion);
    _down = std::expm1(drift - diffusion);
    _interest_rate = std::expm1(r * h);
    initializeTree();
}

void CRRPricer::initializeTree() {
    if (_option == nullptr || _depth < 0) {
        throw std::invalid_argument("Invalid option or tree depth");
    }

    // Condition de non-arbitrage : D < R < U.
    if (!std::isfinite(_up) || !std::isfinite(_down)
        || !(_down < _interest_rate && _interest_rate < _up)) {
        throw std::runtime_error("invalid risk free rate");
    }

    // La moyenne d'une trajectoire n'est pas representee par cet arbre.
    if (_option->isAsianOption()) {
        throw std::invalid_argument("CRRPricer does not support Asian options");
    }

    _pricetree.setDepth(_depth);
    if (_option->isAmericanOption()) {
        _exercise.setDepth(_depth);
    }
}

double CRRPricer::stockPrice(int n, int i) const {
    // A la date n, le chemin comporte i hausses et n - i baisses.
    return _asset_price * std::pow(1 + _up, i) * std::pow(1 + _down, n - i);
}

void CRRPricer::compute() {
    const bool american = _option->isAmericanOption();

    // Probabilite risque-neutre d'une hausse sur un pas.
    double q = (_interest_rate - _down) / (_up - _down);

    // A l'echeance, le prix est directement le payoff.
    for (int i = 0; i <= _depth; ++i) {

        double S = stockPrice(_depth, i);
        double payoff = _option->payoff(S);
        _pricetree.setNode(_depth, i, payoff);
        if (american) {
            // A l'echeance, on exerce si le gain est positif.
            _exercise.setNode(_depth, i, payoff > 0.0);
        }
    }

    // Remontee : moyenne risque-neutre des deux fils, puis actualisation.
    for (int n = _depth - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            double H_up = _pricetree.getNode(n + 1, i + 1);
            double H_down = _pricetree.getNode(n + 1, i);

            double H = (q * H_up + (1 - q) * H_down) / (1 + _interest_rate);
            if (american) {
                // H est la valeur d'attente. En cas d'egalite, on exerce.
                const double intrinsic = _option->payoff(stockPrice(n, i));
                const double scale = std::max(std::abs(intrinsic), std::abs(H));
                const double tol = 8.0 * std::numeric_limits<double>::epsilon() * scale;
                _exercise.setNode(n, i, intrinsic >= H - tol);
                H = std::max(intrinsic, H);
            }
            _pricetree.setNode(n, i, H);
        }

    }

    _computed = true;

}

double CRRPricer::operator()(bool closed_form) {
    // Une somme des seuls payoffs finaux ignorerait l'exercice anticipe.
    if (closed_form && !_option->isAmericanOption()) {

        // Probabilite risque-neutre d'une hausse sur un pas.
        double q = (_interest_rate - _down) / (_up - _down);
        const double discount = std::pow(1 + _interest_rate, -_depth);
        // Un arrondi peut donner exactement 0 ou 1. Un seul noeud est alors atteint.
        if (q == 0.0 || q == 1.0) {
            const int i = (q == 1.0) ? _depth : 0;
            return discount * _option->payoff(stockPrice(_depth, i));
        }

        // Pour un grand arbre, le coefficient binomial seul peut depasser un double.
        // lgamma(n + 1) donne log(n!). On repasse en probabilite apres ponderation.
        const double logFactorial = std::lgamma(_depth + 1.0);
        const double logUp = std::log(q);
        const double logDown = std::log1p(-q);
        double sum{ 0.0 };
        for (int i = 0; i <= _depth; ++i) {

            double S = stockPrice(_depth, i);
            double payoff = _option->payoff(S);
            const double logBinomial = logFactorial - std::lgamma(i + 1.0)
                - std::lgamma(_depth - i + 1.0);
            const double probability = std::exp(logBinomial + i * logUp + (_depth - i) * logDown);
            sum += probability * payoff;
        }

        // Actualisation sur les N pas de l'arbre.
        return discount * sum;

    }

    // Le premier appel calcule l'arbre ; les suivants reutilisent la racine.
    if (!_computed)
    {
        compute();
    }

    return get(0, 0);

}
