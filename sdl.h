#ifndef SDL_AFFICHAGE_H
#define SDL_AFFICHAGE_H

#include <string>
#include <vector>

/**
 * @brief Affiche les résultats des deux méthodes avec SDL3.
 */
class Sdl {
public:
    /**
     * @brief Affiche les deux courbes et leur erreur pour une option.
     * @param prix Grille des prix S_j.
     * @param complet Résultats de l'EDP complète.
     * @param reduit Résultats de l'EDP réduite.
     * @param titre Texte permettant d'identifier le put ou le call.
     */
    void afficherOption(
        const std::vector<double>& prix,
        const std::vector<double>& complet,
        const std::vector<double>& reduit,
        const std::string& titre
    ) const;
};

#endif
