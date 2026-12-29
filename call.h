#ifndef CALL_H
#define CALL_H

#include "option.h"

/**
 * @brief Représente une option européenne d'achat.
 */
class Call : public Option {
public:
    /**
     * @brief Calcule le payoff du call à la date terminale.
     * @param S Prix du sous-jacent.
     * @param K Strike.
     * @return Valeur du payoff.
     */
    double payoff(double S, double K) const override; // override : le compilateur vérifie qu'on redéfinit bien une méthode de Option

    /**
     * @brief Calcule la condition au bord S = 0.
     * @param t Temps considéré.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param K Strike.
     * @return Valeur de l'option au bord S=0.
     */
    double conditionGauche(double t, double T, double r, double K) const override;

    /**
     * @brief Calcule la condition au bord S = L.
     * @param t Temps considéré.
     * @param T Temps terminal.
     * @param r Taux d'intérêt.
     * @param K Strike.
     * @param L Borne maximale du prix du sous-jacent.
     * @return Valeur de l'option au bord S=L.
     */
    double conditionDroite(double t, double T, double r, double K, double L) const override;
};

#endif
