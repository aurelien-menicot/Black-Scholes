#include <iostream>
#include <vector>

#include "call.h"
#include "put.h"
#include "sdl.h"
#include "solveur_complet.h"
#include "solveur_reduit.h"

/**
 * @brief Calcule et affiche les prix du put et du call avec les deux méthodes.
 * @return 0 si le programme se termine normalement.
 */
int main() {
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

    Sdl affichage;
    affichage.afficherOption(
        prix, putComplet, putReduit, "Put"
    );

    affichage.afficherOption(
        prix, callComplet, callReduit, "Call"
    );

    return 0;
}