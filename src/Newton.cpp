/**
 * @file Newton.cpp
 * @brief Implementation of Newton's method.
 */
#include "Newton.hpp"

#include <utility>

#include "Exceptions.hpp"

Newton::Newton(Vector x0, double tolerance, int maxIterations)
    : IterativeRootFinder(tolerance, maxIterations), x0_(std::move(x0)) {}

Vector Newton::initialize(const Function &f) {
    // The interface accepts m != n, but this method does not: we say so clearly.
    if (f.inputSize() != f.outputSize()) {
        throw InputError(name() + " needs as many equations as unknowns");
    }
    if (x0_.size() != f.inputSize()) {
        throw InputError("x0 does not have the size expected by the function");
    }
    prepare(f); // calls the derived class version if there is one
    return x0_;
}

void Newton::prepare(const Function &f) {
    // Checked BEFORE the computation, to give a clear error right away.
    if (!f.hasDerivative()) {
        throw InputError(name() + " needs the derivative of f");
    }
}

Matrix Newton::iterationMatrix(const Function &f, const Vector &x) {
    return f.derivative(x);
}

Vector Newton::step(const Function &f, const Vector &x) {
    const Matrix a = iterationMatrix(f, x);
    if (a.rows() != x.size() || a.cols() != x.size()) {
        throw InputError("the derivative does not have the right dimensions");
    }

    // Eigen (course, week 8): LU factorization then solve.
    // The inverse is NEVER computed: it is slower and less accurate.
    const Eigen::FullPivLU<Matrix> lu(a);
    if (!a.allFinite() || !lu.isInvertible()) {
        throw NumericalError("singular derivative (or Jacobian) at the current point");
    }
    const Vector rightHandSide = -f(x);
    const Vector delta = lu.solve(rightHandSide);
    return x + delta;
}
