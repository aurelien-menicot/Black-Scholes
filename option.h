#ifndef OPTION_H
#define OPTION_H

/**
 * @brief Classe abstraite représentant une option européenne.
 */
class Option {
public:
    /**
     * @brief Calcule le payoff à la date terminale.
     * @param S Prix du sous-jacent.
     * @param K Strike.
     * @return Valeur du payoff.
     */
    virtual double payoff(double S, double K) const = 0;

    /**
     * @brief Calcule la condition au bord S = 0.
     * @param t Temps physique, compris entre 0 et T.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param K Strike.
     * @return Valeur de l'option au bord gauche.
     */
    virtual double conditionGauche(double t, double T, double r, double K) const = 0;

    /**
     * @brief Calcule la condition au bord S = L.
     * @param t Temps physique, compris entre 0 et T.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param K Strike.
     * @param L Borne maximale du prix du sous-jacent.
     * @return Valeur de l'option au bord droit.
     */
    virtual double conditionDroite(double t, double T, double r, double K, double L) const = 0;

    /// Destructeur virtuel nécessaire pour une classe de base utilisée par héritage.
    virtual ~Option() = default;
};

#endif
