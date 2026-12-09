#ifndef CRRPRICER_H
#define CRRPRICER_H
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>
#include "Option.h"
#include "BinaryTree.h"
#include "OptionType.h"

// Arbre binomial pour les options europeennes actuellement implementees.
class CRRPricer {

private:
	// Pointeur vers une option qui doit rester vivante pendant le calcul.
	Option* _option;
	int _depth;
	double _asset_price;
	double _up;
	double _down;
	double _interest_rate;
	// H(n, i) : valeur de l'option a chaque noeud.
	BinaryTree<double> _pricetree;
	// Evite de reconstruire l'arbre si le prix est redemande.
	bool _computed;


public:
	// up, down et interest_rate sont des rendements par pas : U, D et R.
	CRRPricer(Option* option, int depth, double asset_price,
		double up, double down, double interest_rate);

	// Remplit les payoffs finaux puis remonte l'arbre jusqu'a sa racine.
	void compute();

	double get(int n, int i) const {
		return _pricetree.getNode(n, i);
	}

	// false : arbre avec mise en cache ; true : somme binomiale explicite.
	double operator()(bool closed_form = false);


};
#endif