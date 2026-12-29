#ifndef SOLVEUR_REDUIT_H
#define SOLVEUR_REDUIT_H

#include <vector>

#include "option.h"

/**
 * @brief Résout l'EDP réduite obtenue par changement de variables.
 *
 * On pose tau = T - t, x = ln(s) + a*tau et C(t,s) = exp(-r*tau) * u(tau,x),
 * avec a = r - sigma^2/2 et mu = sigma^2/2. La fonction u vérifie alors
 * l'équation de la chaleur du/dtau = mu * d2u/dx2, résolue par un schéma
 * implicite sur une grille régulière en x.
 */
class SolveurReduit {
private:
    double T_;      ///< Temps terminal.
    double r_;      ///< Taux d'intérêt.
    double sigma_;  ///< Volatilité du sous-jacent.
    double K_;      ///< Strike.
    double L_;      ///< Borne maximale du prix du sous-jacent.
    int M_;         ///< Nombre d'intervalles en temps.
    int N_;         ///< Nombre d'intervalles en espace.

    double a_;     ///< Vitesse de décalage a = r - sigma^2/2.
    double xMin_;  ///< Bord gauche de la grille : ln(0.01), car ln(0) n'existe pas.
    double xMax_;  ///< Bord droit de la grille : ln(L) + a*T.
    double pasX_;  ///< Pas de la grille en x.

    /**
     * @brief Avance la solution d'un pas de temps avec le schéma implicite.
     * @param u Solution au temps précédent, remplacée par la solution au temps tau.
     * @param tau Nouveau temps, compté depuis la date terminale.
     * @param option Option à calculer, pour les conditions aux bords.
     */
    void avancer(std::vector<double>& u, double tau, const Option& option) const;

    /**
     * @brief Passe de la grille en x à la grille des prix S_j, à tau = T.
     * @param u Solution de l'EDP réduite à tau = T.
     * @param option Option à calculer, pour la valeur en S = 0.
     * @return Valeurs de C(0,S_j), pour j allant de 0 à N.
     */
    std::vector<double> revenirAuxPrix(
        const std::vector<double>& u,
        const Option& option
    ) const;

public:
    /**
     * @brief Construit un solveur de l'EDP réduite.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param sigma Volatilité du sous-jacent.
     * @param K Strike.
     * @param L Borne maximale du prix du sous-jacent.
     * @param M Nombre d'intervalles en temps.
     * @param N Nombre d'intervalles en espace.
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
