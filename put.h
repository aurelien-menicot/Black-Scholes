#ifndef PUT_H
#define PUT_H

#include "Option.h"

/**
 * @brief Représente une option européenne de vente.
 */
class Put : public Option {
public:
    double payoff(double S, double K) const override;

    double conditionGauche(double t, double T, double r, double K) const override;

    double conditionDroite(double t, double T, double r, double K, double L) const override;
};

#endif
