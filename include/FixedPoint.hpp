/**
 * @file FixedPoint.hpp
 * @brief Méthode du point fixe.
 */
#pragma once

#include <memory>
#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief x_{k+1} = phi(x_k).
 *
 * On cherche toujours f(x) = 0 (f sert au critère d'arrêt). phi est une autre
 * fonction dont les points fixes sont les racines de f. Si on n'en donne pas,
 * on prend phi(x) = x - f(x).
 *
 * Converge si |phi'(racine)| < 1.
 */
class FixedPoint : public IterativeRootFinder {
public:
    /// @param phi nullptr pour utiliser phi(x) = x - f(x). Le solveur devient
    ///            propriétaire de phi (unique_ptr).
    FixedPoint(Vector x0, std::unique_ptr<Function> phi, double tolerance, int maxIterations);

    std::string name() const override { return "fixed point"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;

    /// Calcule phi(x). "protected" pour qu'Aitken puisse le réutiliser.
    Vector applyPhi(const Function &f, const Vector &x) const;

private:
    Vector x0_;
    std::unique_ptr<Function> phi_;
};
