/**
 * @file Chord.cpp
 * @brief Implémentation de la méthode de la corde.
 */
#include "Chord.hpp"

#include <utility>

#include "Exceptions.hpp"

Chord::Chord(Vector x0, double a, double b, double tolerance, int maxIterations)
    : Newton(std::move(x0), tolerance, maxIterations), a_(a), b_(b) {
    if (a == b) {
        throw InputError("the chord method needs two different points a and b");
    }
}

void Chord::prepare(const Function &f) {
    // On n'appelle PAS Newton::prepare : la corde n'exige pas de dérivée.
    requireScalar(f, name());
    slope_ = (evaluateScalar(f, b_) - evaluateScalar(f, a_)) / (b_ - a_);
}

Matrix Chord::iterationMatrix(const Function & /*f*/, const Vector & /*x*/) {
    // Toujours la même matrice 1 x 1. Si elle vaut 0, Newton::step le détecte.
    return Matrix::Constant(1, 1, slope_);
}
