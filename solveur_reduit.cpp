#include "solveur_reduit.h"

#include <vector>

//Ton camarade devra notamment préciser dans son code et dans le rapport 
// comment il passe de la grille transformée à la grille \(S_j\). C’est le point qui rend l’interface entre les deux solveurs délicat.

SolveurReduit::SolveurReduit(
    double T,
    double r,
    double sigma,
    double K,
    double L,
    int M,
    int N
) : T_(T),
    r_(r),
    sigma_(sigma),
    K_(K),
    L_(L),
    M_(M),
    N_(N) {
}

std::vector<double> SolveurReduit::resoudre(
    const Option& option
) const {
    double pasTemps = T_ / M_;
    double pasPrix = L_ / N_;

    // À compléter avec la grille correspondant aux variables transformées.
    // Ne pas supposer que le nouvel espace est directement le prix S.
    std::vector<std::vector<double>> valeurs(
        M_ + 1,
        std::vector<double>(N_ + 1, 0.0)
    );

    /*
     * TODO :
     * 1. appliquer le changement de variables choisi ;
     * 2. transformer la condition terminale et les conditions aux bords ;
     * 3. résoudre l'EDP réduite avec le schéma implicite ;
     * 4. revenir aux variables d'origine pour obtenir C(0,S_j).
     *
     * Important : cette méthode doit renvoyer N_ + 1 valeurs,
     * dans le même ordre que SolveurComplet::resoudre.
     */

    (void)option;
    (void)pasTemps;
    (void)pasPrix;
    (void)valeurs;

    return std::vector<double>(N_ + 1, 0.0);
}
