/**
 * @file RootFinder.hpp
 * @brief Most general interface of a solver.
 */
#pragma once

#include <string>

#include "Function.hpp"
#include "Result.hpp"

/**
 * @brief "Give me f, I return a root."
 *
 * TA's remark 5: not all solvers are iterative (quadratic formula). This
 * class therefore mentions neither tolerance nor iterations.
 */
class RootFinder {
public:
    virtual ~RootFinder() = default;

    /// Looks for x such that f(x) = 0.
    virtual Result solve(const Function &f) = 0;

    /// Name of the method, for printing and messages.
    virtual std::string name() const = 0;
};
