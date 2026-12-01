/**
 * @file AitkenFixedPoint.hpp
 * @brief Point fixe accéléré par le procédé Delta^2 d'Aitken.
 */
#pragma once

#include <string>

#include "FixedPoint.hpp"

/**
 * @brief À partir de x, on calcule y = phi(x) et z = phi(y), puis
 *        x_suivant = x - (y - x)^2 / (z - 2y + x).
 *
 * On repart du point accéléré (forme de Steffensen) : la convergence devient
 * en général quadratique, sans dérivée. Chaque itération coûte deux
 * évaluations de phi. Limite : fonctions scalaires seulement.
 */
class AitkenFixedPoint : public FixedPoint {
public:
    using FixedPoint::FixedPoint;

    std::string name() const override { return "fixed point with Aitken"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;
};
