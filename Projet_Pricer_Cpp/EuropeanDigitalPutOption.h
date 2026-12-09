#ifndef EUROPEANDIGITALPUTOPTION_H
#define EUROPEANDIGITALPUTOPTION_H
#include <algorithm>
#include "EuropeanDigitalOption.h"
#include "OptionType.h"

// Put digital : verse 1 si le cours final est inferieur ou egal au strike.
class EuropeanDigitalPutOption : public EuropeanDigitalOption
{

public:
	EuropeanDigitalPutOption(double expiry, double strike)
		: EuropeanDigitalOption(expiry, strike) {
	}

	double payoff(double z) override {
		return (z <= GetStrike()) ? 1.0 : 0.0;
	}

	OptionType GetOptionType() override {
		return OptionType::put;
	}

};

#endif
