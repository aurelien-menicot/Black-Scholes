#ifndef SOLVEUR_COMPLET_H
#define SOLVEUR_COMPLET_H

#include <vector>

#include "option.h"

/**
 * @brief Résout l'EDP complète de Black-Scholes par Crank-Nicolson.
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
     * @brief Construit le solveur avec les paramètres numériques du projet.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param sigma Volatilité.
     * @param K Strike.
     * @param L Borne maximale du prix du sous-jacent.
     * @param M Nombre d'intervalles en temps.
     * @param N Nombre d'intervalles en prix.
     */
    SolveurComplet(double T,double r,double sigma,double K,double L,int M,int N);

    /**
     * @brief Résout l'EDP complète et calcule C(0,S_j) sur la grille en prix.
     * @param option Option à calculer, par exemple un Put ou un Call.
     * @return Vecteur contenant C(0,S_j), pour j allant de 0 à N.
     */
    std::vector<double> resoudre(const Option& option) const;
};

#endif