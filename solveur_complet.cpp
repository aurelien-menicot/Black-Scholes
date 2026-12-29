#include "solveur_complet.h"
#include "tridiagonal.h"

#include <stdexcept>
#include <vector>


namespace {//utilisation du namespace pour garder les fonctions internes au .cpp, puisqu'elles ne sont utiles pour le programme qu'ici

/**
 * @brief Initialise la ligne terminale avec le payoff et les conditions aux bords.
 * @param valeurs Grille des prix de l'option, modifiée par la fonction.
 * @param option Put ou Call utilisé pour calculer le payoff et les bords.
 * @param T Temps terminal.
 * @param r Taux d'intérêt.
 * @param K Strike.
 * @param L Borne maximale du prix du sous-jacent.
 * @param pasPrix Pas de discrétisation en prix.
 * @param M Nombre d'intervalles en temps.
 * @param N Nombre d'intervalles en prix.
 */
void initialiserValeursTerminales(std::vector<std::vector<double>>& valeurs,const Option& option,double T,double r,double K,double L,double pasPrix,int M,int N) {
    for (int j = 0; j <= N; j++) {
        double S = j * pasPrix;
        valeurs[M][j] = option.payoff(S, K);
    }

    // On applique les conditions aux bords, y compris au temps terminal.
    valeurs[M][0] = option.conditionGauche(T, T, r, K);
    valeurs[M][N] = option.conditionDroite(T, T, r, K, L);
}

/**
 * @brief Construit les diagonales et le second membre du système de Crank-Nicolson.
 * @param n Indice de la ligne temporelle à calculer.
 * @param N Nombre d'intervalles en prix.
 * @param r Taux d'intérêt.
 * @param sigma Volatilité.
 * @param pasTemps Pas de discrétisation en temps.
 * @param pasPrix Pas de discrétisation en prix.
 * @param valeurs Grille contenant notamment la ligne temporelle déjà connue.
 * @param sousDiag Diagonale inférieure du système, remplie par la fonction.
 * @param diag Diagonale principale du système, remplie par la fonction.
 * @param surDiag Diagonale supérieure du système, remplie par la fonction.
 * @param second Second membre du système, rempli par la fonction.
 */
void construireSysteme(int n,int N,double r,double sigma,double pasTemps,double pasPrix,const std::vector<std::vector<double>>& valeurs,std::vector<double>& sousDiag,std::vector<double>& diag,std::vector<double>& surDiag,std::vector<double>& second) {
    int nombrePointsInterieurs = N - 1;
    double demiPasTemps = pasTemps / 2.0;

    for (int k = 0; k < nombrePointsInterieurs; k++) {
        int j = k + 1;//pour suivre les prix de 1 à N-1
        double S = j * pasPrix;

        double diffusion = 0.5 * sigma * sigma * S * S;
        double alpha =diffusion / (pasPrix * pasPrix)- r * S / (2.0 * pasPrix);
        double beta =-2.0*diffusion / (pasPrix * pasPrix)- r;
        double gamma =diffusion / (pasPrix * pasPrix)+ r * S / (2.0 * pasPrix);

        diag[k] = 1.0 - demiPasTemps * beta;

        if (k > 0) {
            sousDiag[k] = -demiPasTemps * alpha;
        }

        if (k < nombrePointsInterieurs - 1) {
            surDiag[k] = -demiPasTemps * gamma;
        }

        second[k] = demiPasTemps * alpha * valeurs[n + 1][j - 1] + (1.0 + demiPasTemps * beta) * valeurs[n + 1][j] + demiPasTemps * gamma * valeurs[n + 1][j + 1];

        //puis calcul des bords qui deviennent connus et ne doivent pas être calculés par l'algorithme de Thomas
        if (j == 1) {
            second[k] += demiPasTemps * alpha * valeurs[n][0];
        }

        if (j == N - 1) {
            second[k] += demiPasTemps * gamma * valeurs[n][N];
        }
    }
}

/**
 * @brief Calcule une ligne de la solution à l'aide du schéma de Crank-Nicolson.
 * @param n Indice de la ligne temporelle à calculer.
 * @param valeurs Grille de la solution, dont la ligne n est remplie par la fonction.
 * @param option Put ou Call utilisé pour calculer les conditions aux bords.
 * @param T Temps terminal.
 * @param r Taux d'intérêt.
 * @param sigma Volatilité.
 * @param K Strike.
 * @param L Borne maximale du prix du sous-jacent.
 * @param N Nombre d'intervalles en prix.
 * @param pasTemps Pas de discrétisation en temps.
 * @param pasPrix Pas de discrétisation en prix.
 */
void calculerLigne(int n,std::vector<std::vector<double>>& valeurs,const Option& option,double T,double r,double sigma,double K,double L,int N,double pasTemps,double pasPrix) {
    double t = n * pasTemps;

    valeurs[n][0] = option.conditionGauche(t, T, r, K);
    valeurs[n][N] = option.conditionDroite(t, T, r, K, L);

    int nombrePointsInterieurs = N - 1;
    std::vector<double> sousDiag(nombrePointsInterieurs, 0.0);
    std::vector<double> diag(nombrePointsInterieurs, 0.0);
    std::vector<double> surDiag(nombrePointsInterieurs, 0.0);
    std::vector<double> second(nombrePointsInterieurs, 0.0);

    construireSysteme(n, N, r, sigma, pasTemps, pasPrix, valeurs,sousDiag, diag, surDiag, second);

    std::vector<double> solution = resoudreTridiagonal(sousDiag, diag, surDiag, second);

    for (int k = 0; k < nombrePointsInterieurs; k++) {
        valeurs[n][k + 1] = solution[k];
    }
}
}

SolveurComplet::SolveurComplet(double T,double r,double sigma,double K,double L,int M,int N) : T_(T),
    r_(r), sigma_(sigma), K_(K), L_(L), M_(M), N_(N) {
        if (T_ <= 0.0 || L_ <= 0.0 || M_ <= 0 || N_ < 2) {//N>1 pour ne pas appeler tridiagonal avec des vecteurs vides
            throw std::invalid_argument("Les parametres de la grille doivent etre positifs et N plus grand strictement que 1");
        }
    }

std::vector<double> SolveurComplet::resoudre(const Option& option) const {
    double pasTemps = T_ / M_;
    double pasPrix = L_ / N_;

    // valeurs[n][j] représente C(t_n, S_j)
    // n = 0 correspond à t = 0 ; n = M_ correspond à t = T
    std::vector<std::vector<double>> valeurs(M_ + 1,std::vector<double>(N_ + 1, 0.0));

    
    initialiserValeursTerminales(valeurs, option, T_, r_, K_, L_, pasPrix, M_, N_);

    //On commence par M_ puisqu'on connait que la valeur terminale
    for (int n = M_ - 1; n >= 0; n--) {
        calculerLigne(n, valeurs, option, T_, r_, sigma_, K_, L_,N_, pasTemps, pasPrix);
    }

    return valeurs[0];
}
