/**
 * @file Exceptions.hpp
 * @brief The errors the library can throw.
 *
 * Course (week 7): an exception inherits from std::runtime_error, which
 * gives the what() method with the error message for free.
 *
 * There are two families:
 *  - InputError     : the user asked for something impossible
 *                     (bad interval, missing key, no derivative...).
 *                     The program stops with a message.
 *  - NumericalError : the method is stuck during the computation (zero
 *                     derivative). This is not a bug: the loop catches it and
 *                     records it in the result.
 */
#pragma once

#include <stdexcept>

/// Base class of all the library's errors.
class SolverError : public std::runtime_error {
public:
    // "using" reuses the constructors of the base class: we can therefore
    // write SolverError("message") without writing a constructor.
    using std::runtime_error::runtime_error;
};

/// Invalid input.
class InputError : public SolverError {
public:
    using SolverError::SolverError;
};

/// The method cannot continue the computation.
class NumericalError : public SolverError {
public:
    using SolverError::SolverError;
};
