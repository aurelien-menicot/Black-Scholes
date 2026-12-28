#ifndef CALL_H
#define CALL_H

#include "option.h"

/**
 * @brief Représente une option européenne d'achat.
 */
class Call : public Option {
public:
    double payoff(double S, double K) const override;

    double conditionGauche(double t, double T, double r, double K) const override;

    double conditionDroite(double t, double T, double r, double K, double L) const override;
};

#endif
