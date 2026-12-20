#ifndef CRRPRICER_H
#define CRRPRICER_H
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cmath>
#include "Option.h"
#include "BinaryTree.h"
#include "OptionType.h"

// Arbre binomial pour les options europeennes et americaines.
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
	// Pour une americaine, chaque case indique si on exerce a ce noeud.
	BinaryTree<bool> _exercise;
	// Evite de reconstruire l'arbre si le prix est redemande.
	bool _computed{ false };

	void initializeTree();
	double stockPrice(int n, int i) const;


public:
	// up, down et interest_rate sont des rendements par pas : U, D et R.
	CRRPricer(Option* option, int depth, double asset_price,
		double up, double down, double interest_rate);

	// Parametres Black-Scholes : taux continu et volatilite annualisee.
	CRRPricer(Option* option, int depth, double asset_price,
		double r, double volatility);

	// Remplit les payoffs finaux puis remonte l'arbre jusqu'a sa racine.
	void compute();

	double get(int n, int i) const {
		return _pricetree.getNode(n, i);
	}

	bool getExercise(int n, int i) const {
		return _option->isAmericanOption() && _exercise.getNode(n, i);
	}

	// La somme binomiale explicite est reservee aux europeennes.
	double operator()(bool closed_form = false);


};
#endif