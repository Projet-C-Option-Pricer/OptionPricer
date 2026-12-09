#ifndef EUROPEANVANILLAOPTION_H
#define EUROPEANVANILLAOPTION_H
#include <iostream>
#include <stdexcept>
#include "Option.h"
#include "OptionType.h"

// Base abstraite des calls et puts europeens vanilla.
class EuropeanVanillaOption : public Option
{
private:

	double _strike{};

public:
	EuropeanVanillaOption(double expiry, double strike)
		: Option(expiry), _strike(strike)
	{
		if (expiry < 0.0 || strike < 0.0)
			throw std::runtime_error("invalide expiry or strike");
	}
	virtual OptionType GetOptionType() = 0;
	
	// Autorise le pricer analytique a lire le strike prive.
	friend class BlackScholesPricer;

protected :
	
	double GetStrike() {
		return _strike;
	}
};
#endif