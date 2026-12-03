/**
 * @file ModifiedNewton.cpp
 * @brief Implementation of modified Newton.
 */
#include "ModifiedNewton.hpp"

void ModifiedNewton::prepare(const Function &f) {
    Newton::prepare(f); // keeps the "derivative available" check
    frozen_.reset();    // forgets the matrix of a previous computation
}

Matrix ModifiedNewton::iterationMatrix(const Function &f, const Vector &x) {
    if (!frozen_) {
        // First call: x is x_0.
        frozen_ = Newton::iterationMatrix(f, x);
    }
    return *frozen_; // * gives the value held by the optional
}
