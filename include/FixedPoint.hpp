/**
 * @file FixedPoint.hpp
 * @brief Fixed-point method.
 */
#pragma once

#include <memory>
#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief x_{k+1} = phi(x_k).
 *
 * We still look for f(x) = 0 (f is used for the stopping criterion). phi is
 * another function whose fixed points are the roots of f. If none is given,
 * we take phi(x) = x - f(x).
 *
 * Converges if |phi'(root)| < 1.
 */
class FixedPoint : public IterativeRootFinder {
public:
    /// @param phi nullptr to use phi(x) = x - f(x). The solver becomes the
    ///            owner of phi (unique_ptr).
    FixedPoint(Vector x0, std::unique_ptr<Function> phi, double tolerance, int maxIterations);

    std::string name() const override { return "fixed point"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;

    /// Computes phi(x). "protected" so that Aitken can reuse it.
    Vector applyPhi(const Function &f, const Vector &x) const;

private:
    Vector x0_;
    std::unique_ptr<Function> phi_;
};
