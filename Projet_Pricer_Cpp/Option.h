#ifndef OPTION_H
#define OPTION_H
#include <iostream>
#include <stdexcept>
#include <vector>

// Classe abstraite commune : chaque option definit son propre payoff.
class Option
{
private :

	// Maturite exprimee dans la meme unite de temps que les taux.
	double _expiry{};

public : 
	Option(double expiry) : _expiry(expiry) {}
	// Les tests du professeur detruisent les options a travers des Option*.
	virtual ~Option() = default;
	
	// Gain a l'echeance pour un cours donne ; methode purement virtuelle.
	virtual double payoff(double) = 0;
	
	// Par defaut, seul le dernier cours de la trajectoire sert au payoff.
	virtual double payoffPath(std::vector<double> path);

	// Une option ordinaire ne depend pas de la moyenne d'une trajectoire.
	virtual bool isAsianOption() {
		return false;
	}
	
	// Seules les options americaines autorisent l'exercice avant l'echeance.
	virtual bool isAmericanOption() {
		return false;
	}

	double getExpiry() const {
		return _expiry;
	}
};
#endif 
