#include "Call.h"

#include <algorithm>
#include <cmath>

double Call::payoff(double S, double K) const {
    return std::max(0.0, S - K);
}

double Call::conditionGauche(double t, double T, double r, double K) const {
    // La condition du call à S = 0 vaut toujours zéro.
    (void)t;
    (void)T;
    (void)r;
    (void)K;
    return 0.0;
}

double Call::conditionDroite(double t, double T, double r, double K, double L) const {
    (void)L;
    return K * std::exp(-r * (t - T));
}
