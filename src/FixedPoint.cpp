/**
 * @file FixedPoint.cpp
 * @brief Implémentation du point fixe.
 */
#include "FixedPoint.hpp"

#include <utility>

#include "Exceptions.hpp"

FixedPoint::FixedPoint(Vector x0, std::unique_ptr<Function> phi, double tolerance,
                       int maxIterations)
    : IterativeRootFinder(tolerance, maxIterations),
      x0_(std::move(x0)),
      phi_(std::move(phi)) {} // un unique_ptr ne se copie pas, il se déplace

Vector FixedPoint::initialize(const Function &f) {
    if (x0_.size() != f.inputSize()) {
        throw InputError("x0 does not have the size expected by the function");
    }
    if (phi_) {
        // phi doit aller de R^n dans R^n.
        if (phi_->inputSize() != f.inputSize() || phi_->outputSize() != f.inputSize()) {
            throw InputError("phi does not have the right dimensions");
        }
    } else if (f.inputSize() != f.outputSize()) {
        throw InputError("phi(x) = x - f(x) needs as many equations as unknowns");
    }
    return x0_;
}

Vector FixedPoint::applyPhi(const Function &f, const Vector &x) const {
    if (phi_) {
        return (*phi_)(x); // *phi_ est l'objet, puis on l'appelle comme une fonction
    }
    return x - f(x);
}

Vector FixedPoint::step(const Function &f, const Vector &x) { return applyPhi(f, x); }
