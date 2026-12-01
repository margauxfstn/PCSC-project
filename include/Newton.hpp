/**
 * @file Newton.hpp
 * @brief Méthode de Newton, et base des méthodes qui lui ressemblent.
 */
#pragma once

#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief x_{k+1} = x_k + delta, où A delta = -f(x_k).
 *
 * Newton, Newton modifié et la corde font exactement la même étape. La SEULE
 * différence est la matrice A :
 *  - Newton         : A = f'(x_k)                      (cette classe)
 *  - ModifiedNewton : A = f'(x_0), calculée une fois
 *  - Chord          : A = (f(b) - f(a)) / (b - a)
 * On met donc A dans une méthode virtuelle, iterationMatrix(), que les classes
 * filles remplacent. Aucun code n'est recopié.
 *
 * Fonctionne pour les systèmes (n équations, n inconnues).
 */
class Newton : public IterativeRootFinder {
public:
    /// @param x0 point de départ (taille 1 en scalaire)
    Newton(Vector x0, double tolerance, int maxIterations);

    std::string name() const override { return "Newton"; }

protected:
    // "final" : les filles n'ont pas à changer ces deux étapes.
    Vector initialize(const Function &f) final;
    Vector step(const Function &f, const Vector &x) final;

    /// Vérifie ce dont la méthode a besoin et remet son état à zéro.
    virtual void prepare(const Function &f);

    /// La matrice A de l'itération.
    virtual Matrix iterationMatrix(const Function &f, const Vector &x);

private:
    Vector x0_;
};
