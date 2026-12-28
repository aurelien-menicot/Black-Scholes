#include "Sdl.h"

#include <iostream>

#include <SDL3/SDL.h>

//Le point important pour vous répartir le travail est l’interface afficherOption : elle reçoit les grilles et les deux résultats, sans dépendre de la manière dont les solveurs ont été écrits.

void Sdl::afficherOption(
    const std::vector<double>& prix,
    const std::vector<double>& complet,
    const std::vector<double>& reduit,
    const std::string& titre
) const {
    /*
     * TODO : vérifier que les trois vecteurs ont la même taille.
     *
     * TODO : initialiser SDL, créer deux fenêtres :
     * - une fenêtre avec les courbes complet et réduit ;
     * - une fenêtre avec l'erreur |complet[j] - reduit[j]|.
     *
     * TODO : convertir les valeurs mathématiques en coordonnées écran.
     * L'indice j est un point de données, pas une coordonnée en pixels.
     *
     * TODO : garder les fenêtres ouvertes avec une boucle d'événements SDL.
     * Prévoir une sortie lorsque l'utilisateur ferme les fenêtres.
     *
     * TODO : détruire les ressources SDL et appeler SDL_Quit à la fin.
     */

    std::cout << "Affichage SDL à compléter pour : " << titre << '\n';

    (void)prix;
    (void)complet;
    (void)reduit;
}
