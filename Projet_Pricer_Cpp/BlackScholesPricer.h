#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H
#include <algorithm>
#include <iostream>
#include <cmath>
#include <numbers>
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"
#include "OptionType.h"

// Formules fermees pour les options europeennes vanilla et digitales.
class BlackScholesPricer
{

private :
	// Un seul de ces deux pointeurs est renseigne par le constructeur.
	// Le pricer utilise l'option mais ne la detruit pas.
	EuropeanVanillaOption* _vanillaOption;
	EuropeanDigitalOption* _digitalOption;
	// S0 : cours initial ; r : taux continu ; sigma : volatilite.
	// Taux, volatilite et maturite doivent utiliser la meme unite de temps.
	double _S0;
	double _r;
	double _sigma;

	// Terme d1 commun aux formules de prix et de delta.
	double ComputeD1(double K, double T) {
		return (std::log(_S0 / K) + (_r + std::pow(_sigma, 2) / 2) * T) / (_sigma * std::sqrt(T));
	}

	// Fonction de repartition de la loi normale centree reduite.
	double NormalCDF(double x) {
		return std::erfc(-x / std::sqrt(2)) * 0.5;
	}
	
	// Densite de cette meme loi, utilisee pour les deltas digitaux.
	double NormalPDF(double x) {
		return (1 / std::sqrt(2 * std::numbers::pi)) * std::exp(-std::pow(x, 2) / 2);
	}

public : 

	BlackScholesPricer(EuropeanVanillaOption* option, double S0, double r, double sigma) 
		: _vanillaOption(option),_digitalOption(nullptr), _S0(S0), _r(r), _sigma(sigma) { }

	BlackScholesPricer(EuropeanDigitalOption* option, double S0, double r, double sigma)
		: _vanillaOption(nullptr), _digitalOption(option), _S0(S0), _r(r), _sigma(sigma) { }

	
	// Calcule le prix analytique de l'option vanilla ou digitale.
	double operator()();	

	// Le delta mesure la sensibilite du prix au cours initial du sous-jacent.
	double delta();
};
#endif

