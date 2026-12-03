/**
 * @file Bisection.cpp
 * @brief Implementation of the bisection method.
 */
#include "Bisection.hpp"

#include <cmath>

#include "Exceptions.hpp"

Bisection::Bisection(double a, double b, double tolerance, int maxIterations)
    : IterativeRootFinder(tolerance, maxIterations), a_(a), b_(b) {
    if (!(a < b)) {
        throw InputError("bisection needs an interval with a < b");
    }
}

Vector Bisection::initialize(const Function &f) {
    requireScalar(f, name());

    const double fa = evaluateScalar(f, a_);
    const double fb = evaluateScalar(f, b_);
    if (!std::isfinite(fa) || !std::isfinite(fb)) {
        throw InputError("f must be finite at both ends of the interval");
    }
    if (fa * fb > 0.0) {
        throw InputError("f(a) and f(b) must have opposite signs");
    }

    // Always restart from the initial interval: the same solver can thus be
    // used several times.
    left_ = a_;
    right_ = b_;
    leftValue_ = fa;
    return toVector(0.5 * (left_ + right_)); // x_0 = midpoint
}

Vector Bisection::step(const Function &f, const Vector &x) {
    // x is the midpoint of the current interval.
    const double middle = x(0);
    const double middleValue = evaluateScalar(f, middle);

    if (leftValue_ * middleValue <= 0.0) {
        right_ = middle; // sign change on the left
    } else {
        left_ = middle; // sign change on the right
        leftValue_ = middleValue;
    }
    return toVector(0.5 * (left_ + right_));
}
