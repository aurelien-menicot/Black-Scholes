#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "call.h"
#include "put.h"
#include "sdl.h"
#include "solveur_complet.h"
#include "solveur_reduit.h"
#include "tridiagonal.h"

const double T = 1.0;
const double R = 0.1;
const double SIGMA = 0.1;
const double K = 100.0;
const double L = 300.0;
const int M = 1000;
const int N = 1000;

/**
 * @brief Compare une valeur obtenue à une valeur attendue.
 * @param nom Description du test.
 * @param obtenu Valeur renvoyée par le programme.
 * @param attendu Valeur de référence.
 * @param tolerance Écart maximal accepté.
 * @return true si le test réussit, false sinon.
 */
bool verifier(const std::string& nom,double obtenu,double attendu,double tolerance = 1e-6) {
    bool correct =std::isfinite(obtenu) && std::abs(obtenu - attendu) <= tolerance;
    std::cout << (correct ? "OK " : "KO ")<< nom << " : obtenu " << obtenu << ", attendu " << attendu << '\n';
    return correct;
}

/**
 * @brief Vérifie qu'une action lève une exception invalid_argument.
 * @param nom Description du test.
 * @param action Fonction appelée pendant le test.
 * @return true si l'exception attendue est levée.
 */
template <typename Fonction>
bool verifierException(const std::string& nom,Fonction action) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        std::cout << "OK " << nom << " : exception attendue levée\n";
        return true;
    } catch (...) {
        std::cout << "KO " << nom << " : autre exception levée\n";
        return false;
    }

    std::cout << "KO " << nom << " : aucune exception levée\n";
    return false;
}

/**
 * @brief Teste les payoffs et les conditions aux bords des options.
 * @return true si tous les tests réussissent.
 */
bool testerOptions() {
    bool succes = true;
    Put put;
    Call call;

    succes = verifier("payoff put, S=80", put.payoff(80.0, K), 20.0) && succes;
    succes = verifier("payoff put, S=100", put.payoff(100.0, K), 0.0) && succes;
    succes = verifier("payoff put, S=120", put.payoff(120.0, K), 0.0) && succes;

    succes = verifier("payoff call, S=80", call.payoff(80.0, K), 0.0) && succes;
    succes = verifier("payoff call, S=100", call.payoff(100.0, K), 0.0) && succes;
    succes = verifier("payoff call, S=120", call.payoff(120.0, K), 20.0) && succes;

    succes = verifier("bord gauche put, t=0",put.conditionGauche(0.0, T, R, K),90.483742) && succes;

    succes = verifier("bord gauche put, t=T",put.conditionGauche(T, T, R, K),100.0) && succes;

    succes = verifier("bord droit put, t=0",put.conditionDroite(0.0, T, R, K, L),0.0) && succes;

    succes = verifier("bord droit put, t=T",put.conditionDroite(T, T, R, K, L),0.0) && succes;

    succes = verifier("bord gauche call, t=0",call.conditionGauche(0.0, T, R, K),0.0) && succes;

    succes = verifier("bord gauche call, t=T",call.conditionGauche(T, T, R, K),0.0) && succes;

    succes = verifier("bord droit call, t=0",call.conditionDroite(0.0, T, R, K, L),209.516258) && succes;

    succes = verifier("bord droit call, t=T",call.conditionDroite(T, T, R, K, L),200.0) && succes;

    return succes;
}

/**
 * @brief Teste Thomas sur des systèmes à trois puis une inconnue.
 * @return true si tous les tests réussissent.
 */
bool testerTridiagonal() {
    bool succes = true;

    // Ce système a pour solution x=1, y=2, z=3
    std::vector<double> solution = resoudreTridiagonal(
        {0.0, 1.0, 1.0},
        {4.0, 4.0, 4.0},
        {2.0, 2.0, 0.0},
        {8.0, 15.0, 14.0}
    );

    succes = verifier("Thomas, x", solution[0], 1.0) && succes;
    succes = verifier("Thomas, y", solution[1], 2.0) && succes;
    succes = verifier("Thomas, z", solution[2], 3.0) && succes;

    // Les coefficients aux extrémités sont ignorés pour un système 1x1
    std::vector<double> solutionUneInconnue = resoudreTridiagonal(
        {99.0}, {2.0}, {99.0}, {6.0}
    );

    succes = verifier("Thomas, une inconnue",solutionUneInconnue[0],3.0) && succes;

    return succes;
}

/**
 * @brief Teste les exceptions documentées par Thomas et SolveurComplet.
 * @return true si toutes les exceptions attendues sont levées.
 */
bool testerExceptions() {
    bool succes = true;

    succes = verifierException("Thomas refuse des vecteurs vides", []() {resoudreTridiagonal({}, {}, {}, {});}) && succes;

    succes = verifierException("Thomas refuse des tailles différentes", []() {resoudreTridiagonal({0.0},{2.0, 3.0},{0.0},{1.0});}) && succes;

    succes = verifierException("SolveurComplet refuse N=1", []() {
        SolveurComplet solveur(T, R, SIGMA, K, L, M, 1);
        (void)solveur;
    }) && succes;

    succes = verifierException("SolveurComplet refuse M=0", []() {
        SolveurComplet solveur(T, R, SIGMA, K, L, 0, N);
        (void)solveur;
    }) && succes;

    return succes;
}

/**
 * @brief Teste la taille, les bords, les valeurs finies et la parité call-put.
 * @param nom Nom du solveur testé.
 * @param prix Grille des prix S_j.
 * @param put Valeurs du put renvoyées par le solveur.
 * @param call Valeurs du call renvoyées par le solveur.
 * @param toleranceParite Écart maximal accepté pour la parité.
 * @return true si tous les tests réussissent.
 */
