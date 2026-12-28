#ifndef SOLVEUR_COMPLET_H
#define SOLVEUR_COMPLET_H

#include <vector>

#include "Option.h"

/**
 * @brief Résout l'EDP complète de Black-Scholes.
 */
class SolveurComplet {
private:
    double T_;
    double r_;
    double sigma_;
    double K_;
    double L_;
    int M_;
    int N_;

public:
    /**
     * @brief Construit un solveur avec les paramètres numériques du projet.
     */
    SolveurComplet(
        double T,
        double r,
        double sigma,
        double K,
        double L,
        int M,
        int N
    );

    /**
     * @brief Calcule C(0,S) pour tous les points de la grille en S.
     * @param option Option à calculer : put ou call.
     * @return Valeurs de C(0,S_j), pour j allant de 0 à N.
     */
    std::vector<double> resoudre(const Option& option) const;
};

#endif
