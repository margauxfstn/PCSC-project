/**
 * @file FixedPoint.cpp
 * @brief Implementation of the fixed-point method.
 */
#include "FixedPoint.hpp"

#include <utility>

#include "Exceptions.hpp"

FixedPoint::FixedPoint(Vector x0, std::unique_ptr<Function> phi, double tolerance,
                       int maxIterations)
    : IterativeRootFinder(tolerance, maxIterations),
      x0_(std::move(x0)),
      phi_(std::move(phi)) {} // a unique_ptr cannot be copied, it is moved

Vector FixedPoint::initialize(const Function &f) {
    if (x0_.size() != f.inputSize()) {
        throw InputError("x0 does not have the size expected by the function");
    }
    if (phi_) {
        // phi must go from R^n to R^n.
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
        return (*phi_)(x); // *phi_ is the object, which is then called like a function
    }
    return x - f(x);
}

Vector FixedPoint::step(const Function &f, const Vector &x) { return applyPhi(f, x); }
