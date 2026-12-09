#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H
#include <iostream>
#include <stdexcept>
#include "Option.h"
#include "OptionType.h"


// Base abstraite des options digitales, au payoff egal a 0 ou 1.
class EuropeanDigitalOption : public Option
{
private:

	double _strike{};

public:
	EuropeanDigitalOption(double expiry, double strike)
		: Option(expiry), _strike(strike)
	{
		if (expiry < 0.0 || strike < 0.0)
			throw std::runtime_error("invalide expiry or strike");
	}
	virtual OptionType GetOptionType() = 0;
	
	// Autorise le pricer analytique a lire le strike prive.
	friend class BlackScholesPricer;

protected :
	
	double GetStrike() const {
		return _strike;
	}
};
#endif



