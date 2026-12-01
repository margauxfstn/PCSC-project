/**
 * @file ModifiedNewton.hpp
 * @brief Newton modifié : la dérivée est gelée après la première itération.
 */
#pragma once

#include <optional>
#include <string>

#include "Newton.hpp"

/**
 * @brief Comme Newton, mais A = f'(x_0) pour toutes les itérations.
 *
 * Chaque itération coûte moins cher, mais la convergence devient linéaire.
 */
class ModifiedNewton : public Newton {
public:
    using Newton::Newton; // mêmes constructeurs que Newton

    std::string name() const override { return "modified Newton"; }

protected:
    void prepare(const Function &f) override;
    Matrix iterationMatrix(const Function &f, const Vector &x) override;

private:
    std::optional<Matrix> frozen_; ///< vide tant qu'on n'a rien calculé
};
