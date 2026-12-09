#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H
#include <algorithm>
#include "EuropeanDigitalOption.h"
#include "OptionType.h"

// Call digital : verse 1 si le cours final atteint ou depasse le strike.
class EuropeanDigitalCallOption : public EuropeanDigitalOption
{

public:
	EuropeanDigitalCallOption(double expiry, double strike)
		: EuropeanDigitalOption(expiry, strike) {
	}

	double payoff(double z) override {
		return (z >= GetStrike()) ? 1.0 : 0.0;
	}

	OptionType GetOptionType() override {
		return OptionType::call;
	}

};

#endif
