/**
 * @file Newton.hpp
 * @brief Newton's method, and base of the methods that look like it.
 */
#pragma once

#include <string>

#include "IterativeRootFinder.hpp"

/**
 * @brief x_{k+1} = x_k + delta, where A delta = -f(x_k).
 *
 * Newton, modified Newton and the chord method do exactly the same step. The
 * ONLY difference is the matrix A:
 *  - Newton         : A = f'(x_k)                      (this class)
 *  - ModifiedNewton : A = f'(x_0), computed once
 *  - Chord          : A = (f(b) - f(a)) / (b - a)
 * A is therefore put in a virtual method, iterationMatrix(), which the
 * derived classes override. No code is duplicated.
 *
 * Works for systems (n equations, n unknowns).
 */
class Newton : public IterativeRootFinder {
public:
    /// @param x0 starting point (size 1 in the scalar case)
    Newton(Vector x0, double tolerance, int maxIterations);

    std::string name() const override { return "Newton"; }

protected:
    // "final": derived classes do not need to change these two steps.
    Vector initialize(const Function &f) final;
    Vector step(const Function &f, const Vector &x) final;

    /// Checks what the method needs and resets its state.
    virtual void prepare(const Function &f);

    /// The matrix A of the iteration.
    virtual Matrix iterationMatrix(const Function &f, const Vector &x);

private:
    Vector x0_;
};
