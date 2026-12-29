#include "sdl.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

namespace {//utilisation d'un namespace une fois de plus pour que les fonctions ne soient utilisable seulement dans sdl.cpp

constexpr int LARGEUR = 620;
constexpr int HAUTEUR = 420;
constexpr int MARGE_GAUCHE = 70;
constexpr int MARGE_DROITE = 30;
constexpr int MARGE_HAUT = 30;
constexpr int MARGE_BAS = 50;
constexpr int TAILLE_CARACTERE = SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
constexpr int TAILLE_TRAIT = 5;
constexpr int EPAISSEUR = 2;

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
 * @param epaisseur Nombre impair de pixels, obtenu en décalant la courbe verticalement.
 */
void tracerCourbe(SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& valeurs,double minY,double maxY,SDL_Color couleur,int epaisseur) {
    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);

    for (int decalage = -(epaisseur / 2); decalage <= epaisseur / 2; decalage++) {
        for (std::size_t i = 1; i < prix.size(); i++) {
            SDL_RenderLine(renderer,convertirX(prix[i - 1], prix.front(), prix.back()),convertirY(valeurs[i - 1], minY, maxY) + decalage,convertirX(prix[i], prix.front(), prix.back()),convertirY(valeurs[i], minY, maxY) + decalage);
        }
    }
}

/**
 * @brief Choisit un écart simple (1, 2 ou 5 fois une puissance de 10) entre deux graduations.
 * @return Le plus petit écart qui donne au plus 10 intervalles.
 */
double calculerPas(double mini, double maxi) {
    double pasMinimal = (maxi - mini) / 10.0;
    double puissance = std::pow(10.0, std::floor(std::log10(pasMinimal)));

    for (double facteur : {1.0, 2.0, 5.0}) {
        if (facteur * puissance >= pasMinimal) {
            return facteur * puissance;
        }
    }

    return 10.0 * puissance;
}

/**
 * @brief Calcule les valeurs à graduer, multiples du pas compris entre mini et maxi.
 */
std::vector<double> calculerGraduations(double mini, double maxi) {
    double pas = calculerPas(mini, maxi);
    // La tolérance évite de perdre une graduation à cause des arrondis.
    int premier = int(std::ceil(mini / pas - 0.001));
    int dernier = int(std::floor(maxi / pas + 0.001));
    std::vector<double> graduations;

    for (int i = premier; i <= dernier; i++) {
        graduations.push_back(i * pas);
    }

    return graduations;
}

/**
 * @brief Écrit une valeur avec le nombre de décimales adapté au pas.
 */
std::string formaterValeur(double valeur, double pas) {
    int decimales = std::max(0, -int(std::floor(std::log10(pas))));
    std::ostringstream texte;
    texte << std::fixed << std::setprecision(decimales) << valeur;
    return texte.str();
}

/**
 * @brief Trace un trait épais, qui reste visible quand la fenêtre est réduite.
 */
void tracerTrait(SDL_Renderer* renderer, float x, float y, float largeur, float hauteur) {
    SDL_FRect trait{x, y, largeur, hauteur};
    SDL_RenderFillRect(renderer, &trait);
}

/**
 * @brief Trace les graduations de l'axe horizontal et le nom de l'axe.
 */
void graduerAxeX(SDL_Renderer* renderer, double minX, double maxX) {
    float yAxe = float(HAUTEUR - MARGE_BAS);
    double pas = calculerPas(minX, maxX);

    for (double valeur : calculerGraduations(minX, maxX)) {
        float x = convertirX(valeur, minX, maxX);
        std::string texte = formaterValeur(valeur, pas);
        float largeurTexte = float(texte.size() * TAILLE_CARACTERE);

        tracerTrait(renderer, x - 1, yAxe, EPAISSEUR, TAILLE_TRAIT + 1);
        SDL_RenderDebugText(renderer, x - largeurTexte / 2, yAxe + 10, texte.c_str());
    }

    // SDL_RenderDebugText n'affiche que les caractères ASCII, donc pas d'accent.
    std::string nom = "Prix de l'action";
    float largeurNom = float(nom.size() * TAILLE_CARACTERE);
    float milieu = (MARGE_GAUCHE + LARGEUR - MARGE_DROITE) / 2.0f;
    SDL_RenderDebugText(renderer, milieu - largeurNom / 2, yAxe + 30, nom.c_str());
}

/**
 * @brief Trace les graduations de l'axe vertical et le nom de l'axe.
 */
void graduerAxeY(SDL_Renderer* renderer, double minY, double maxY, const std::string& nom) {
    float xAxe = float(MARGE_GAUCHE);
    double pas = calculerPas(minY, maxY);

    for (double valeur : calculerGraduations(minY, maxY)) {
        float y = convertirY(valeur, minY, maxY);
        std::string texte = formaterValeur(valeur, pas);
        float largeurTexte = float(texte.size() * TAILLE_CARACTERE);

        tracerTrait(renderer, xAxe - TAILLE_TRAIT, y, TAILLE_TRAIT, EPAISSEUR);
        SDL_RenderDebugText(renderer, xAxe - 10 - largeurTexte, y - TAILLE_CARACTERE / 2, texte.c_str());
    }

    SDL_RenderDebugText(renderer, 10, 10, nom.c_str());
}

