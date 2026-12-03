/**
 * @file Bisection.hpp
 * @brief Bisection method.
 */
#pragma once

#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief Cut [a,b] in two and keep the half where f changes sign.
 *
 * Requirements: f scalar, continuous, f(a) and f(b) of opposite signs.
 * No derivative needed. Linear but guaranteed convergence.
 */
class Bisection : public IterativeRootFinder {
public:
    Bisection(double a, double b, double tolerance, int maxIterations);

    std::string name() const override { return "bisection"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;

private:
    double a_, b_;           ///< interval given by the user (unchanged)
    double left_ = 0.0;      ///< current interval
    double right_ = 0.0;
    double leftValue_ = 0.0; ///< f(left_)
};
