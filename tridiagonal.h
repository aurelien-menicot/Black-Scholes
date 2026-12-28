#ifndef TRIDIAGONAL_H
#define TRIDIAGONAL_H

#include <vector>

/**
 * @brief Résout un système linéaire tridiagonal avec l'algorithme de Thomas.
 *
 * Pour n inconnues x_0, ..., x_{n-1}, la ligne i du système s'écrit :
 * sousDiag[i] * x_{i-1} + diag[i] * x_i + surDiag[i] * x_{i+1} = second[i].
 *
 * Les quatre vecteurs ont la même taille n, pour que l'indice i désigne
 * toujours la ligne i. sousDiag[0] et surDiag[n-1] n'existent pas dans la
 * matrice : leur valeur est ignorée.
 *
 * L'algorithme n'échange pas de lignes. Il suffit que la diagonale soit
 * strictement dominante (|diag[i]| > |sousDiag[i]| + |surDiag[i]|) pour
 * qu'aucune division par zéro ne se produise.
 *
 * @param sousDiag Coefficients sous la diagonale.
 * @param diag Coefficients de la diagonale.
 * @param surDiag Coefficients au-dessus de la diagonale.
 * @param second Second membre.
 * @return Solution x, de taille n.
 * @throw std::invalid_argument Si les vecteurs sont vides ou de tailles différentes.
 */
std::vector<double> resoudreTridiagonal(
    const std::vector<double>& sousDiag,
    const std::vector<double>& diag,
    const std::vector<double>& surDiag,
    const std::vector<double>& second
);

#endif
