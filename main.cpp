#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "call.h"
#include "put.h"
#include "sdl.h"
#include "solveur_complet.h"
#include "solveur_reduit.h"
#include "tridiagonal.h"

/**
 * @brief Compare une valeur obtenue à la valeur attendue et affiche OK ou ÉCHEC.
 * @param nom Description du test.
 * @param obtenu Valeur renvoyée par le programme.
 * @param attendu Valeur calculée à la main.
 * @param tolerance Écart maximal accepté entre les deux valeurs.
 */
void verifier(const std::string& nom, double obtenu, double attendu, double tolerance = 1e-6) {
    bool correct = std::abs(obtenu - attendu) <= tolerance;
    std::cout << (correct ? "OK    " : "ÉCHEC ") << nom << " : obtenu " << obtenu
              << ", attendu " << attendu << std::endl;
}

/**
 * @brief Teste les payoffs et les conditions aux bords, avec T=1, r=0.1, K=100, L=300.
 */
void testerOptions() {
    Put put;
    Call call;

    verifier("payoff put, S=80", put.payoff(80.0, 100.0), 20.0);
    verifier("payoff put, S=100", put.payoff(100.0, 100.0), 0.0);
    verifier("payoff put, S=120", put.payoff(120.0, 100.0), 0.0);
    verifier("payoff call, S=80", call.payoff(80.0, 100.0), 0.0);
    verifier("payoff call, S=100", call.payoff(100.0, 100.0), 0.0);
    verifier("payoff call, S=120", call.payoff(120.0, 100.0), 20.0);

    // En t = 0, le strike actualisé vaut 100 * exp(-0.1) = 90.483742.
    verifier("bord gauche put, t=0", put.conditionGauche(0.0, 1.0, 0.1, 100.0), 90.483742);
    verifier("bord gauche put, t=T", put.conditionGauche(1.0, 1.0, 0.1, 100.0), 100.0);
    verifier("bord droit put, t=0", put.conditionDroite(0.0, 1.0, 0.1, 100.0, 300.0), 0.0);
    verifier("bord droit put, t=T", put.conditionDroite(1.0, 1.0, 0.1, 100.0, 300.0), 0.0);
    verifier("bord gauche call, t=0", call.conditionGauche(0.0, 1.0, 0.1, 100.0), 0.0);
    verifier("bord gauche call, t=T", call.conditionGauche(1.0, 1.0, 0.1, 100.0), 0.0);
    verifier("bord droit call, t=0", call.conditionDroite(0.0, 1.0, 0.1, 100.0, 300.0), 209.516258);
    verifier("bord droit call, t=T", call.conditionDroite(1.0, 1.0, 0.1, 100.0, 300.0), 200.0);
}

/**
 * @brief Teste resoudreTridiagonal sur un système dont la solution est (1, 2, 3).
 */
void testerTridiagonal() {
    // 4x + 2y = 8,   x + 4y + 2z = 15,   y + 4z = 14.
    std::vector<double> x = resoudreTridiagonal(
        {0.0, 1.0, 1.0}, {4.0, 4.0, 4.0}, {2.0, 2.0, 0.0}, {8.0, 15.0, 14.0}
    );
    verifier("tridiagonal, x", x[0], 1.0);
    verifier("tridiagonal, y", x[1], 2.0);
    verifier("tridiagonal, z", x[2], 3.0);
}

/**
 * @brief Teste les résultats d'un solveur : taille, bords et parité call-put.
 * @param nom Nom du solveur.
 * @param prix Grille des prix S_j.
 * @param put Prix du put calculés par le solveur.
 * @param call Prix du call calculés par le solveur.
 * @param tolerance Écart maximal accepté pour la parité.
 */
void testerSolveur(const std::string& nom, const std::vector<double>& prix, const std::vector<double>& put, const std::vector<double>& call, double tolerance) {
    verifier(nom + ", taille put", put.size(), 1001);
    verifier(nom + ", taille call", call.size(), 1001);
    verifier(nom + ", put en S=0", put.front(), 90.483742);
    verifier(nom + ", put en S=L", put.back(), 0.0);
    verifier(nom + ", call en S=0", call.front(), 0.0);
    verifier(nom + ", call en S=L", call.back(), 209.516258);

    // Parité : Call - Put = S - K * exp(-r*T). On garde le plus grand écart de la grille.
    double ecartMax = 0.0;
    for (std::size_t j = 0; j < prix.size(); j++) {
        double ecart = call[j] - put[j] - (prix[j] - 90.483742);
        ecartMax = std::max(ecartMax, std::abs(ecart));
    }
    verifier(nom + ", écart max de parité", ecartMax, 0.0, tolerance);
}

/**
 * @brief Calcule et affiche les prix du put et du call avec les deux méthodes.
 * @return 0 si le programme se termine normalement.
 */
int main() {
    testerOptions();
    testerTridiagonal();

    // Paramètres donnés dans le sujet.
    double T = 1.0;
    double r = 0.1;
    double sigma = 0.1;
    double K = 100.0;
    double L = 300.0;
    int M = 1000;
    int N = 1000;

    SolveurComplet solveurComplet(T, r, sigma, K, L, M, N);
    SolveurReduit solveurReduit(T, r, sigma, K, L, M, N);

    Put put;
    Call call;

    std::vector<double> putComplet = solveurComplet.resoudre(put);
    std::vector<double> putReduit = solveurReduit.resoudre(put);

    std::vector<double> callComplet = solveurComplet.resoudre(call);
    std::vector<double> callReduit = solveurReduit.resoudre(call);

    // Construction de la grille en prix pour l'affichage.
    std::vector<double> prix(N + 1, 0.0);
    double pasPrix = L / N;

    for (int j = 0; j <= N; j++) {
        prix[j] = j * pasPrix;
    }

    // L'interpolation de la méthode réduite donne une parité moins précise.
    testerSolveur("complet", prix, putComplet, callComplet, 1e-6);
    testerSolveur("réduit", prix, putReduit, callReduit, 0.01);

    Sdl affichage;
    affichage.afficherOption(
        prix, putComplet, putReduit, "Put"
    );

    affichage.afficherOption(
        prix, callComplet, callReduit, "Call"
    );

    return 0;
}