bool testerSolveur(const std::string& nom,const std::vector<double>& prix,const std::vector<double>& put,const std::vector<double>& call,double toleranceParite) {
    if (prix.size() < 2
        || put.size() != prix.size()
        || call.size() != prix.size()) {
        std::cout << "KO " << nom
                  << " : tailles de vecteurs incompatibles\n";
        return false;
    }

    bool succes = true;

    succes = verifier(nom + ", taille put", double (put.size()), double (prix.size()),0.0) && succes;

    succes = verifier(nom + ", taille call", double (call.size()), double (prix.size()),0.0) && succes;

    succes = verifier(nom + ", put en S=0", put.front(), 90.483742) && succes;
    succes = verifier(nom + ", put en S=L", put.back(), 0.0) && succes;
    succes = verifier(nom + ", call en S=0", call.front(), 0.0) && succes;
    succes = verifier(nom + ", call en S=L", call.back(), 209.516258) && succes;

    double nombreValeursNonFinies = 0.0;
    double ecartMaxParite = 0.0;
    double strikeActualise = K * std::exp(-R * T);

    for (std::size_t j = 0; j < prix.size(); j++) {
        if (!std::isfinite(put[j]) || !std::isfinite(call[j])) {
            nombreValeursNonFinies += 1.0;
        }

        double ecart = call[j] - put[j] - (prix[j] - strikeActualise);
        ecartMaxParite = std::max(ecartMaxParite, std::abs(ecart));
    }

    succes = verifier(nom + ", nombre de valeurs non finies",nombreValeursNonFinies,0.0,0.0) && succes;

    succes = verifier(nom + ", écart maximal de parité",ecartMaxParite,0.0,toleranceParite) && succes;

    return succes;
}

/**
 * @brief Fonction de répartition de la loi normale centrée réduite.
 */
double repartitionNormale(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

/**
 * @brief Calcule le prix théorique d'un call Black-Scholes.
 */
double callTheorique(double S) {
    double racineT = std::sqrt(T);
    double d1 = (std::log(S / K) + (R + 0.5 * SIGMA * SIGMA) * T) / (SIGMA * racineT);
    double d2 = d1 - SIGMA * racineT;

    return S * repartitionNormale(d1) - K * std::exp(-R * T) * repartitionNormale(d2);
}

/**
 * @brief Calcule le prix théorique d'un put Black-Scholes.
 */
double putTheorique(double S) {
    double racineT = std::sqrt(T);
    double d1 = (std::log(S / K) + (R + 0.5 * SIGMA * SIGMA) * T) / (SIGMA * racineT);
    double d2 = d1 - SIGMA * racineT;

    return K * std::exp(-R * T) * repartitionNormale(-d2) - S * repartitionNormale(-d1);
}

/**
 * @brief Compare les solveurs à la formule analytique près du strike.
 * @return true si les quatre comparaisons respectent la tolérance.
 */
bool testerValeursTheoriques(
    const std::vector<double>& prix,
    const std::vector<double>& putComplet,
    const std::vector<double>& putReduit,
    const std::vector<double>& callComplet,
    const std::vector<double>& callReduit
) {
    double pasPrix = L / N;
    std::size_t indice = std::size_t (std::round(K / pasPrix));
    double S = prix[indice];
    double tolerance = 0.01;
    bool succes = true;

    succes = verifier( "complet, put comparé à Black-Scholes",putComplet[indice],putTheorique(S),tolerance) && succes;

    succes = verifier("complet, call comparé à Black-Scholes",callComplet[indice],callTheorique(S),tolerance) && succes;

    succes = verifier("réduit, put comparé à Black-Scholes",putReduit[indice],putTheorique(S),tolerance) && succes;

    succes = verifier("réduit, call comparé à Black-Scholes",callReduit[indice],callTheorique(S),tolerance) && succes;

    return succes;
}

/**
 * @brief Exécute les tests, calcule les options et lance l'affichage SDL.
 * @return 0 si tous les tests réussissent, 1 sinon.
 */
int main() {
    bool testsReussis = true;

    testsReussis = testerOptions() && testsReussis;
    testsReussis = testerTridiagonal() && testsReussis;
    testsReussis = testerExceptions() && testsReussis;

    SolveurComplet solveurComplet(T, R, SIGMA, K, L, M, N);
    SolveurReduit solveurReduit(T, R, SIGMA, K, L, M, N);

    Put put;
    Call call;

    std::vector<double> putComplet = solveurComplet.resoudre(put);
    std::vector<double> putReduit = solveurReduit.resoudre(put);
    std::vector<double> callComplet = solveurComplet.resoudre(call);
    std::vector<double> callReduit = solveurReduit.resoudre(call);

    std::vector<double> prix(N + 1, 0.0);
    double pasPrix = L / N;

    for (int j = 0; j <= N; j++) {
        prix[j] = j * pasPrix;
    }

    testsReussis = testerSolveur("complet", prix, putComplet, callComplet, 1e-6) && testsReussis;

    testsReussis = testerSolveur("réduit", prix, putReduit, callReduit, 0.01) && testsReussis;

    testsReussis = testerValeursTheoriques(prix, putComplet, putReduit, callComplet, callReduit) && testsReussis;

    if (!testsReussis) {
        std::cerr << "Au moins un test a échoué\n";
        return 1;
    }

    std::cout << "Tous les tests numériques ont réussi\n";

    // Vérification visuelle de SDL pour le put et le call
    Sdl affichage;
    affichage.afficherOption(prix, putComplet, putReduit, "Put");
    affichage.afficherOption(prix, callComplet, callReduit, "Call");

    return 0;
}