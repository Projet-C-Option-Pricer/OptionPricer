#ifndef MT_H
#define MT_H

#include <random>

// Acces commun a un unique moteur aleatoire, initialise une seule fois.
class MT {
private:
    // La classe sert seulement d'acces au moteur partage.
    MT() = default;
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

    static std::mt19937& engine() {
        // static conserve le meme moteur entre les appels.
        static std::mt19937 generator{ 42 };
        return generator;
    }


public:
    // Tirage uniforme dans [0, 1).
    static double rand_unif() {
        std::uniform_real_distribution<double> distribution(0.0, 1.0);
        return distribution(engine());
    }

    // Tirage selon une loi normale de moyenne 0 et de variance 1.
    static double rand_norm() {

        // Conserve aussi le second tirage eventuellement mis en cache.
        static std::normal_distribution<double> distribution(0.0, 1.0);
        return distribution(engine());
    }

};

#endif
