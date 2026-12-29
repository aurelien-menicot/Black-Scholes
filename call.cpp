#include "call.h"

#include <algorithm>
#include <cmath>

double Call::payoff(double S, double K) const {
    return std::max(0.0, S - K);
}

double Call::conditionGauche(double t, double T, double r, double K) const {
    // La condition du call à S = 0 vaut toujours zéro.
    (void)t;//(void) pour éviter les messages d'alertes d'arguments non utilisés
    (void)T;
    (void)r;
    (void)K;
    return 0.0;
}

double Call::conditionDroite(double t, double T, double r, double K, double L) const {
    // Quand S est très supérieur à K, le call vaut S moins le strike actualisé.
    return L - K * std::exp(-r * (T - t));
}
