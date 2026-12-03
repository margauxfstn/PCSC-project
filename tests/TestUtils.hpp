/**
 * @file TestUtils.hpp
 * @brief Small helpers for the tests (no external library).
 */
#pragma once

#include <cmath>
#include <iostream>
#include <vector>

#include "Types.hpp"

inline int failures = 0; ///< number of failed checks

// A macro is needed to print the text of the condition (#condition) and the
// line number. assert is not used: it is disabled in Release mode.
#define CHECK(condition)                                                                 \
    do {                                                                                 \
        if (!(condition)) {                                                              \
            std::cerr << __FILE__ << ":" << __LINE__ << " FAILED: " #condition "\n";     \
            ++failures;                                                                  \
        }                                                                                \
    } while (0)

/// Checks that the expression throws an exception of the given type.
#define CHECK_THROWS(expression, ExceptionType)                                          \
    do {                                                                                 \
        bool caught = false;                                                             \
        try {                                                                            \
            expression;                                                                  \
        } catch (const ExceptionType &) {                                                \
            caught = true;                                                               \
        }                                                                                \
        if (!caught) {                                                                   \
            std::cerr << __FILE__ << ":" << __LINE__ << " no exception: " #expression    \
                      << "\n";                                                           \
            ++failures;                                                                  \
        }                                                                                \
    } while (0)

/**
 * @brief Estimates the order of convergence p from the last three errors:
 *        p = log(e2/e1) / log(e1/e0).
 *
 * Errors close to machine precision are ignored (they are only noise).
 * Returns 0 if there are not enough points.
 */
inline double estimateOrder(const std::vector<Vector> &history, const Vector &exactRoot) {
    std::vector<double> errors;
    for (const auto &x : history) {
        const double error = (x - exactRoot).norm();
        if (error > 1e-13) {
            errors.push_back(error);
        }
    }
    if (errors.size() < 3) {
        return 0.0;
    }
    const auto n = errors.size();
    return std::log(errors[n - 1] / errors[n - 2]) / std::log(errors[n - 2] / errors[n - 3]);
}

/// To return at the end of main(): 0 if everything passed.
inline int report() { return failures == 0 ? 0 : 1; }
