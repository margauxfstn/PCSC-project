/**
 * @file Bisection.hpp
 * @brief Méthode de la bissection.
 */
#pragma once

#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief On coupe [a,b] en deux et on garde la moitié où f change de signe.
 *
 * Conditions : f scalaire, continue, f(a) et f(b) de signes opposés.
 * Pas besoin de dérivée. Convergence linéaire mais garantie.
 */
class Bisection : public IterativeRootFinder {
public:
    Bisection(double a, double b, double tolerance, int maxIterations);

    std::string name() const override { return "bisection"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;

private:
    double a_, b_;           ///< intervalle donné par l'utilisateur (inchangé)
    double left_ = 0.0;      ///< intervalle courant
    double right_ = 0.0;
    double leftValue_ = 0.0; ///< f(left_)
};
