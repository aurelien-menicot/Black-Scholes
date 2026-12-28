#include "solveur_complet.h"

#include <vector>

SolveurComplet::SolveurComplet(double T,double r,double sigma,double K,double L,int M,int N) : T_(T),
    r_(r), sigma_(sigma), K_(K), L_(L), M_(M), N_(N) {}

std::vector<double> SolveurComplet::resoudre(const Option& option) const {
    double pasTemps = T_ / M_;
    double pasPrix = L_ / N_;

    // valeurs[n][j] représente C(t_n, S_j).
    // n = 0 correspond à t = 0 ; n = M_ correspond à t = T.
    std::vector<std::vector<double>> valeurs(
        M_ + 1,
        std::vector<double>(N_ + 1, 0.0)
    );

    // À t = T, la solution est le payoff.
    for (int j = 0; j <= N_; j++) {
        double S = j * pasPrix;
        valeurs[M_][j] = option.payoff(S, K_);
    }

    /*
     * TODO : appliquer Crank-Nicolson de t = T vers t = 0.
     *
     * Attention :
     * - indices de temps : M_-1, M_-2, ..., 0 ;
     * - les bords doivent être imposés à chaque temps ;
     * - le système pour les points intérieurs est tridiagonal ;
     * - le résultat final à renvoyer est valeurs[0].
     */

    (void)pasTemps;

    return valeurs[0];
}
