#include "sdl.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include <SDL3/SDL.h>

namespace {//utilisation d'un namespace une fois de plus pour que les fonctions ne soient utilisable seulement dans sdl.cpp

constexpr int LARGEUR = 800;
constexpr int HAUTEUR = 500;
constexpr int MARGE_GAUCHE = 60;
constexpr int MARGE_DROITE = 30;
constexpr int MARGE_HAUT = 30;
constexpr int MARGE_BAS = 50;

/**
 * @brief Convertit un prix en coordonnée horizontale de la fenêtre.
 */
float convertirX(double x, double minX, double maxX) {
    double largeurUtile = LARGEUR - MARGE_GAUCHE - MARGE_DROITE;
    return MARGE_GAUCHE + float((x - minX) / (maxX - minX) * largeurUtile);
}

/**
 * @brief Convertit une valeur en coordonnée verticale de la fenêtre.
 */
float convertirY(double y, double minY, double maxY) {
    double hauteurUtile = HAUTEUR - MARGE_HAUT - MARGE_BAS;
    return HAUTEUR - MARGE_BAS - float((y - minY) / (maxY - minY) * hauteurUtile);
}

/**
 * @brief Trace une courbe en reliant ses points successifs.
 */
void tracerCourbe(SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& valeurs,double minY,double maxY,SDL_Color couleur) {
    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);

    for (std::size_t i = 1; i < prix.size(); i++) {
        SDL_RenderLine(renderer,convertirX(prix[i - 1], prix.front(), prix.back()),convertirY(valeurs[i - 1], minY, maxY),convertirX(prix[i], prix.front(), prix.back()),convertirY(valeurs[i], minY, maxY));
    }
}

/**
 * @brief Trace les axes du graphique.
 */
void tracerAxes(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);

    SDL_RenderLine(renderer,float(MARGE_GAUCHE),float(MARGE_HAUT),float(MARGE_GAUCHE),float(HAUTEUR - MARGE_BAS));

    SDL_RenderLine(renderer,float(MARGE_GAUCHE),float(HAUTEUR - MARGE_BAS),float(LARGEUR - MARGE_DROITE),float(HAUTEUR - MARGE_BAS));
}

/**
 * @brief Calcule l'erreur absolue entre les deux résultats.
 */
std::vector<double> calculerErreur(const std::vector<double>& complet,const std::vector<double>& reduit) {
    std::vector<double> erreur(complet.size(), 0.0);

    for (std::size_t i = 0; i < complet.size(); i++) {
        erreur[i] = std::abs(complet[i] - reduit[i]);
    }

    return erreur;
}

/**
 * @brief Trouve les bornes verticales nécessaires aux deux courbes.
 */
void trouverBornesCourbes(const std::vector<double>& complet,const std::vector<double>& reduit,double& minY,double& maxY) {
    double minComplet = *std::min_element(complet.begin(), complet.end());
    double minReduit = *std::min_element(reduit.begin(), reduit.end());
    double maxComplet = *std::max_element(complet.begin(), complet.end());
    double maxReduit = *std::max_element(reduit.begin(), reduit.end());

    minY = std::min(minComplet, minReduit);
    maxY = std::max(maxComplet, maxReduit);

    if (minY == maxY) {
        minY -= 1.0;
        maxY += 1.0;
    }
}

/**
 * @brief Crée une fenêtre SDL et son renderer.
 */
bool creerFenetreEtRenderer(const char* titre,SDL_Window*& fenetre,SDL_Renderer*& renderer) {
    fenetre = SDL_CreateWindow(titre, LARGEUR, HAUTEUR, 0);

    if (fenetre == nullptr) {
        std::cerr << "Erreur de création de fenêtre : "
                  << SDL_GetError() << '\n';
        return false;
    }

    renderer = SDL_CreateRenderer(fenetre, nullptr);

    if (renderer == nullptr) {
        std::cerr << "Erreur de création du renderer : "
                  << SDL_GetError() << '\n';
        SDL_DestroyWindow(fenetre);
        fenetre = nullptr;
        return false;
    }

    return true;
}

/**
 * @brief Détruit une fenêtre et son renderer s'ils existent.
 */
