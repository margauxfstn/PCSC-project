/**
 * @file Types.hpp
 * @brief Linear algebra types used by the whole library.
 *
 * Why vectors everywhere? The TA asks that the code accept f : R^n -> R^m.
 * Instead of writing the code twice (scalar and system), everything is
 * written with vectors: the scalar case is simply a vector of size 1.
 */
#pragma once

#include <Eigen/Dense>

// "using" creates an alias: we write Vector instead of Eigen::VectorXd.
using Vector = Eigen::VectorXd; ///< vector of doubles with dynamic size
using Matrix = Eigen::MatrixXd; ///< matrix of doubles (derivative / Jacobian)

/// Turns a number into a vector of size 1.
// "inline" allows defining the function in a .hpp without a link error.
inline Vector toVector(double value) { return Vector::Constant(1, value); }
