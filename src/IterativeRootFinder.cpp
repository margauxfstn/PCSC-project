/**
 * @file IterativeRootFinder.cpp
 * @brief The loop shared by all iterative methods.
 */
#include "IterativeRootFinder.hpp"

#include <cmath>
#include <limits>
#include <utility>

#include "Exceptions.hpp"

IterativeRootFinder::IterativeRootFinder(double tolerance, int maxIterations)
    : tolerance_(tolerance), maxIterations_(maxIterations) {
    // !(a > 0) is also true if a is NaN.
    if (!(tolerance > 0.0)) {
        throw InputError("the tolerance must be positive");
    }
    if (maxIterations <= 0) {
        throw InputError("the maximum number of iterations must be positive");
    }
}

std::optional<Status> IterativeRootFinder::checkStop(const Vector &x, double residual) const {
    if (!x.allFinite() || !std::isfinite(residual)) {
        return Status::Diverged;
    }
    if (residual < tolerance_) {
        return Status::Converged;
    }
    return std::nullopt; // no reason to stop
}

Result IterativeRootFinder::solve(const Function &f) {
    Result result;

    // 1. Starting point (the derived class checks the inputs).
    Vector x = initialize(f);
    double residual = f(x).norm(); // norm = absolute value in the scalar case
    result.history.push_back(x);

    // x_0 may already be a root.
    std::optional<Status> status = checkStop(x, residual);

    // 2. Loop: "!status" means "no reason to stop yet".
    while (!status && result.iterations < maxIterations_) {
        Vector next;
        try {
            next = step(f, x); // virtual method: depends on the derived class
        } catch (const NumericalError &error) {
            status = Status::Breakdown;
            result.message = error.what();
            break;
        }

        const double increment = (next - x).norm();
        x = std::move(next);
        residual = f(x).norm();
        ++result.iterations;
        result.history.push_back(x);

        status = checkStop(x, residual);

        // If x barely changes any more (to double precision) while f(x) is
        // not small, there is no point in continuing. Note: a small step does
        // NOT prove convergence, hence a different status.
        const double smallestStep = std::numeric_limits<double>::epsilon() * (1.0 + x.norm());
        if (!status && increment <= smallestStep) {
            status = Status::Stagnated;
        }
    }

    // 3. Fill in the result. value_or: the value, or the default if empty.
    result.status = status.value_or(Status::MaxIterationsReached);
    result.root = x;
    result.residual = residual;
    return result;
}
