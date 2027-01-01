#include "solveur_reduit.h"

#include <algorithm> // permet d'utiliser min et copy.
#include <cmath> // permet d'utiliser les fonctions log et exp.

#include "tridiagonal.h"

// Changement de variables, avec a = r - sigma^2/2 et mu = sigma^2/2 : tau = T - t,   x = ln(s) + a*tau,   C(t,s) = exp(-r*tau) * u(tau,x).
// L'EDP complète devient l'équation de la chaleur : du/dtau = mu * d2u/dx2.

SolveurReduit::SolveurReduit(double T,double r,double sigma,double K,double L,int M,int N) : T_(T),r_(r),sigma_(sigma),K_(K),L_(L),M_(M),N_(N),a_(r - sigma * sigma / 2.0),xMin_(std::log(0.01)),xMax_(std::log(L) + a_ * T),pasX_((xMax_ - xMin_) / N) {}

std::vector<double> SolveurReduit::resoudre(const Option& option) const {
    double pasTau = T_ / M_;

    // Condition initiale : à tau = 0 (donc t = T), u est le payoff et s = exp(x).
    std::vector<double> u(N_ + 1, 0.0);
    for (int j = 0; j <= N_; j++) {
        double x = xMin_ + j * pasX_;
        u[j] = option.payoff(std::exp(x), K_);
    }

    // On avance de tau = 0 (date T) jusqu'à tau = T (aujourd'hui).
    for (int n = 1; n <= M_; n++) {
        avancer(u, n * pasTau, option);
    }

    return revenirAuxPrix(u, option);
}

void SolveurReduit::avancer(std::vector<double>& u,double tau,const Option& option) const {
    double pasTau = T_ / M_;
    double mu = sigma_ * sigma_ / 2.0;
    double lambda = mu * pasTau / (pasX_ * pasX_);

    // Bords : u = exp(r*tau) * C. Les conditions de Option attendent t = T - tau.
    // Au bord droit, x est fixe mais le prix s = exp(xMax - a*tau) dépend de tau.
    double t = T_ - tau;
    double sDroite = std::exp(xMax_ - a_ * tau);
    u[0] = std::exp(r_ * tau) * option.conditionGauche(t, T_, r_, K_);
    u[N_] = std::exp(r_ * tau) * option.conditionDroite(t, T_, r_, K_, sDroite);

    // Ligne du point intérieur j :
    // -lambda*u_{j-1} + (1 + 2*lambda)*u_j - lambda*u_{j+1} = ancien u_j.
    std::vector<double> sousDiag(N_ - 1, -lambda);
    std::vector<double> diag(N_ - 1, 1.0 + 2.0 * lambda);
    std::vector<double> surDiag(N_ - 1, -lambda);

    // Second membre : les anciennes valeurs aux points intérieurs 1, ..., N-1.
    std::vector<double> second(u.begin() + 1, u.end() - 1);

    // Les bords sont connus : leurs termes passent dans le second membre.
    second[0] += lambda * u[0];
    second[N_ - 2] += lambda * u[N_];

    std::vector<double> interieur = resoudreTridiagonal(sousDiag, diag, surDiag, second);
    std::copy(interieur.begin(), interieur.end(), u.begin() + 1); // +1 pour ne pas écraser le bord gauche u[0].
}

std::vector<double> SolveurReduit::revenirAuxPrix(const std::vector<double>& u,const Option& option) const {
    double pasPrix = L_ / N_;
    std::vector<double> prixOption(N_ + 1, 0.0);

    // ln(0) n'existe pas : en S = 0, on utilise la condition au bord à t = 0.
    prixOption[0] = option.conditionGauche(0.0, T_, r_, K_);

    for (int j = 1; j <= N_; j++) {
        // Position du prix S_j sur la grille en x, à tau = T.
        double x = std::log(j * pasPrix) + a_ * T_;
        double position = (x - xMin_) / pasX_;

        // x est entre les points i et i+1. Pour S = L, x est le dernier point de la grille : on se limite à i = N-1 pour que i+1 existe.
        int i = std::min(static_cast<int>(position), N_ - 1); // static_cast<int> convertit le nombre en entier en supprimant les décimales.
        double poids = position - i;

        double valeur = (1.0 - poids) * u[i] + poids * u[i + 1]; // Moyenne pondérée des valeurs aux points i et i+1 : plus x est proche d'un point, plus ce point compte.
        prixOption[j] = std::exp(-r_ * T_) * valeur; // On revient en euros d'aujourd'hui : C = exp(-r*T) * u.
    }

    return prixOption;
}
