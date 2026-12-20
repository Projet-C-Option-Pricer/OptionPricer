#ifndef BINARYTREE_H
#define BINARYTREE_H
#include <iostream>
#include <vector>
#include "OptionType.h"



// Le compilateur doit voir les definitions pour chaque type T utilise.
// Tout reste donc ici : aucun fichier .tpp n'est necessaire.
template <typename T>

class BinaryTree
{

private :

	// La ligne n contient n + 1 noeuds, numerotes de 0 a n.
	std::vector<std::vector<T>> _tree;
	int _depth;

public :
	BinaryTree()
		: _depth(0) {}

	// Redimensionne les lignes ; les valeurs conservees restent en place.
	void setDepth(int depth) {
		_depth = depth;
		_tree.resize(depth + 1);
		for (int n = 0; n <= depth; ++n) {
			_tree[n].resize(n + 1);
		}
	}

	// at() verifie les indices et signale un acces hors limites.
	void setNode(int n, int i, T value) {
		_tree.at(n).at(i) = value;
	}

	T getNode(int n, int i) const {
		return _tree.at(n).at(i);
	}

	// Affichage existant : une ligne par niveau de l'arbre.
	void display() const {
		for (int n = 0; n <= _depth; ++n) {
			for (int i = 0; i <= n; ++i) {
				std::cout << getNode(n, i) << " ";
			}
			std::cout << std::endl;
		}
	}



};
#endif