void detruireFenetreEtRenderer(SDL_Window* fenetre,SDL_Renderer* renderer) {
    if (renderer != nullptr) {
        SDL_DestroyRenderer(renderer);
    }

    if (fenetre != nullptr) {
        SDL_DestroyWindow(fenetre);
    }
}

/**
 * @brief Crée les deux fenêtres utilisées pour une option.
 */
bool creerDeuxFenetre(const std::string& titre,SDL_Window*& fenetreCourbes,SDL_Renderer*& rendererCourbes,SDL_Window*& fenetreErreur,SDL_Renderer*& rendererErreur) {
    std::string titreCourbes =
        titre + " : complet (rouge), réduit (bleu)";
    std::string titreErreur = titre + " : erreur absolue";

    if (!creerFenetreEtRenderer(
            titreCourbes.c_str(), fenetreCourbes, rendererCourbes)) {
        return false;
    }

    return creerFenetreEtRenderer(
        titreErreur.c_str(), fenetreErreur, rendererErreur
    );
}

/**
 * @brief Dessine les axes et les deux courbes de prix.
 */
void dessinerComparaison( SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& complet,const std::vector<double>& reduit,double minY,double maxY) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    tracerAxes(renderer);

    tracerCourbe(
        renderer, prix, complet, minY, maxY,
        SDL_Color{220, 40, 40, 255}
    );

    tracerCourbe(
        renderer, prix, reduit, minY, maxY,
        SDL_Color{40, 80, 220, 255}
    );

    SDL_RenderPresent(renderer);
}

/**
 * @brief Dessine la courbe de l'erreur absolue.
 */
void dessinerErreur(SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& erreur,double maxErreur) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    tracerAxes(renderer);
    tracerCourbe(
        renderer, prix, erreur, 0.0, maxErreur,
        SDL_Color{30, 150, 60, 255}
    );
    SDL_RenderPresent(renderer);
}

/**
 * @brief Calcule les erreurs et dessine les deux graphiques.
 */
void dessinerGraphiques(SDL_Renderer* rendererCourbes,SDL_Renderer* rendererErreur,const std::vector<double>& prix,const std::vector<double>& complet,const std::vector<double>& reduit) {
    std::vector<double> erreur = calculerErreur(complet, reduit);
    double minY = 0.0;
    double maxY = 0.0;
    trouverBornesCourbes(complet, reduit, minY, maxY);

    double maxErreur = *std::max_element(erreur.begin(), erreur.end());
    if (maxErreur == 0.0) {
        maxErreur = 1.0;
    }

    dessinerComparaison(
        rendererCourbes, prix, complet, reduit, minY, maxY
    );
    dessinerErreur(rendererErreur, prix, erreur, maxErreur);
}

/**
 * @brief Attend que l'utilisateur demande à fermer les fenêtres.
 */
void attendreFermeture() {
    bool continuer = true;

    while (continuer) {
        SDL_Event evenement;

        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT
                || evenement.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                continuer = false;
            }
        }

        SDL_Delay(10);
    }
}
}

void Sdl::afficherOption(const std::vector<double>& prix,const std::vector<double>& complet,const std::vector<double>& reduit,const std::string& titre) const {
    if (prix.size() < 2
        || prix.size() != complet.size()
        || prix.size() != reduit.size()) {
        std::cerr << "Les vecteurs d'affichage ont des tailles incompatibles.\n";
        return;
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Erreur d'initialisation SDL : "
                  << SDL_GetError() << '\n';
        return;
    }

    SDL_Window* fenetreCourbes = nullptr;
    SDL_Window* fenetreErreur = nullptr;
    SDL_Renderer* rendererCourbes = nullptr;
    SDL_Renderer* rendererErreur = nullptr;

    bool fenetresCreees = creerDeuxFenetre(
        titre, fenetreCourbes, rendererCourbes,
        fenetreErreur, rendererErreur
    );

    if (!fenetresCreees) {
        detruireFenetreEtRenderer(fenetreCourbes, rendererCourbes);
        detruireFenetreEtRenderer(fenetreErreur, rendererErreur);
        SDL_Quit();
        return;
    }

    dessinerGraphiques(
        rendererCourbes, rendererErreur, prix, complet, reduit
    );

    attendreFermeture();

    detruireFenetreEtRenderer(fenetreCourbes, rendererCourbes);
    detruireFenetreEtRenderer(fenetreErreur, rendererErreur);
    SDL_Quit();
}