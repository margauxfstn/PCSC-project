/**
 * @file IterativeRootFinder.hpp
 * @brief Base class of the iterative methods: it owns the loop.
 */
#pragma once

#include <optional>

#include "RootFinder.hpp"

/**
 * @brief x_{k+1} = step(x_k) until a stopping criterion is met.
 *
 * This is the most important idea of the project: the loop, the stopping
 * criteria, the history and the failure detection are written ONLY ONCE here.
 * A new method only writes:
 *  - initialize() : check the inputs and return x_0;
 *  - step()       : compute x_{k+1} from x_k.
 * (This scheme is called the "template method pattern".)
 */
class IterativeRootFinder : public RootFinder {
public:
    /// @param tolerance     stop when ||f(x)|| < tolerance
    /// @param maxIterations maximum number of iterations
    IterativeRootFinder(double tolerance, int maxIterations);

    /// "final": derived classes cannot rewrite the loop.
    Result solve(const Function &f) final;

protected: // visible to derived classes, not from outside
    virtual Vector initialize(const Function &f) = 0;

    /// May throw NumericalError if the method is stuck.
    virtual Vector step(const Function &f, const Vector &x) = 0;

private:
    /// Says whether to stop. std::optional (course, week 7): the function
    /// returns either a status or "nothing" (keep going).
    std::optional<Status> checkStop(const Vector &x, double residual) const;

    double tolerance_;
    int maxIterations_;
};
