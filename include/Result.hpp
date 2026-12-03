/**
 * @file Result.hpp
 * @brief What a solver returns.
 *
 * TA's remark: not converging is a possible outcome. It is described with a
 * status instead of a simple boolean.
 */
#pragma once

#include <string>
#include <vector>

#include "Types.hpp"

/// How the computation ended.
// "enum class": a list of named values, with no conversion to int.
enum class Status {
    Converged,            ///< ||f(x)|| < tolerance
    MaxIterationsReached, ///< too many iterations
    Diverged,             ///< a value became infinite or NaN
    Stagnated,            ///< x no longer moves but f(x) is not small enough
    Breakdown             ///< the method is stuck (zero derivative...)
};

/// Readable name of a status.
inline std::string toString(Status status) {
    switch (status) {
        case Status::Converged: return "converged";
        case Status::MaxIterationsReached: return "maximum number of iterations reached";
        case Status::Diverged: return "diverged";
        case Status::Stagnated: return "stagnated";
        case Status::Breakdown: return "breakdown";
    }
    return "unknown";
}

/// Plain bundle of data (struct: everything is public), with no computation.
/// We look for ONE root only.
struct Result {
    Vector root;                 ///< last approximation
    double residual = 0.0;       ///< ||f(root)||
    int iterations = 0;          ///< number of iterations performed
    Status status = Status::MaxIterationsReached;
    std::string message;         ///< explanation in case of Breakdown
    std::vector<Vector> history; ///< x_0, x_1, ... (to study convergence)

    bool converged() const { return status == Status::Converged; }
};
