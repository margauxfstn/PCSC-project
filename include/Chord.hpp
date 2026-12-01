/**
 * @file Chord.hpp
 * @brief Méthode de la corde.
 */
#pragma once

#include <string>

#include "Newton.hpp"

/**
 * @brief x_{k+1} = x_k - f(x_k) / q avec q = (f(b) - f(a)) / (b - a).
 *
 * q est une différence finie sur tout l'intervalle [a,b], calculée une seule
 * fois (définition de Quarteroni et Saleri). Pas besoin de dérivée.
 * Différence avec Newton modifié : lui utilise la dérivée EXACTE en x_0.
 *
 * Cette définition est à faire confirmer par le TA.
 * Limite : fonctions scalaires seulement.
 */
class Chord : public Newton {
public:
    Chord(Vector x0, double a, double b, double tolerance, int maxIterations);

    std::string name() const override { return "chord"; }

protected:
    void prepare(const Function &f) override;
    Matrix iterationMatrix(const Function &f, const Vector &x) override;

private:
    double a_, b_;
    double slope_ = 0.0; ///< q
};
