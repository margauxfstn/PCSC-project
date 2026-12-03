/**
 * @file Chord.cpp
 * @brief Implementation of the chord method.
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
    // Newton::prepare is NOT called: the chord method needs no derivative.
    requireScalar(f, name());
    slope_ = (evaluateScalar(f, b_) - evaluateScalar(f, a_)) / (b_ - a_);
}

Matrix Chord::iterationMatrix(const Function & /*f*/, const Vector & /*x*/) {
    // Always the same 1 x 1 matrix. If it is 0, Newton::step detects it.
    return Matrix::Constant(1, 1, slope_);
}
