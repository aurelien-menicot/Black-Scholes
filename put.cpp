#include "put.h"

#include <algorithm>
#include <cmath>

double Put::payoff(double S, double K) const {
    return std::max(0.0, K - S);
}

double Put::conditionGauche(double t, double T, double r, double K) const {
    return K * std::exp(-r * (T - t));
}

double Put::conditionDroite(double t, double T, double r, double K, double L) const {
    // Ces paramètres ne sont pas utilisés par la condition du put à S = L.
    (void)t;//(void) pour éviter les messages d'alertes d'arguments non utilisés
    (void)T;
    (void)r;
    (void)K;
    (void)L;
    return 0.0;
}