/**
 * @brief Trace les axes du graphique avec leurs graduations.
 */
void tracerAxes(SDL_Renderer* renderer,const std::vector<double>& prix,double minY,double maxY,const std::string& nomY) {
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);

    tracerTrait(renderer, MARGE_GAUCHE - 1, MARGE_HAUT, EPAISSEUR, HAUTEUR - MARGE_HAUT - MARGE_BAS);

    tracerTrait(renderer, MARGE_GAUCHE, HAUTEUR - MARGE_BAS, LARGEUR - MARGE_GAUCHE - MARGE_DROITE, EPAISSEUR);

    graduerAxeX(renderer, prix.front(), prix.back());
    graduerAxeY(renderer, minY, maxY, nomY);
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

    // Le dessin garde ses coordonnées même si la fenêtre est réduite.
    SDL_SetRenderLogicalPresentation(renderer, LARGEUR, HAUTEUR, SDL_LOGICAL_PRESENTATION_LETTERBOX);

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
 * @brief Place les deux fenêtres côte à côte, en les réduisant si l'écran est trop petit.
 */
void placerFenetres(SDL_Window* fenetreGauche,SDL_Window* fenetreDroite) {
    SDL_Rect ecran;
    if (!SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &ecran)) {
        return;
    }

    // Les bords restent à 0 si le système ne les donne pas.
    int haut = 0, gauche = 0, bas = 0, droite = 0;
    SDL_GetWindowBordersSize(fenetreGauche, &haut, &gauche, &bas, &droite);

    int largeurMax = ecran.w / 2 - gauche - droite;
    int hauteurMax = ecran.h - haut - bas;
    double echelle = std::min({1.0, double(largeurMax) / LARGEUR, double(hauteurMax) / HAUTEUR});
    int largeur = int(LARGEUR * echelle);
    int hauteur = int(HAUTEUR * echelle);

    int milieu = ecran.x + ecran.w / 2;
    int y = ecran.y + haut + (hauteurMax - hauteur) / 2;

    SDL_SetWindowSize(fenetreGauche, largeur, hauteur);
    SDL_SetWindowSize(fenetreDroite, largeur, hauteur);
    SDL_SetWindowPosition(fenetreGauche, milieu - droite - largeur, y);
    SDL_SetWindowPosition(fenetreDroite, milieu + gauche, y);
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

    if (!creerFenetreEtRenderer(
            titreErreur.c_str(), fenetreErreur, rendererErreur)) {
        return false;
    }

    placerFenetres(fenetreCourbes, fenetreErreur);
    return true;
}

/**
 * @brief Dessine les axes et les deux courbes de prix.
 */
void dessinerComparaison( SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& complet,const std::vector<double>& reduit,double minY,double maxY) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    tracerAxes(renderer, prix, minY, maxY, "Prix de l'option");

    // La courbe rouge est plus épaisse pour rester visible sous la bleue.
    tracerCourbe(
        renderer, prix, complet, minY, maxY,
        SDL_Color{220, 40, 40, 255}, 7
    );

    tracerCourbe(
        renderer, prix, reduit, minY, maxY,
        SDL_Color{40, 80, 220, 255}, 1
    );

    SDL_RenderPresent(renderer);
}

/**
 * @brief Dessine la courbe de l'erreur absolue.
 */
void dessinerErreur(SDL_Renderer* renderer,const std::vector<double>& prix,const std::vector<double>& erreur,double maxErreur) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    tracerAxes(renderer, prix, 0.0, maxErreur, "Erreur absolue");
    tracerCourbe(
        renderer, prix, erreur, 0.0, maxErreur,
        SDL_Color{30, 150, 60, 255}, 1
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
 * @brief Attend que l'utilisateur ferme les deux fenêtres ou quitte le programme.
 */
void attendreFermeture(SDL_Window* fenetreCourbes,SDL_Window* fenetreErreur,SDL_Renderer* rendererCourbes,SDL_Renderer* rendererErreur,const std::vector<double>& prix,const std::vector<double>& complet,const std::vector<double>& reduit) {
    bool courbesOuverte = true;
    bool erreurOuverte = true;

    while (courbesOuverte || erreurOuverte) {
        SDL_Event evenement;

        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                courbesOuverte = false;
                erreurOuverte = false;
            } else if (evenement.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                // La fenêtre est cachée tout de suite, puis détruite à la fin.
                SDL_Window* fenetre = SDL_GetWindowFromEvent(&evenement);
                SDL_HideWindow(fenetre);

                if (fenetre == fenetreCourbes) {
                    courbesOuverte = false;
                } else if (fenetre == fenetreErreur) {
                    erreurOuverte = false;
                }
            } else if (evenement.type == SDL_EVENT_WINDOW_EXPOSED) {
                // Le système demande de redessiner le contenu.
                dessinerGraphiques(
                    rendererCourbes, rendererErreur, prix, complet, reduit
                );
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

    attendreFermeture(
        fenetreCourbes, fenetreErreur, rendererCourbes, rendererErreur,
        prix, complet, reduit
    );

    detruireFenetreEtRenderer(fenetreCourbes, rendererCourbes);
    detruireFenetreEtRenderer(fenetreErreur, rendererErreur);
    SDL_Quit();
}