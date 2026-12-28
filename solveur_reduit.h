#ifndef SOLVEUR_REDUIT_H
#define SOLVEUR_REDUIT_H

#include <vector>

#include "option.h"

/**
 * @brief Résout l'EDP réduite obtenue par changement de variables.
 */
class SolveurReduit {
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
     * @brief Construit un solveur de l'EDP réduite.
     */
    SolveurReduit(
        double T,
        double r,
        double sigma,
        double K,
        double L,
        int M,
        int N
    );

    /**
     * @brief Calcule C(0,S) après résolution de l'EDP réduite.
     * @param option Option à calculer : put ou call.
     * @return Valeurs de C(0,S_j), pour j allant de 0 à N.
     */
    std::vector<double> resoudre(const Option& option) const;
};

#endif
